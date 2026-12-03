#pragma once

#include <JuceHeader.h>
#include <functional>
#include <vector>

namespace Fanfare {

// Outgoing MIDI CC feedback for the MIDI Surface app.
//
// Producers on the message thread (a fader drag, a mute press, a preset load)
// push changes here. MainComponent drains the queue on its UI timer and writes
// the CCs to the selected MIDI output, so the phone's faders, knobs and buttons
// follow the desktop. Incoming CCs are recorded with a timestamp so a value the
// device just sent is never echoed straight back to it.
class MidiFeedbackBus {
public:
  static MidiFeedbackBus &getInstance() {
    static MidiFeedbackBus bus;
    return bus;
  }

  // Queue a CC. Safe to call often; repeated values collapse to the latest.
  void push(int channel, int cc, int value) {
    if (cc < 0 || cc > 127 || value < 0 || value > 127)
      return;
    channel = juce::jlimit(1, 16, channel);
    const auto now = (juce::int64)juce::Time::getMillisecondCounter();

    juce::SpinLock::ScopedLockType sl(lock);
    auto &in = incoming[(channel - 1) & 15][cc];
    // Echo suppression: same value arrived from the device under 700 ms ago.
    if (in.value == value && now - in.t < 700)
      return;

    for (auto &e : queue) {
      if (e.channel == channel && e.cc == cc) {
        e.value = value;
        e.t = now;
        return;
      }
    }
    if (queue.size() >= 512)
      queue.erase(queue.begin());
    queue.push_back({channel, cc, value, now});
  }

  // Record a CC that arrived from hardware, for echo suppression.
  void noteIncoming(int channel, int cc, int value) {
    if (cc < 0 || cc > 127)
      return;
    channel = juce::jlimit(1, 16, channel);
    juce::SpinLock::ScopedTryLockType sl(lock);
    if (!sl.isLocked())
      return;
    incoming[(channel - 1) & 15][cc] = {
        value, (juce::int64)juce::Time::getMillisecondCounter()};
  }

  // Hand every queued event to fn. Message thread only.
  void drain(const std::function<void(int channel, int cc, int value)> &fn) {
    std::vector<Ev> out;
    {
      juce::SpinLock::ScopedLockType sl(lock);
      out.swap(queue);
    }
    for (auto &e : out)
      fn(e.channel, e.cc, e.value);
  }

  void clear() {
    juce::SpinLock::ScopedLockType sl(lock);
    queue.clear();
  }

private:
  MidiFeedbackBus() = default;
  struct Ev {
    int channel = 1;
    int cc = 0;
    int value = 0;
    juce::int64 t = 0;
  };
  struct In {
    int value = -1;
    juce::int64 t = 0;
  };

  juce::SpinLock lock;
  std::vector<Ev> queue;
  In incoming[16][128];

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiFeedbackBus)
};

} // namespace Fanfare
