/*
  Surface Next — milestone 1 shell.
  A new UI on the Fanfare engine. This first commit is the window, the 96 px
  header, the centered pill tabs and the page frame. The engine/audio/plugin
  path is added in the next commit.
*/
#include <JuceHeader.h>
#include "Version.h"
#include "FanfareEngine.h"

namespace surface {

static const juce::Colour kBg       { 0xff0b0b0d };
static const juce::Colour kPanel    { 0xff151518 };
static const juce::Colour kPanel2   { 0xff1d1d22 };
static const juce::Colour kPanel3   { 0xff26262d };
static const juce::Colour kLine     { 0x12ffffff };
static const juce::Colour kLine2    { 0x22ffffff };
static const juce::Colour kText     { 0xfff4f4f6 };
static const juce::Colour kDim      { 0xffa6a6ae };
static const juce::Colour kFaint    { 0xff72727c };
static const juce::Colour kAccent   { 0xff5aa9ff };
static const juce::Colour kAccentInk{ 0xff06101e };
static const juce::Colour kDanger   { 0xffc94a44 };

class SurfaceLookAndFeel : public juce::LookAndFeel_V4 {
public:
  SurfaceLookAndFeel() {
    setColour(juce::ResizableWindow::backgroundColourId, kBg);
    setColour(juce::TextButton::buttonColourId, kPanel2);
    setColour(juce::TextButton::buttonOnColourId, kAccent);
    setColour(juce::TextButton::textColourOffId, kText);
    setColour(juce::TextButton::textColourOnId, kAccentInk);
    setColour(juce::Label::textColourId, kText);
  }
  juce::Font getTextButtonFont(juce::TextButton &, int height) override {
    return juce::Font(juce::FontOptions("Segoe UI", juce::jmin(15.0f, height * 0.45f),
                                        juce::Font::plain));
  }
};

class SurfaceComponent : public juce::Component,
                         private juce::AudioIODeviceCallback,
                         private juce::MidiInputCallback,
                         private juce::Timer {
public:
  SurfaceComponent() {
    setOpaque(true);
    addAndMakeVisible(panic);
    panic.setButtonText("PANIC");
    panic.setColour(juce::TextButton::buttonColourId, kDanger);
    panic.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    panic.onClick = [] {};

    for (int i = 0; i < 4; ++i) {
      auto *b = new juce::TextButton(kTabs[i]);
      b->setClickingTogglesState(false);
      b->onClick = [this, i] { selectTab(i); };
      addAndMakeVisible(b);
      tabs.add(b);
    }
    selectTab(0);

    addAndMakeVisible(scanBtn);
    scanBtn.onClick = [this] {
      statusLabel.setText("Scanning VST3 folders...", juce::dontSendNotification);
      engine.scanForPlugins();
    };
    addAndMakeVisible(pluginBox);
    addAndMakeVisible(loadBtn);
    loadBtn.onClick = [this] { loadSelectedPlugin(); };
    addAndMakeVisible(statusLabel);
    statusLabel.setColour(juce::Label::textColourId, kDim);
    statusLabel.setFont(juce::Font(juce::FontOptions("Segoe UI", 14.0f, juce::Font::plain)));
    statusLabel.setJustificationType(juce::Justification::centredLeft);
    startTimer(500);

    const auto midiInputs = juce::MidiInput::getAvailableDevices();
    midiDeviceName = midiInputs.isEmpty() ? "All MIDI inputs · 16 parts"
                                         : midiInputs[0].name + " · 16 parts";

    // Audio + MIDI: the engine runs inside the audio callback. A plugin is
    // loaded in the next commit; for now this proves the device/engine path.
    deviceManager.initialise(2, 2, nullptr, true);
    deviceManager.addAudioCallback(this);
    deviceManager.addMidiInputDeviceCallback({}, this);
    repaint();
  }

  ~SurfaceComponent() override {
    stopTimer();
    deviceManager.removeMidiInputDeviceCallback({}, this);
    deviceManager.removeAudioCallback(this);
    engine.releaseAllPlugins();
  }

  void paint(juce::Graphics &g) override {
    g.fillAll(kBg);

    // ---- 96 px header ----
    auto header = getLocalBounds().removeFromTop(96);
    g.setColour(kPanel);
    g.fillRect(header);

    // logo tile
    auto logo = juce::Rectangle<int>(28, 29, 38, 38).toFloat();
    g.setColour(kPanel2);
    g.fillRoundedRectangle(logo, 10.0f);
    g.setColour(kAccent);
    juce::Path wave;
    wave.startNewSubPath(logo.getX() + 9, logo.getCentreY() + 7);
    wave.lineTo(logo.getX() + 14, logo.getCentreY() + 7);
    wave.lineTo(logo.getX() + 14, logo.getCentreY() - 5);
    wave.lineTo(logo.getX() + 19, logo.getCentreY() - 5);
    wave.lineTo(logo.getX() + 19, logo.getCentreY() + 7);
    wave.lineTo(logo.getX() + 24, logo.getCentreY() + 7);
    wave.lineTo(logo.getX() + 24, logo.getCentreY() - 9);
    wave.lineTo(logo.getX() + 29, logo.getCentreY() - 9);
    g.strokePath(wave, juce::PathStrokeType(2.4f, juce::PathStrokeType::curved,
                                            juce::PathStrokeType::rounded));

    g.setColour(kText);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 20.0f, juce::Font::bold)));
    g.drawText("Surface", 80, 30, 120, 36, juce::Justification::centredLeft);
    g.setColour(kDim);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 16.0f, juce::Font::plain)));
    g.drawText("Sunday set", 196, 30, 160, 36, juce::Justification::centredLeft);

    // metronome pill
    auto metro = juce::Rectangle<int>(getWidth() - 520, 26, 190, 44).toFloat();
    g.setColour(kPanel2);
    g.fillRoundedRectangle(metro, 22.0f);
    g.setColour(kText);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 16.0f, juce::Font::bold)));
    g.drawText("96", metro.toNearestInt().withTrimmedLeft(16).withWidth(40),
               juce::Justification::centredLeft);
    g.setColour(kDim);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 14.0f, juce::Font::plain)));
    g.drawText("BPM", metro.toNearestInt().withTrimmedLeft(54).withWidth(46),
               juce::Justification::centredLeft);
    g.setColour(kAccent);
    g.drawText("▶", metro.toNearestInt().withTrimmedLeft(102).withWidth(24),
               juce::Justification::centred);
    g.setColour(kDim);
    g.drawText("4/4", metro.toNearestInt().withTrimmedLeft(132).withWidth(50),
               juce::Justification::centredLeft);

    g.setColour(kDim);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 14.0f, juce::Font::plain)));
    g.drawText("CPU 12%", getWidth() - 320, 30, 90, 36, juce::Justification::centredLeft);
    g.drawText("6.4 ms", getWidth() - 230, 30, 90, 36, juce::Justification::centredLeft);

    // ---- 72 px tab row ----
    auto tabRow = juce::Rectangle<int>(0, 96, getWidth(), 72);
    g.setColour(kBg);
    g.fillRect(tabRow);
    auto pill = juce::Rectangle<int>(getWidth() / 2 - 260, 96 + 11, 520, 50).toFloat();
    g.setColour(kPanel2);
    g.fillRoundedRectangle(pill, 25.0f);

    // ---- page: flat Wiring canvas, no grid ----
    auto page = getLocalBounds().withTrimmedTop(96 + 72).withTrimmedBottom(36);
    g.setColour(kPanel);
    g.fillRoundedRectangle(page.toFloat().reduced(28, 10), 22.0f);
    g.setColour(kLine);
    g.drawRoundedRectangle(page.toFloat().reduced(28, 10), 22.0f, 1.0f);

    auto card = [&](juce::Rectangle<int> r, const juce::String &title,
                    const juce::String &subtitle, const juce::String &kind) {
      g.setColour(kPanel2);
      g.fillRoundedRectangle(r.toFloat(), 18.0f);
      g.setColour(kLine2);
      g.drawRoundedRectangle(r.toFloat(), 18.0f, 1.0f);
      g.setColour(kText);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 18.0f, juce::Font::bold)));
      g.drawText(title, r.reduced(20, 0).withTrimmedTop(16).withHeight(30),
                 juce::Justification::topLeft);
      g.setColour(kDim);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 14.0f, juce::Font::plain)));
      g.drawText(subtitle, r.reduced(20, 0).withTrimmedTop(50).withHeight(24),
                 juce::Justification::topLeft);
      g.setColour(kFaint);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 11.0f, juce::Font::plain)));
      g.drawText(kind, r.reduced(20, 0).withTrimmedTop(16).withHeight(20),
                 juce::Justification::topRight);
    };

    card(midiRect, "MIDI In",
         midiDeviceName.isNotEmpty() ? midiDeviceName : "All MIDI inputs · 16 parts",
         "MIDI in");
    card(pluginRect, loadedPluginName.isNotEmpty() ? loadedPluginName : "Empty plugin",
         "VST3 · instrument or effect", "Plugin");
    card(outRect, "Audio Out",
         audioDeviceName.isNotEmpty() ? audioDeviceName : "Main 1/2",
         "Audio out");

    auto cable = [&](juce::Point<float> a, juce::Point<float> b, juce::Colour colour) {
      juce::Path p;
      p.startNewSubPath(a);
      const float dx = juce::jmax(40.0f, std::abs(b.x - a.x) * 0.5f);
      p.cubicTo(a.x + dx, a.y, b.x - dx, b.y, b.x, b.y);
      g.setColour(colour);
      g.strokePath(p, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved,
                                           juce::PathStrokeType::rounded));
      juce::Path arrow;
      arrow.addTriangle(b.x - 9.0f, b.y - 5.0f, b.x - 9.0f, b.y + 5.0f, b.x, b.y);
      g.fillPath(arrow);
    };

    auto port = [&](juce::Point<float> p, juce::Colour colour) {
      g.setColour(colour);
      g.fillEllipse(p.x - 5.0f, p.y - 5.0f, 10.0f, 10.0f);
      g.setColour(kPanel);
      g.fillEllipse(p.x - 2.0f, p.y - 2.0f, 4.0f, 4.0f);
    };

    auto midiOut = juce::Point<float>((float)midiRect.getRight(), (float)midiRect.getCentreY());
    auto pluginIn = juce::Point<float>((float)pluginRect.getX(), (float)pluginRect.getCentreY());
    auto pluginOut = juce::Point<float>((float)pluginRect.getRight(), (float)pluginRect.getCentreY());
    auto audioIn = juce::Point<float>((float)outRect.getX(), (float)outRect.getCentreY());
    cable(midiOut, pluginIn, kAccent);
    cable(pluginOut, audioIn, juce::Colour(0xff57c08a));
    port(midiOut, kAccent);
    port(pluginIn, kAccent);
    port(pluginOut, juce::Colour(0xff57c08a));
    port(audioIn, juce::Colour(0xff57c08a));

    g.setColour(kFaint);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
    g.drawText("Scan VST3, pick a plugin, Load. Drag a cable to disconnect.",
               page.reduced(48, 24).removeFromBottom(22),
               juce::Justification::centredLeft);

    // ---- 36 px status ----
    auto status = getLocalBounds().removeFromBottom(36);
    g.setColour(kPanel);
    g.fillRect(status);
    g.setColour(kLine);
    g.fillRect(status.getX(), status.getY(), status.getWidth(), 1);
    g.setColour(kDim);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
    juce::String audioText = "Audio: no device";
    if (auto *d = deviceManager.getCurrentAudioDevice()) {
      audioText = "Audio: " + d->getTypeName() + " · " + d->getName() +
                  " · " + juce::String(d->getCurrentSampleRate(), 0) + " Hz · " +
                  juce::String(d->getCurrentBufferSizeSamples()) + " smp";
    }
    g.drawText("● MIDI activity    " + audioText,
               status.reduced(28, 0), juce::Justification::centredLeft);
    g.drawText("21:14", status.reduced(28, 0), juce::Justification::centredRight);
  }

  void resized() override {
    auto header = getLocalBounds().removeFromTop(96);
    panic.setBounds(getWidth() - 120, 28, 92, 40);

    auto tabRow = juce::Rectangle<int>(0, 96, getWidth(), 72);
    const int tabW = 118;
    int x = getWidth() / 2 - (tabW * 4) / 2;
    for (auto *b : tabs) {
      b->setBounds(x + 6, tabRow.getY() + 15, tabW - 12, 42);
      x += tabW;
    }

    auto page = getLocalBounds().withTrimmedTop(96 + 72).withTrimmedBottom(36)
                    .reduced(28, 10);
    const int top = page.getY() + 110;
    midiRect = { page.getX() + 70, top + 30, 280, 170 };
    pluginRect = { page.getCentreX() - 170, top, 340, 220 };
    outRect = { page.getRight() - 350, top + 30, 280, 170 };

    scanBtn.setBounds(pluginRect.getX() + 20, pluginRect.getY() + 76, 96, 36);
    pluginBox.setBounds(pluginRect.getX() + 126, pluginRect.getY() + 76, 194, 36);
    loadBtn.setBounds(pluginRect.getX() + 20, pluginRect.getY() + 122, 80, 36);
    statusLabel.setBounds(pluginRect.getX(), pluginRect.getBottom() + 8, 340, 24);
  }

private:
  // ---- audio / MIDI ----
  void audioDeviceAboutToStart(juce::AudioIODevice *device) override {
    audioDeviceName = device->getTypeName() + " · " + device->getName();
    midiCollector.reset(device->getCurrentSampleRate());
    engine.prepareToPlay(device->getCurrentBufferSizeSamples(),
                         device->getCurrentSampleRate());
    juce::MessageManager::callAsync([this] { repaint(); });
  }
  void audioDeviceStopped() override {}
  void audioDeviceIOCallbackWithContext(
      const float *const *inputChannelData, int numInputChannels,
      float *const *outputChannelData, int numOutputChannels, int numSamples,
      const juce::AudioIODeviceCallbackContext &) override {
    incomingMidi.clear();
    midiCollector.removeNextBlockOfMessages(incomingMidi, numSamples);
    engine.processAudio(inputChannelData, numInputChannels, outputChannelData,
                        numOutputChannels, numSamples, incomingMidi);
  }
  void handleIncomingMidiMessage(juce::MidiInput *,
                                 const juce::MidiMessage &message) override {
    midiCollector.handleIncomingMidiMessage(nullptr, message);
  }

  // ---- plugin browser (milestone 3) ----
  void timerCallback() override { refreshPluginList(); }

  void refreshPluginList() {
    const int n = engine.getNumAvailablePlugins();
    if (n == lastPluginCount)
      return;
    lastPluginCount = n;

    pluginBox.clear(juce::dontSendNotification);
    int preferred = -1;
    for (int i = 0; i < n; ++i) {
      const auto name = engine.getAvailablePluginName(i);
      pluginBox.addItem(name, i + 1);
      if (preferred < 0 && name.containsIgnoreCase("MONTAGE"))
        preferred = i;
    }
    if (n > 0)
      pluginBox.setSelectedId((preferred >= 0 ? preferred : 0) + 1,
                              juce::dontSendNotification);
    statusLabel.setText(n > 0 ? juce::String(n) + " VST3 found. Pick one and Load."
                              : "No VST3 found. Press Scan.",
                        juce::dontSendNotification);
    repaint();
  }

  void loadSelectedPlugin() {
    const int idx = pluginBox.getSelectedId() - 1;
    if (idx < 0 || idx >= engine.getNumAvailablePlugins()) {
      statusLabel.setText("Pick a plugin first.", juce::dontSendNotification);
      return;
    }
    if (auto *slot = engine.getSlot(0)) {
      slot->setInputChannelIndex(0);
      slot->setInputStereo(true);
      slot->setFohLevel(0.8f);
      slot->setIemLevel(0.8f);
    }
    const auto name = engine.getAvailablePluginName(idx);
    statusLabel.setText("Loading " + name + "...", juce::dontSendNotification);
    engine.loadPluginIntoSlot(0, 0, idx,
                              [this, name](bool ok, const juce::String &error) {
      juce::MessageManager::callAsync([this, ok, error, name] {
        if (ok)
          loadedPluginName = name;
        statusLabel.setText(ok ? ("Loaded " + name + ". Play the keyboard.")
                               : ("Load failed: " + error),
                            juce::dontSendNotification);
        repaint();
      });
    });
  }

  void selectTab(int index) {
    active = index;
    for (int i = 0; i < tabs.size(); ++i) {
      tabs[i]->setColour(juce::TextButton::buttonColourId,
                         i == active ? kPanel3 : kPanel2);
      tabs[i]->setColour(juce::TextButton::textColourOffId,
                         i == active ? kText : kDim);
      tabs[i]->setColour(juce::TextButton::buttonOnColourId, kPanel3);
    }
    repaint();
  }

  static constexpr const char *kTabs[4] = {"Wiring", "Mix", "Visual", "Settings"};
  juce::AudioDeviceManager deviceManager;
  FanfareEngine engine;
  juce::MidiMessageCollector midiCollector;
  juce::MidiBuffer incomingMidi;
  juce::Rectangle<int> midiRect, pluginRect, outRect;
  juce::String midiDeviceName, audioDeviceName, loadedPluginName;
  juce::TextButton scanBtn{"Scan VST3"};
  juce::TextButton loadBtn{"Load"};
  juce::ComboBox pluginBox;
  juce::Label statusLabel;
  int lastPluginCount = -1;
  juce::OwnedArray<juce::TextButton> tabs;
  juce::TextButton panic;
  int active = 0;
};

class MainWindow : public juce::DocumentWindow {
public:
  explicit MainWindow(const juce::String &name)
      : DocumentWindow(name, kBg, DocumentWindow::allButtons) {
    setUsingNativeTitleBar(true);
    setContentOwned(new SurfaceComponent(), true);
    setResizable(true, false);
    setResizeLimits(1200, 760, 4096, 2160);
    centreWithSize(1600, 950);
    setVisible(true);
  }
  void closeButtonPressed() override {
    juce::JUCEApplication::getInstance()->systemRequestedQuit();
  }
};

class NextApplication : public juce::JUCEApplication {
public:
  const juce::String getApplicationName() override { return "Surface"; }
  const juce::String getApplicationVersion() override { return OPENRIG_VERSION_STRING; }
  bool moreThanOneInstanceAllowed() override { return false; }

  void initialise(const juce::String &) override {
    lookAndFeel = std::make_unique<SurfaceLookAndFeel>();
    juce::LookAndFeel::setDefaultLookAndFeel(lookAndFeel.get());
    mainWindow = std::make_unique<MainWindow>("Surface v" + getApplicationVersion());
  }
  void shutdown() override {
    mainWindow.reset();
    juce::LookAndFeel::setDefaultLookAndFeel(nullptr);
    lookAndFeel.reset();
  }
  void systemRequestedQuit() override { quit(); }

private:
  std::unique_ptr<SurfaceLookAndFeel> lookAndFeel;
  std::unique_ptr<MainWindow> mainWindow;
};

} // namespace surface

START_JUCE_APPLICATION(surface::NextApplication)
