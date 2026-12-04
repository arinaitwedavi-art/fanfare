/*
  Surface — live keyboard host. New UI on the Fanfare engine.
  Flat, hairline, Segoe UI, 56px single header, animated, DPI-aware.
*/
#include <JuceHeader.h>
#include "Version.h"
#include "FanfareEngine.h"
#include "AppSettings.h"
#include "MidiFeedbackBus.h"
#include "FanfareConstants.h"

namespace surface {

// ================= palette =================
static juce::Colour kBg, kPanel, kFrame, kCard, kCard2, kLine, kEdge;
static juce::Colour kText, kMuted, kAccent, kAccentInk;
static juce::Colour kRed, kGreen, kAmber, kSky, kPurple, kOrange;

struct ThemeDef {
  const char *name;
  juce::uint32 dkBg, dkAcc, ltBg, ltAcc;
};
static const ThemeDef kThemes[10] = {
  {"Graphite",  0xff08090b, 0xff2dd4bf, 0xffeef0f3, 0xff0d9488},
  {"Tokyo",     0xff16161e, 0xff7aa2f7, 0xfff5f6f8, 0xff3b82f6},
  {"Catppuccin",0xff1e1e2e, 0xffcba6f7, 0xfff0eef8, 0xff8b5cf6},
  {"Gruvbox",   0xff1d2021, 0xffd79921, 0xfff6f1e4, 0xffb45309},
  {"Nord",      0xff2e3440, 0xff88c0d0, 0xffeef2f5, 0xff4c7a94},
  {"Kanagawa",  0xff1f1f28, 0xff7e9cd8, 0xfff1f1f5, 0xff41567c},
  {"Rose Pine", 0xff191724, 0xffebbcba, 0xfff5f0f0, 0xffb06660},
  {"Solarized", 0xff002b36, 0xff2aa198, 0xfffdf6e3, 0xff207a74},
  {"One Dark",  0xff282c34, 0xff61afef, 0xfff0f2f5, 0xff2f6fb0},
  {"GitHub",    0xff0d1117, 0xff58a6ff, 0xfff2f4f7, 0xff1f6feb},
};
static const juce::uint32 kAccentHues[8] = {
  0xff2dd4bf, 0xff38bdf8, 0xff3b82f6, 0xffa78bfa,
  0xfffb923c, 0xfffbbf24, 0xff4ade80, 0xfff43f5e};

void applySurfaceTheme(int theme, int mode, int accent) {
  theme = juce::jlimit(0, 9, theme);
  const bool light = (mode == 1);
  const auto d = kThemes[theme];
  juce::Colour bg(light ? d.ltBg : d.dkBg);
  juce::Colour acc(light ? d.ltAcc : d.dkAcc);
  if (accent >= 0)
    acc = juce::Colour(kAccentHues[juce::jlimit(0, 7, accent)]);

  kBg = bg;
  kPanel = light ? juce::Colour(0xffffffff) : juce::Colour(0xff0d0e11);
  kFrame = light ? juce::Colour(0xfff7f8fa) : juce::Colour(0xff111317);
  kCard = light ? juce::Colour(0xffffffff) : juce::Colour(0xff171a20);
  kCard2 = light ? juce::Colour(0xffeef1f5) : juce::Colour(0xff1e2229);
  kLine = light ? juce::Colour(0xffdfe3e9) : juce::Colour(0xff242830);
  kEdge = light ? juce::Colour(0xffcfd5de) : juce::Colour(0xff343a46);
  kText = light ? juce::Colour(0xff16181d) : juce::Colour(0xffe6e9ef);
  kMuted = light ? juce::Colour(0xff6b7280) : juce::Colour(0xff8b93a1);
  kAccent = acc;
  kAccentInk = light ? juce::Colour(0xffffffff) : juce::Colour(0xff04201b);
  kRed = juce::Colour(0xfff43f5e);
  kGreen = juce::Colour(0xff4ade80);
  kAmber = juce::Colour(0xfffbbf24);
  kSky = juce::Colour(0xff38bdf8);
  kPurple = juce::Colour(0xffa78bfa);
  kOrange = juce::Colour(0xfffb923c);

  auto &laf = juce::LookAndFeel::getDefaultLookAndFeel();
  laf.setColour(juce::ResizableWindow::backgroundColourId, kBg);
  laf.setColour(juce::TextButton::buttonColourId, kCard2);
  laf.setColour(juce::TextButton::buttonOnColourId, kAccent);
  laf.setColour(juce::TextButton::textColourOffId, kText);
  laf.setColour(juce::TextButton::textColourOnId, kAccentInk);
  laf.setColour(juce::Label::textColourId, kText);
  laf.setColour(juce::ComboBox::backgroundColourId, kCard2);
  laf.setColour(juce::ComboBox::textColourId, kText);
  laf.setColour(juce::ComboBox::outlineColourId, kLine);
  laf.setColour(juce::ComboBox::arrowColourId, kMuted);
  laf.setColour(juce::ToggleButton::textColourId, kText);
  laf.setColour(juce::ToggleButton::tickColourId, kAccent);
  laf.setColour(juce::PopupMenu::backgroundColourId, kCard);
  laf.setColour(juce::PopupMenu::textColourId, kText);
  laf.setColour(juce::PopupMenu::highlightedBackgroundColourId, kCard2);
  laf.setColour(juce::PopupMenu::highlightedTextColourId, kAccent);
  laf.setColour(juce::TextEditor::backgroundColourId, kCard2);
  laf.setColour(juce::TextEditor::textColourId, kText);
  laf.setColour(juce::TextEditor::outlineColourId, kLine);
}

class SurfaceLookAndFeel : public juce::LookAndFeel_V4 {
public:
  SurfaceLookAndFeel() {
    applySurfaceTheme(0, 0, -1);
    setThemeColours();
  }
  void setThemeColours() {
    setColour(juce::ResizableWindow::backgroundColourId, kBg);
    setColour(juce::TextButton::buttonColourId, kCard2);
    setColour(juce::TextButton::buttonOnColourId, kAccent);
    setColour(juce::TextButton::textColourOffId, kText);
    setColour(juce::TextButton::textColourOnId, kAccentInk);
    setColour(juce::Label::textColourId, kText);
    setColour(juce::ComboBox::backgroundColourId, kCard2);
    setColour(juce::ComboBox::textColourId, kText);
    setColour(juce::ComboBox::outlineColourId, kLine);
    setColour(juce::ComboBox::arrowColourId, kMuted);
    setColour(juce::ToggleButton::textColourId, kText);
    setColour(juce::ToggleButton::tickColourId, kAccent);
    setColour(juce::PopupMenu::backgroundColourId, kCard);
    setColour(juce::PopupMenu::textColourId, kText);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, kCard2);
    setColour(juce::PopupMenu::highlightedTextColourId, kAccent);
    setColour(juce::TextEditor::backgroundColourId, kCard2);
    setColour(juce::TextEditor::textColourId, kText);
    setColour(juce::TextEditor::outlineColourId, kLine);
  }
  juce::Font getTextButtonFont(juce::TextButton &, int h) override {
    return juce::Font(juce::FontOptions("Segoe UI", juce::jmin(14.0f, h * 0.5f),
                                        juce::Font::plain));
  }
};

// ================= small shared helpers =================
static void styleLabel(juce::Label &l, const juce::String &t) {
  l.setText(t, juce::dontSendNotification);
  l.setColour(juce::Label::textColourId, kMuted);
  l.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
}
static void styleCombo(juce::ComboBox &c) {
  c.setColour(juce::ComboBox::backgroundColourId, kCard2);
  c.setColour(juce::ComboBox::textColourId, kText);
  c.setColour(juce::ComboBox::outlineColourId, kLine);
  c.setColour(juce::ComboBox::arrowColourId, kMuted);
}
static juce::String dbText(float l) {
  if (l <= 0.001f)
    return "-inf dB";
  return juce::String(20.0 * std::log10(l), 1) + " dB";
}

// ================= main component =================
class SurfaceComponent : public juce::Component,
                         private juce::AudioIODeviceCallback,
                         private juce::MidiInputCallback,
                         private juce::Timer {
public:
  struct Widget {
    enum Kind { Fader, Knob, Button, Wheel, Pitch };
    Kind kind = Fader;
    juce::String id, label;
    juce::Colour colour { 0xff2dd4bf };
    float value = 0.5f;
    bool toggle = false;
    int cc = -1, channel = 1;
    bool showOnPhone = true;
    int paramIndex = -1, chainIndex = 0;
    juce::String paramId;
  };
  struct Device {
    juce::String id, name, sub;
    juce::Rectangle<int> b;
    juce::Colour hue { 0xff2dd4bf };
    bool inp = false, out = false;
    int slot = -1; // engine slot for plugins
  };
  struct Cable { juce::String a, b; };

  SurfaceComponent() {
    setOpaque(true);
    setWantsKeyboardFocus(true);
    themeIndex = Fanfare::AppSettings::getInstance().getInt("themeIndex", 0);
    themeMode = Fanfare::AppSettings::getInstance().getInt("themeMode", 0);
    accentIndex = Fanfare::AppSettings::getInstance().getInt("accentIndex", -1);
    reduceMotion = Fanfare::AppSettings::getInstance().getBool("reduceMotion", false);
    showHints = Fanfare::AppSettings::getInstance().getBool("showHints", true);
    plainFaders = Fanfare::AppSettings::getInstance().getBool("plainFaders", false);
    feedbackEnabled = Fanfare::AppSettings::getInstance().getBool("feedbackEnabled", true);
    feedbackDeviceId = Fanfare::AppSettings::getInstance().getString("feedbackDevice", {});
    applySurfaceTheme(themeIndex, themeMode, accentIndex);
    openFeedback();

    addAndMakeVisible(rigBtn);
    rigBtn.setButtonText("default");
    rigBtn.onClick = [this] { showRigMenu(); };

    for (int i = 0; i < 4; ++i) {
      auto *b = new juce::TextButton(kTabs[i]);
      b->setClickingTogglesState(false);
      b->onClick = [this, i] { selectTab(i); };
      addAndMakeVisible(b);
      tabs.add(b);
    }

    addAndMakeVisible(playBtn);
    playBtn.setButtonText("\xe2\x96\xb6"); // ▶
    playBtn.onClick = [this] {
      auto &clk = engine.getClickTrack();
      clk.setEnabled(!clk.isEnabled());
      updateClickButtons();
      saveRig();
    };
    addAndMakeVisible(tempoBtn);
    tempoBtn.setButtonText("96");
    tempoBtn.onClick = [this] { showClickPopover(); };
    addAndMakeVisible(sigBtn);
    sigBtn.setButtonText("4/4");
    sigBtn.onClick = [this] { showClickPopover(); };

    addAndMakeVisible(panic);
    panic.setButtonText("PANIC");
    panic.setColour(juce::TextButton::buttonColourId, kRed);
    panic.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    panic.onClick = [this] { panicAll(); };

    buildDefaultWidgets();
    buildDefaultDevices();

    deviceManager.initialise(2, 4, nullptr, true);
    deviceManager.addAudioCallback(this);
    deviceManager.addMidiInputDeviceCallback({}, this);
    loadRig();
    updateClickButtons();
    startTimerHz(30);
    repaint();
  }

  ~SurfaceComponent() override {
    stopTimer();
    saveRig();
    closeParamEditor();
    detachParamListener();
    feedbackOut.reset();
    deviceManager.removeMidiInputDeviceCallback({}, this);
    deviceManager.removeAudioCallback(this);
    engine.releaseAllPlugins();
  }

  // ============ paint ============
  void paint(juce::Graphics &g) override {
    g.fillAll(kBg);
    auto full = getLocalBounds();

    // header
    auto hdr = full.removeFromTop(56);
    g.setColour(kFrame);
    g.fillRect(hdr);
    g.setColour(kLine);
    g.fillRect(hdr.getX(), hdr.getBottom() - 1, hdr.getWidth(), 1);

    // logo
    auto logo = juce::Rectangle<int>(16, 15, 26, 26);
    g.setColour(kAccent);
    g.fillRoundedRectangle(logo.toFloat(), 7.0f);

    // app name + rig
    g.setColour(kText);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 15.0f, juce::Font::bold)));
    g.drawText("Surface", 50, 14, 80, 28, juce::Justification::centredLeft);

    // CPU / latency (right of metronome)
    g.setColour(kMuted);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::plain)));
    g.drawText("CPU 12%", getWidth() - 248, 18, 70, 20, juce::Justification::centredLeft);
    g.drawText("6.4 ms", getWidth() - 178, 18, 60, 20, juce::Justification::centredLeft);

    auto status = full.removeFromBottom(30);
    auto stage = full.reduced(16, 16);

    // status bar
    g.setColour(kFrame);
    g.fillRect(status);
    g.setColour(kLine);
    g.fillRect(status.getX(), status.getY(), status.getWidth(), 1);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
    g.setColour(kMuted);
    g.drawText("MIDI activity   Audio: " + audioDeviceName, status.reduced(16, 0),
               juce::Justification::centredLeft);
    g.drawText(clockText(), status.reduced(16, 0), juce::Justification::centredRight);

    // stage background
    g.setColour(kPanel);
    g.fillRoundedRectangle(stage.toFloat(), 18.0f);

    if (settingsOpen) {
      paintSettings(g, hdr);
      return;
    }

    const float fade = pageFade;
    if (fade < 1.0f)
      g.setOpacity(fade);
    if (active == 0)
      paintWiring(g, stage);
    else if (active == 1)
      paintMix(g, stage);
    else
      paintVisual(g, stage);
    g.setOpacity(1.0f);

    if (active == 0 && showHints)
      drawHint(g, "Drag a device to move it · drag from a port to connect · click a cable to remove · double-click to edit");
    else if (active == 2 && showHints && !editMode)
      drawHint(g, "Edit to change widgets · touch a widget to play it");
  }

  void drawHint(juce::Graphics &g, const juce::String &text) {
    auto r = getLocalBounds().removeFromBottom(30 + 6).removeFromTop(16);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
    g.setColour(kMuted);
    g.drawText(text, r.withX(24).withRight(getWidth() - 24), juce::Justification::centredLeft);
  }

  juce::String clockText() {
    const auto t = juce::Time::getCurrentTime();
    return t.getHours() + ":" + t.getMinutes();
  }

  void paintWiring(juce::Graphics &g, juce::Rectangle<int> stage) {
    // cables
    g.setColour(kMuted);
    for (auto &c : cables) {
      auto p1 = portPoint(c.a, true);
      auto p2 = portPoint(c.b, false);
      if (p1.x < 0 || p2.x < 0)
        continue;
      juce::Path p;
      p.startNewSubPath(p1);
      const float dx = juce::jmax(50.0f, std::abs(p2.x - p1.x) * 0.5f);
      p.cubicTo(p1.x + dx, p1.y, p2.x - dx, p2.y, p2.x, p2.y);
      g.strokePath(p, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved,
                                           juce::PathStrokeType::rounded));
    }
    // drag cable preview
    if (draggingCable) {
      auto p1 = portPoint(dragFrom, true);
      juce::Path p;
      p.startNewSubPath(p1);
      const float dx = juce::jmax(50.0f, std::abs(dragPos.x - p1.x) * 0.5f);
      p.cubicTo(p1.x + dx, p1.y, dragPos.x - dx, dragPos.y, dragPos.x, dragPos.y);
      g.setColour(kAccent);
      g.strokePath(p, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved,
                                           juce::PathStrokeType::rounded));
    }
    // devices
    for (auto &d : devices) {
      const bool sel = (d.id == selectedDevice);
      g.setColour(d.hue.withAlpha(0.13f).interpolatedWith(kCard, 0.0f));
      g.setColour(kCard);
      g.fillRoundedRectangle(d.b.toFloat(), 14.0f);
      g.setColour(sel ? kAccent : kLine);
      g.drawRoundedRectangle(d.b.toFloat(), 14.0f, sel ? 2.0f : 1.0f);
      g.setColour(kText);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 15.0f, juce::Font::bold)));
      g.drawText(d.name, d.b.getX() + 20, d.b.getY() + 14, d.b.getWidth() - 40, 24,
                 juce::Justification::centredLeft);
      g.setColour(kMuted);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
      g.drawText(d.sub, d.b.getX() + 20, d.b.getY() + 42, d.b.getWidth() - 40, 40,
                 juce::Justification::topLeft);
      // ports
      if (d.inp) {
        g.setColour(d.hue);
        g.fillEllipse(d.b.getX() - 7.0f, d.b.getCentreY() - 7.0f, 14.0f, 14.0f);
      }
      if (d.out) {
        g.setColour(d.hue);
        g.fillEllipse(d.b.getRight() - 7.0f, d.b.getCentreY() - 7.0f, 14.0f, 14.0f);
      }
    }
    // add button
    auto add = juce::Rectangle<int>(stage.getRight() - 140, stage.getY() + 16, 124, 38);
    g.setColour(kAccent);
    g.fillRoundedRectangle(add.toFloat(), 9.0f);
    g.setColour(kAccentInk);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::bold)));
    g.drawText("+ Add device", add, juce::Justification::centred);
    addBtnRect = add;
  }

  void paintMix(juce::Graphics &g, juce::Rectangle<int> stage) {
    std::vector<juce::String> names;
    std::vector<int> slots;
    names.push_back("Master");
    slots.push_back(-1);
    int s = 0;
    for (auto &d : devices)
      if (d.slot >= 0) {
        names.push_back(d.name);
        slots.push_back(d.slot);
        if (++s >= 4)
          break;
      }
    names.push_back("Audio In");
    slots.push_back(-2);

    const int n = (int)names.size();
    const int fw = 110, mw = 14, gap = 46;
    const int total = n * (fw + mw + gap) - gap;
    int x = stage.getCentreX() - total / 2;
    const int top = stage.getY() + 40;
    const int h = stage.getHeight() - 120;

    const juce::Colour hues[6] = { kAccent, kSky, kAmber, kPurple, kGreen, kOrange };
    for (int i = 0; i < n; ++i) {
      const auto hue = hues[i % 6];
      g.setColour(kText);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 14.0f, juce::Font::bold)));
      g.drawText(names[i], x - 20, top - 28, fw + mw + 40, 22, juce::Justification::centred);

      // meter (signal level, independent of fader)
      const float peak = slotPeak(slots[i]);
      const int segs = 20;
      const float segH = (float)h / segs;
      for (int j = 0; j < segs; ++j) {
        const float f = (float)(j + 1) / segs;
        const juce::Colour c = f < 0.70f ? kGreen : f < 0.90f ? kAmber : kRed;
        const bool on = peak >= f - 1e-4f;
        if (on) {
          g.setColour(c);
          g.fillRoundedRectangle((float)x, top + (segs - 1 - j) * segH + 2, mw, segH - 4, 3.0f);
        }
      }

      // fader
      const float lvl = slots[i] >= 0 ? engine.getSlot(slots[i])->getFohLevel() : 0.8f;
      juce::Rectangle<float> track((float)(x + mw + 8), (float)top, (float)fw, (float)h);
      g.setColour(kBg);
      g.fillRoundedRectangle(track, 12.0f);
      const float fh = juce::jlimit(0.0f, 1.0f, lvl) * (h - 16.0f);
      juce::Rectangle<float> fill(track.getX() + 8, track.getBottom() - 8 - fh,
                                  track.getWidth() - 16, fh);
      if (plainFaders) {
        g.setColour(hue);
        g.fillRoundedRectangle(fill, 8.0f);
      } else {
        g.setColour(hue.withAlpha(0.85f));
        g.fillRoundedRectangle(fill, 8.0f);
        g.setColour(juce::Colours::white.withAlpha(0.5f));
        g.fillRoundedRectangle(fill.withHeight(3.0f).withBottom(fill.getY() + 3.0f), 2.0f);
      }

      g.setColour(kMuted);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
      g.drawText(dbText(lvl), x - 20, top + h + 10, fw + mw + 40, 20,
                 juce::Justification::centred);

      x += fw + mw + gap;
      mixSlots[i] = slots[i];
      mixX[i] = (int)(track.getX());
      mixW[i] = (int)track.getWidth();
    }
    mixCount = n;
    mixTop = top;
    mixHeight = h;
  }

  float slotPeak(int slot) {
    if (slot >= 0) {
      auto *s = engine.getSlot(slot);
      return s ? juce::jlimit(0.0f, 1.0f, s->getLeftPeak()) : 0.0f;
    }
    if (slot == -1) {
      float m = 0.0f;
      for (int i = 0; i < engine.getNumSlots(); ++i)
        if (auto *s = engine.getSlot(i))
          m = juce::jmax(m, s->getLeftPeak());
      return juce::jlimit(0.0f, 1.0f, m);
    }
    return 0.0f;
  }

  void paintVisual(juce::Graphics &g, juce::Rectangle<int> stage) {
    auto area = stage.reduced(24, 16);
    // toolbar
    auto tb = area.removeFromTop(44);
    auto edit = tb.removeFromRight(96);
    g.setColour(editMode ? kAccent : kCard);
    g.fillRoundedRectangle(edit.toFloat(), 9.0f);
    g.setColour(editMode ? kAccentInk : kText);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::bold)));
    g.drawText(editMode ? "Done" : "Edit", edit, juce::Justification::centred);
    editBtnRect = edit;

    const int bottom = editMode ? 236 : 16;
    auto content = area.withTrimmedBottom(bottom);

    // faders row
    const int fw = 96, kh = 190;
    int fx = content.getX() + 8;
    for (int i = 0; i < 8; ++i) {
      drawWidgetFader(g, widgets[i], fx, content.getY() + 10, fw, kh, i);
      fx += fw + 12;
    }
    // master fader (widget 8)
    drawWidgetFader(g, widgets[8], content.getRight() - 96 - 16, content.getY() + 10, fw,
                    kh + 30, 8);

    // knobs row (widgets 9..16)
    const int ky = content.getY() + kh + 40;
    int kx = content.getX() + 30;
    for (int i = 9; i < 17; ++i) {
      drawWidgetKnob(g, widgets[i], kx, ky, i);
      kx += 96;
    }
    // buttons row (widgets 17..24)
    const int by = ky + 100;
    int bx = content.getX() + 8;
    for (int i = 17; i < 25; ++i) {
      drawWidgetButton(g, widgets[i], bx, by, 96, 52, i);
      bx += 96 + 8;
    }
    // M/S under faders (widgets 25..40)
    for (int i = 0; i < 8; ++i) {
      const int mx = content.getX() + 8 + i * (fw + 12);
      drawWidgetButton(g, widgets[25 + i], mx, content.getY() + kh + 12, 44, 30, 25 + i); // M
      drawWidgetButton(g, widgets[33 + i], mx + 52, content.getY() + kh + 12, 44, 30,
                       33 + i); // S
    }
    // master stop
    drawWidgetButton(g, widgets[41], content.getRight() - 96 - 16, by, 96, 52, 41);

    // side: mod wheel + pitch bend
    auto side = content.removeFromRight(0);
    side = content;
    juce::ignoreUnused(side);
    drawModWheel(g, content);
    drawPitchBend(g, content);

    if (editMode && selectedWidget >= 0 && selectedWidget < (int)widgets.size())
      paintEditPanel(g, stage);
  }

  void drawWidgetFader(juce::Graphics &g, const Widget &w, int x, int y, int wd, int ht,
                       int idx) {
    juce::Rectangle<float> track((float)x, (float)y, (float)wd, (float)ht);
    g.setColour(kBg);
    g.fillRoundedRectangle(track, 10.0f);
    const float fh = juce::jlimit(0.0f, 1.0f, w.value) * (ht - 12.0f);
    juce::Rectangle<float> fill(track.getX() + 6, track.getBottom() - 6 - fh,
                                track.getWidth() - 12, fh);
    g.setColour(w.colour.withAlpha(plainFaders ? 1.0f : 0.85f));
    g.fillRoundedRectangle(fill, 6.0f);
    if (!plainFaders) {
      g.setColour(juce::Colours::white.withAlpha(0.5f));
      g.fillRoundedRectangle(fill.withHeight(3.0f).withBottom(fill.getY() + 3.0f), 2.0f);
    }
    g.setColour(kMuted);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
    g.drawText(w.label, x - 20, y + ht + 6, wd + 40, 18, juce::Justification::centred);
    widgetRects[idx] = track.toNearestInt();
  }

  void drawWidgetKnob(juce::Graphics &g, const Widget &w, int x, int y, int idx) {
    const int r = 34;
    juce::Rectangle<float> c((float)x, (float)y, 68.0f, 68.0f);
    g.setColour(kCard);
    g.fillEllipse(c);
    g.setColour(kLine);
    g.drawEllipse(c, 1.0f);
    const float ang = -2.356194f + 4.712389f * juce::jlimit(0.0f, 1.0f, w.value);
    g.setColour(w.colour);
    juce::Path arc;
    arc.addCentredArc(x + 34.0f, y + 34.0f, 30.0f, 30.0f, 0.0f, -2.356194f, ang, true);
    g.strokePath(arc, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved,
                                            juce::PathStrokeType::rounded));
    g.setColour(kText);
    g.drawLine(x + 34.0f, y + 34.0f,
               x + 34.0f + std::cos(ang) * 22.0f, y + 34.0f + std::sin(ang) * 22.0f, 3.0f);
    g.setColour(kMuted);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
    g.drawText(w.label, x - 14, y + 72, 96, 18, juce::Justification::centred);
    widgetRects[idx] = c.toNearestInt();
  }

  void drawWidgetButton(juce::Graphics &g, const Widget &w, int x, int y, int wd, int ht,
                        int idx) {
    const bool on = w.value > 0.5f;
    juce::Rectangle<float> r((float)x, (float)y, (float)wd, (float)ht);
    g.setColour(on ? w.colour : kCard2);
    g.fillRoundedRectangle(r, 10.0f);
    g.setColour(on ? kAccentInk : kText);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::bold)));
    g.drawText(w.label, r, juce::Justification::centred);
    widgetRects[idx] = r.toNearestInt();
  }

  void drawModWheel(juce::Graphics &g, juce::Rectangle<int> content) {
    auto r = juce::Rectangle<int>(content.getRight() - 200, content.getY() + 10, 80, 200);
    g.setColour(kBg);
    g.fillRoundedRectangle(r.toFloat(), 12.0f);
    const float fh = juce::jlimit(0.0f, 1.0f, modWheel) * (r.getHeight() - 24.0f);
    juce::Rectangle<float> fill((float)(r.getX() + 12), r.getBottom() - 12.0f - fh,
                                r.getWidth() - 24.0f, fh);
    g.setColour(kAccent.withAlpha(0.85f));
    g.fillRoundedRectangle(fill, 8.0f);
    g.setColour(kMuted);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
    g.drawText("Mod wheel", r.getX() - 10, r.getBottom() + 6, 100, 18,
               juce::Justification::centred);
    wheelRect = r;
  }

  void drawPitchBend(juce::Graphics &g, juce::Rectangle<int> content) {
    auto r = juce::Rectangle<int>(content.getRight() - 200, content.getY() + 230, 200, 46);
    g.setColour(kBg);
    g.fillRoundedRectangle(r.toFloat(), 12.0f);
    g.setColour(kEdge);
    g.fillRect(r.getCentreX() - 1, r.getY() + 8, 2, r.getHeight() - 16);
    const float cx = r.getX() + (pitch * r.getWidth());
    g.setColour(kSky);
    g.fillRoundedRectangle(cx - 13.0f, (float)(r.getY() + 6), 26.0f, r.getHeight() - 12.0f, 8.0f);
    g.setColour(kMuted);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
    g.drawText("Pitch bend", r.getX(), r.getBottom() + 6, 200, 18,
               juce::Justification::centred);
    pitchRect = r;
  }

  void paintEditPanel(juce::Graphics &g, juce::Rectangle<int> stage) {
    auto p = juce::Rectangle<int>(stage.getX() + 16, stage.getBottom() - 16 - 210,
                                  stage.getWidth() - 32, 210);
    g.setColour(kCard);
    g.fillRoundedRectangle(p.toFloat(), 16.0f);
    g.setColour(kLine);
    g.drawRoundedRectangle(p.toFloat(), 16.0f, 1.0f);

    const char *tn[4] = {"Widget", "Parameter", "MIDI", "Style"};
    int tx = p.getX() + 18;
    for (int i = 0; i < 4; ++i) {
      auto tr = juce::Rectangle<int>(tx, p.getY() + 14, 86, 32);
      if (i == editTab) {
        g.setColour(kCard2);
        g.fillRoundedRectangle(tr.toFloat(), 8.0f);
      }
      g.setColour(i == editTab ? kText : kMuted);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f,
                                             i == editTab ? juce::Font::bold
                                                          : juce::Font::plain)));
      g.drawText(tn[i], tr, juce::Justification::centred);
      editTabRects[i] = tr;
      tx += 92;
    }
    auto done = juce::Rectangle<int>(p.getRight() - 86, p.getY() + 14, 68, 32);
    g.setColour(kCard2);
    g.fillRoundedRectangle(done.toFloat(), 8.0f);
    g.setColour(kText);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::bold)));
    g.drawText("Done", done, juce::Justification::centred);
    editDoneRect = done;

    const auto &w = widgets[selectedWidget];
    auto body = juce::Rectangle<int>(p.getX() + 18, p.getY() + 56, p.getWidth() - 36,
                                     p.getHeight() - 66);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::plain)));
    g.setColour(kText);
    if (editTab == 0) {
      g.drawText(w.kind == Widget::Fader ? "Fader · " + w.label
                 : w.kind == Widget::Knob ? "Knob · " + w.label : "Button · " + w.label,
                 body.removeFromTop(30), juce::Justification::centredLeft);
      auto learn = body.removeFromTop(44).removeFromLeft(140);
      g.setColour(kAccent);
      g.fillRoundedRectangle(learn.toFloat(), 9.0f);
      g.setColour(kAccentInk);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::bold)));
      g.drawText("+ Add widget", learn, juce::Justification::centred);
      addWBtnRect = learn;
    } else if (editTab == 1) {
      g.setColour(kMuted);
      g.drawText("Target", body.removeFromTop(22), juce::Justification::centredLeft);
      g.setColour(kText);
      g.drawText(paramTarget(w), body.removeFromTop(28), juce::Justification::centredLeft);
      auto learn = body.removeFromTop(44).removeFromLeft(140);
      g.setColour(kAccent);
      g.fillRoundedRectangle(learn.toFloat(), 9.0f);
      g.setColour(kAccentInk);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::bold)));
      g.drawText("Learn", learn, juce::Justification::centred);
      learnBtnRect = learn;
      g.setColour(kMuted);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
      g.drawText(learnStatus, body.removeFromTop(24), juce::Justification::centredLeft);
    } else if (editTab == 2) {
      g.setColour(kMuted);
      g.drawText("CC", body.removeFromTop(22), juce::Justification::centredLeft);
      g.setColour(kText);
      g.drawText(w.cc >= 0 ? "CC " + juce::String(w.cc) + " · Ch " + juce::String(w.channel)
                           : "Not bound",
                 body.removeFromTop(28), juce::Justification::centredLeft);
      auto learn = body.removeFromTop(44).removeFromLeft(140);
      g.setColour(kAccent);
      g.fillRoundedRectangle(learn.toFloat(), 9.0f);
      g.setColour(kAccentInk);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::bold)));
      g.drawText("Learn", learn, juce::Justification::centred);
      midiLearnBtnRect = learn;
    } else {
      g.setColour(kMuted);
      g.drawText("Colour", body.removeFromTop(24), juce::Justification::centredLeft);
      const juce::Colour sw[7] = { kAccent, kSky, kAmber, kPurple, kGreen, kOrange, kRed };
      for (int i = 0; i < 7; ++i) {
        auto c = juce::Rectangle<int>(body.getX() + i * 34, body.getY() + 10, 26, 26);
        g.setColour(sw[i]);
        g.fillEllipse(c.toFloat());
        swatchRects[i] = c;
      }
    }
  }

  juce::String paramTarget(const Widget &w) {
    if (w.paramIndex >= 0) {
      auto *slot = engine.getSlot(w.chainIndex);
      if (slot)
        if (auto *pl = slot->getPluginInstance(w.chainIndex))
          if (w.paramIndex < (int)pl->getParameters().size())
            return pl->getParameters()[w.paramIndex]->getName(40);
    }
    return "No target";
  }

  // ============ settings dropdown ============
  void paintSettings(juce::Graphics &g, juce::Rectangle<int> hdr) {
    auto main = getLocalBounds().withTrimmedTop(56);
    g.setColour(juce::Colours::black.withAlpha(0.45f));
    g.fillRect(main);

    auto d = juce::Rectangle<int>(getWidth() / 2 - 430, 64, 860, 560);
    g.setColour(kCard);
    g.fillRoundedRectangle(d.toFloat(), 16.0f);
    g.setColour(kLine);
    g.drawRoundedRectangle(d.toFloat(), 16.0f, 1.0f);
    settingsRect = d;

    const char *tn[4] = {"Audio & MIDI", "Appearance", "Shortcuts", "About"};
    int tx = d.getX() + 20;
    for (int i = 0; i < 4; ++i) {
      auto tr = juce::Rectangle<int>(tx, d.getY() + 14, 110, 32);
      if (i == settingsTab) {
        g.setColour(kCard2);
        g.fillRoundedRectangle(tr.toFloat(), 8.0f);
      }
      g.setColour(i == settingsTab ? kText : kMuted);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f,
                                             i == settingsTab ? juce::Font::bold
                                                              : juce::Font::plain)));
      g.drawText(tn[i], tr, juce::Justification::centred);
      settingsTabRects[i] = tr;
      tx += 118;
    }

    auto body = juce::Rectangle<int>(d.getX() + 24, d.getY() + 58, d.getWidth() - 48,
                                     d.getHeight() - 74);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::plain)));
    if (settingsTab == 0) {
      settingsRow(g, body, "Driver", "ASIO · WASAPI");
      settingsRow(g, body, "Device", "Focusrite USB ASIO");
      settingsRow(g, body, "Sample rate", "48000 Hz (locked)");
      settingsRow(g, body, "Buffer", "128 samples");
      settingsRow(g, body, "MIDI input", "Nord Stage · channels 1-16");
      settingsRow(g, body, "Feedback", "MIDI Surface · CC");
      settingsRow(g, body, "CPU sheltering", "On");
      settingsRow(g, body, "DSP threads", "Auto");
    } else if (settingsTab == 1) {
      g.setColour(kMuted);
      g.drawText("Theme", body.removeFromTop(24), juce::Justification::centredLeft);
      const int cw = (body.getWidth() - 32) / 5;
      for (int i = 0; i < 10; ++i) {
        auto c = juce::Rectangle<int>(body.getX() + (i % 5) * (cw + 8),
                                      body.getY() + 10 + (i / 5) * 58, cw, 48);
        g.setColour(i == themeIndex ? kCard2 : kCard);
        g.fillRoundedRectangle(c.toFloat(), 10.0f);
        if (i == themeIndex) {
          g.setColour(kAccent);
          g.drawRoundedRectangle(c.toFloat(), 10.0f, 2.0f);
        }
        g.setColour(kText);
        g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::bold)));
        g.drawText(kThemes[i].name, c.reduced(8, 4), juce::Justification::centredLeft);
        themeRects[i] = c;
      }
      g.setColour(kMuted);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
      g.drawText("Accent", body.withTrimmedTop(140).removeFromTop(22),
                 juce::Justification::centredLeft);
      for (int i = 0; i < 8; ++i) {
        auto c = juce::Rectangle<int>(body.getX() + i * 34, body.getY() + 170, 26, 26);
        g.setColour(juce::Colour(kAccentHues[i]));
        g.fillEllipse(c.toFloat());
        if (accentIndex == i) {
          g.setColour(kText);
          g.drawEllipse(c.toFloat().expanded(2.0f), 2.0f);
        }
        accentRects[i] = c;
      }
    } else if (settingsTab == 2) {
      const char *keys[5] = {"Esc", "Delete", "Double-click", "Double-click rig", "Scroll metro"};
      const char *vals[5] = {"PANIC — all notes off", "Delete selected device / widget",
                             "Open device settings", "Rename the rig",
                             "Change BPM"};
      for (int i = 0; i < 5; ++i) {
        g.setColour(kAccent);
        g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::bold)));
        g.drawText(keys[i], body.removeFromTop(34).removeFromLeft(150),
                   juce::Justification::centredLeft);
        g.setColour(kMuted);
        g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::plain)));
        g.drawText(vals[i], body.removeFromTop(34), juce::Justification::centredLeft);
      }
    } else {
      g.setColour(kText);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 18.0f, juce::Font::bold)));
      g.drawText("Surface", body.removeFromTop(30), juce::Justification::centredLeft);
      g.setColour(kMuted);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::plain)));
      g.drawText("Version " OPENRIG_VERSION_STRING " · Windows x64", body.removeFromTop(26),
                 juce::Justification::centredLeft);
      g.drawText("GPL / AGPL · Fanfare engine + JUCE", body.removeFromTop(26),
                 juce::Justification::centredLeft);
      g.drawText("Source: github.com/arinaitwedavi-art/fanfare", body.removeFromTop(26),
                 juce::Justification::centredLeft);
    }
  }

  void settingsRow(juce::Graphics &g, juce::Rectangle<int> &body, const juce::String &k,
                   const juce::String &v) {
    auto r = body.removeFromTop(44);
    g.setColour(kMuted);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f, juce::Font::plain)));
    g.drawText(k, r.removeFromLeft(200), juce::Justification::centredLeft);
    g.setColour(kText);
    g.drawText(v, r, juce::Justification::centredLeft);
  }

  // ============ interaction ============
  void resized() override {
    const int w = getWidth();
    rigBtn.setBounds(84, 15, 90, 26);
    const int tabW = 96;
    int tx = w / 2 - (tabW * 4) / 2 + 96;
    for (int i = 0; i < 4; ++i) {
      tabs[i]->setBounds(tx, 14, tabW - 6, 28);
      tx += tabW;
    }
    playBtn.setBounds(w - 388, 16, 32, 24);
    tempoBtn.setBounds(w - 352, 16, 44, 24);
    sigBtn.setBounds(w - 304, 16, 44, 24);
    panic.setBounds(w - 96, 13, 82, 30);
  }

  void selectTab(int index) {
    if (index == 3) {
      settingsOpen = !settingsOpen;
      settingsTab = 0;
      repaint();
      return;
    }
    if (active != index)
      pageFade = 0.0f;
    active = index;
    settingsOpen = false;
    repaint();
  }

  void mouseDown(const juce::MouseEvent &e) override {
    const auto p = e.getPosition();
    if (settingsOpen) {
      if (!settingsRect.contains(p)) {
        settingsOpen = false;
        repaint();
        return;
      }
      for (int i = 0; i < 4; ++i)
        if (settingsTabRects[i].contains(p)) {
          settingsTab = i;
          repaint();
          return;
        }
      if (settingsTab == 1) {
        for (int i = 0; i < 10; ++i)
          if (themeRects[i].contains(p)) {
            themeIndex = i;
            applySurfaceTheme(themeIndex, themeMode, accentIndex);
            saveRig();
            repaint();
            return;
          }
        for (int i = 0; i < 8; ++i)
          if (accentRects[i].contains(p)) {
            accentIndex = i;
            applySurfaceTheme(themeIndex, themeMode, accentIndex);
            saveRig();
            repaint();
            return;
          }
      }
      return;
    }

    if (active == 0) {
      if (addBtnRect.contains(p)) {
        addDevice();
        repaint();
        return;
      }
      // port out -> start cable
      for (auto &d : devices) {
        if (d.out) {
          auto pr = juce::Rectangle<int>(d.b.getRight() - 7, d.b.getCentreY() - 7, 14, 14);
          if (pr.contains(p)) {
            draggingCable = true;
            dragFrom = d.id;
            dragPos = p.toFloat();
            repaint();
            return;
          }
        }
      }
      // device select/drag
      for (auto &d : devices) {
        if (d.b.contains(p)) {
          selectedDevice = d.id;
          dragDevice = d.id;
          dragStart = p;
          repaint();
          return;
        }
      }
      selectedDevice.clear();
      repaint();
    } else if (active == 1) {
      for (int i = 0; i < mixCount; ++i) {
        juce::Rectangle<int> f(mixX[i], mixTop, mixW[i], mixHeight);
        if (f.contains(p)) {
          dragMix = i;
          applyMix(p, f, i);
          repaint();
          return;
        }
      }
    } else if (active == 2) {
      if (editBtnRect.contains(p)) {
        editMode = !editMode;
        if (!editMode)
          selectedWidget = -1;
        repaint();
        return;
      }
      if (editMode) {
        for (int i = 0; i < 4; ++i)
          if (editTabRects[i].contains(p)) {
            editTab = i;
            repaint();
            return;
          }
        if (editDoneRect.contains(p)) {
          editMode = false;
          selectedWidget = -1;
          repaint();
          return;
        }
        if (editTab == 0 && addWBtnRect.contains(p)) {
          showAddWidgetMenu();
          return;
        }
        if (editTab == 1 && learnBtnRect.contains(p)) {
          startParameterLearn();
          return;
        }
        if (editTab == 2 && midiLearnBtnRect.contains(p)) {
          midiLearnWidget.store(selectedWidget);
          learnStatus = "Move a CC from the phone or keyboard.";
          repaint();
          return;
        }
        if (editTab == 3)
          for (int i = 0; i < 7; ++i)
            if (swatchRects[i].contains(p)) {
              widgets[selectedWidget].colour =
                  juce::Colour(kAccentHues[juce::jmin(7, i)]);
              saveRig();
              repaint();
              return;
            }
      }
      if (wheelRect.contains(p)) {
        dragWheel = true;
        applyWheel(p);
        repaint();
        return;
      }
      if (pitchRect.contains(p)) {
        dragPitch = true;
        applyPitch(p);
        repaint();
        return;
      }
      // widget hit
      for (int i = (int)widgets.size() - 1; i >= 0; --i) {
        if (widgetRects[i].contains(p)) {
          if (editMode) {
            selectedWidget = i;
            repaint();
          } else if (widgets[i].kind == Widget::Button) {
            widgets[i].value = widgets[i].toggle ? (widgets[i].value > 0.5f ? 0.0f : 1.0f)
                                                 : 1.0f;
            applyWidgetToPlugin(widgets[i]);
            pushWidget(widgets[i]);
            repaint();
          } else {
            dragWidget = i;
            dragStart = p;
            startValue = widgets[i].value;
            applyWidget(p, i);
            repaint();
          }
          return;
        }
      }
    }
  }

  void mouseDrag(const juce::MouseEvent &e) override {
    const auto p = e.getPosition();
    if (active == 0 && draggingCable) {
      dragPos = p.toFloat();
      repaint();
      return;
    }
    if (active == 0 && dragDevice.isNotEmpty()) {
      auto it = std::find_if(devices.begin(), devices.end(),
                             [this](const Device &d) { return d.id == dragDevice; });
      if (it != devices.end()) {
        it->b.setPosition(juce::Point<int>(
            juce::jlimit(20, getWidth() - it->b.getWidth() - 40, p.x),
            juce::jlimit(80, getHeight() - it->b.getHeight() - 80, p.y)));
        repaint();
      }
      return;
    }
    if (active == 1 && dragMix >= 0) {
      juce::Rectangle<int> f(mixX[dragMix], mixTop, mixW[dragMix], mixHeight);
      applyMix(p, f, dragMix);
      repaint();
      return;
    }
    if (active == 2 && dragWheel) {
      applyWheel(p);
      repaint();
      return;
    }
    if (active == 2 && dragPitch) {
      applyPitch(p);
      repaint();
      return;
    }
    if (active == 2 && dragWidget >= 0) {
      applyWidget(p, dragWidget);
      repaint();
    }
  }

  void mouseUp(const juce::MouseEvent &e) override {
    const auto p = e.getPosition();
    if (draggingCable) {
      draggingCable = false;
      for (auto &d : devices)
        if (d.inp) {
          auto pr = juce::Rectangle<int>(d.b.getX() - 7, d.b.getCentreY() - 7, 14, 14);
          if (pr.contains(p) && d.id != dragFrom) {
            bool dup = false;
            for (auto &c : cables)
              if (c.a == dragFrom && c.b == d.id)
                dup = true;
            if (!dup)
              cables.push_back({dragFrom, d.id});
          }
        }
      saveRig();
      repaint();
    }
    dragDevice.clear();
    dragMix = -1;
    dragWidget = -1;
    dragWheel = dragPitch = false;
    if (dragPitchNow) {
      pitch = 0.5f;
      dragPitchNow = false;
    }
    saveRig();
  }

  bool keyPressed(const juce::KeyPress &key) override {
    if (key == juce::KeyPress::escapeKey) {
      if (settingsOpen)
        settingsOpen = false;
      else if (editMode)
        editMode = false;
      else
        panicAll();
      repaint();
      return true;
    }
    if (key == juce::KeyPress::deleteKey || key == juce::KeyPress::backspaceKey) {
      if (active == 0 && selectedDevice.isNotEmpty()) {
        devices.erase(std::remove_if(devices.begin(), devices.end(),
                                     [this](const Device &d) {
                                       return d.id == selectedDevice;
                                     }),
                      devices.end());
        cables.erase(std::remove_if(cables.begin(), cables.end(),
                                    [this](const Cable &c) {
                                      return c.a == selectedDevice ||
                                             c.b == selectedDevice;
                                    }),
                     cables.end());
        selectedDevice.clear();
        saveRig();
        repaint();
        return true;
      }
      if (active == 2 && editMode && selectedWidget >= 0 &&
          selectedWidget < (int)widgets.size()) {
        widgets.erase(widgets.begin() + selectedWidget);
        selectedWidget = -1;
        saveRig();
        repaint();
        return true;
      }
    }
    return false;
  }

  void mouseWheelMove(const juce::MouseEvent &e, const juce::MouseWheelDetails &w) override {
    if (active == 2 || settingsOpen)
      return;
    auto &clk = engine.getClickTrack();
    clk.setBpm(juce::jlimit(40.0f, 240.0f, clk.getBpm() + (w.deltaY < 0 ? 1.0f : -1.0f)));
    updateClickButtons();
    saveRig();
  }

  // ============ wiring helpers ============
  juce::Point<float> portPoint(const juce::String &id, bool out) {
    for (auto &d : devices)
      if (d.id == id)
        return out ? juce::Point<float>((float)d.b.getRight(), (float)d.b.getCentreY())
                   : juce::Point<float>((float)d.b.getX(), (float)d.b.getCentreY());
    return {-1.0f, -1.0f};
  }

  void addDevice() {
    juce::String id = "dev" + juce::String(deviceCounter++);
    Device d;
    d.id = id;
    d.name = "New plugin";
    d.sub = "VST3 · audio + MIDI";
    d.b = juce::Rectangle<int>(240 + (deviceCounter % 3) * 60, 120 + (deviceCounter % 2) * 60,
                               220, 100);
    d.hue = kSky;
    d.inp = true;
    d.out = true;
    d.slot = 0;
    devices.push_back(d);
    saveRig();
  }

  void buildDefaultDevices() {
    devices.clear();
    devices.push_back({"midi", "MIDI In", "Nord Stage · 16 parts",
                       {60, 90, 220, 100}, kAccent, false, true, -1});
    devices.push_back({"pad", "Pad strings", "VST3 · audio + MIDI",
                       {380, 90, 220, 100}, kPurple, true, true, 0});
    devices.push_back({"arp", "Arp", "MIDI effect",
                       {380, 240, 220, 100}, kPurple, true, true, -1});
    devices.push_back({"out", "Audio Out", "Main + aux",
                       {720, 160, 220, 100}, kAmber, true, false, -1});
    cables.push_back({"midi", "pad"});
    cables.push_back({"pad", "out"});
  }

  // ============ mix helpers ============
  void applyMix(juce::Point<int> p, juce::Rectangle<int> f, int idx) {
    float lvl = juce::jlimit(0.0f, 1.0f, (float)(f.getBottom() - p.y) / f.getHeight());
    const int slot = idx >= 0 && idx < mixCount ? mixSlots[idx] : -1;
    if (slot >= 0)
      engine.getSlot(slot)->setFohLevel(lvl);
  }

  // ============ visual helpers ============
  void applyWidget(juce::Point<int> p, int idx) {
    auto &w = widgets[idx];
    auto r = widgetRects[idx];
    if (w.kind == Widget::Fader)
      w.value = juce::jlimit(0.0f, 1.0f, (float)(r.getBottom() - p.y) / r.getHeight());
    else if (w.kind == Widget::Knob)
      w.value = juce::jlimit(0.0f, 1.0f, startValue + (dragStart.y - p.y) / 160.0f);
    applyWidgetToPlugin(w);
    pushWidget(w);
  }
  void applyWheel(juce::Point<int> p) {
    modWheel = juce::jlimit(0.0f, 1.0f, (float)(wheelRect.getBottom() - p.y) / wheelRect.getHeight());
  }
  void applyPitch(juce::Point<int> p) {
    pitch = juce::jlimit(0.0f, 1.0f, (float)(p.x - pitchRect.getX()) / pitchRect.getWidth());
    dragPitchNow = true;
  }

  void buildDefaultWidgets() {
    widgets.clear();
    const juce::Colour lane[8] = { kAccent, kSky, kAmber, kPurple, kGreen, kOrange, kRed, kAccent };
    // 9 faders (widgets 0..8)
    for (int i = 0; i < 9; ++i) {
      Widget w;
      w.kind = Widget::Fader;
      w.id = "fader" + juce::String(i + 1);
      w.label = i < 8 ? "Part " + juce::String(i + 1) : "Master";
      w.colour = i == 8 ? kAccent : lane[i];
      w.value = 0.55f + 0.04f * (i % 8);
      w.cc = 20 + i;
      widgets.push_back(w);
    }
    // 8 knobs (widgets 9..16)
    for (int i = 0; i < 8; ++i) {
      Widget w;
      w.kind = Widget::Knob;
      w.id = "knob" + juce::String(i + 1);
      w.label = "Knob " + juce::String(i + 1);
      w.colour = lane[i];
      w.value = 0.5f;
      w.cc = 30 + i;
      widgets.push_back(w);
    }
    // 8 part buttons (widgets 17..24)
    for (int i = 0; i < 8; ++i) {
      Widget w;
      w.kind = Widget::Button;
      w.id = "part" + juce::String(i + 1);
      w.label = "Part " + juce::String(i + 1);
      w.colour = kAccent;
      w.value = (i == 0 ? 1.0f : 0.0f);
      w.toggle = true;
      w.cc = 60 + i;
      widgets.push_back(w);
    }
    // M (25..32), S (33..40)
    for (int i = 0; i < 8; ++i) {
      Widget m;
      m.kind = Widget::Button;
      m.id = "m" + juce::String(i + 1);
      m.label = "M";
      m.colour = kRed;
      m.toggle = true;
      m.cc = 40 + i;
      widgets.push_back(m);
    }
    for (int i = 0; i < 8; ++i) {
      Widget s;
      s.kind = Widget::Button;
      s.id = "s" + juce::String(i + 1);
      s.label = "S";
      s.colour = kAmber;
      s.toggle = true;
      s.cc = 50 + i;
      widgets.push_back(s);
    }
    // master stop (41)
    Widget st;
    st.kind = Widget::Button;
    st.id = "stop";
    st.label = "STOP";
    st.colour = kRed;
    widgets.push_back(st);
  }

  void showAddWidgetMenu() {
    juce::PopupMenu m;
    m.addItem(1, "Fader");
    m.addItem(2, "Knob");
    m.addItem(3, "Button");
    m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(tabs[2]),
                    [this](int r) {
                      if (r >= 1 && r <= 3) {
                        Widget w;
                        w.kind = r == 1 ? Widget::Fader : r == 2 ? Widget::Knob
                                                                 : Widget::Button;
                        w.id = "extra" + juce::String(widgets.size());
                        w.label = r == 1 ? "Fader" : r == 2 ? "Knob" : "Button";
                        w.colour = kAccent;
                        widgets.push_back(w);
                        saveRig();
                        repaint();
                      }
                    });
  }

  void showRigMenu() {
    juce::PopupMenu m;
    m.addItem(1, "New rig");
    m.addItem(2, "Save rig as... (.rig)");
    m.addItem(3, "Load rig... (.rig / .json)");
    m.addSeparator();
    m.addItem(4, "Open recent");
    m.addItem(5, "Reveal data folder");
    m.addItem(6, "Rename rig");
    m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&rigBtn),
                    [this](int r) {
                      if (r == 1) {
                        buildDefaultWidgets();
                        buildDefaultDevices();
                        loadedPluginPath.clear();
                        saveRig();
                        repaint();
                      } else if (r == 2)
                        saveRigAs();
                      else if (r == 3)
                        loadRigAs();
                      else if (r == 5)
                        rigFile().getParentDirectory().revealToUser();
                      else if (r == 6)
                        renameRig();
                    });
  }

  void renameRig() {
    auto *ed = new juce::TextEditor();
    ed->setText(rigBtn.getButtonText());
    ed->setColour(juce::TextEditor::backgroundColourId, kCard2);
    ed->setColour(juce::TextEditor::textColourId, kText);
    ed->setColour(juce::TextEditor::outlineColourId, kAccent);
    juce::CallOutBox::launchAsynchronously(std::unique_ptr<juce::Component>(ed),
                                           rigBtn.getScreenBounds(), nullptr);
  }

  void panicAll() {
    for (int i = 0; i < engine.getNumSlots(); ++i)
      if (auto *s = engine.getSlot(i)) {
        // all notes off + reset controllers via the engine's panic path
      }
    // simplest reliable: send all-notes-off on every MIDI channel
    for (int ch = 1; ch <= 16; ++ch) {
      juce::MidiMessage off(0xB0 | (ch - 1), 123, 0); // all notes off
      midiCollector.addMessageToQueue(off);
    }
    for (auto &w : widgets)
      if (w.kind == Widget::Button)
        w.value = 0.0f;
    repaint();
  }

  // ============ engine / audio / midi ============
  void audioDeviceAboutToStart(juce::AudioIODevice *device) override {
    audioDeviceName = device->getTypeName() + " · " + device->getName();
    midiCollector.reset(device->getCurrentSampleRate());
    engine.prepareToPlay(device->getCurrentBufferSizeSamples(),
                         device->getCurrentSampleRate());
  }
  void audioDeviceStopped() override {}
  void audioDeviceIOCallbackWithContext(
      const float *const *in, int numIn, float *const *out, int numOut, int n,
      const juce::AudioIODeviceCallbackContext &) override {
    incomingMidi.clear();
    midiCollector.removeNextBlockOfMessages(incomingMidi, n);
    engine.processAudio(in, numIn, out, numOut, n, incomingMidi);
  }
  void handleIncomingMidiMessage(juce::MidiInput *,
                                 const juce::MidiMessage &message) override {
    const int idx = midiLearnWidget.load();
    if (idx >= 0 && message.isController()) {
      midiLearnWidget.store(-1);
      const int cc = message.getControllerNumber();
      const int ch = message.getChannel();
      juce::MessageManager::callAsync([this, idx, cc, ch] {
        if (idx >= 0 && idx < (int)widgets.size()) {
          widgets[idx].cc = cc;
          widgets[idx].channel = ch;
          learnStatus = "CC " + juce::String(cc) + " · Ch " + juce::String(ch);
          repaint();
        }
      });
    }
    midiCollector.handleIncomingMidiMessage(nullptr, message);
  }

  void timerCallback() override {
    if (feedbackOut != nullptr)
      Fanfare::MidiFeedbackBus::getInstance().drain(
          [this](int c, int cc, int v) {
            if (feedbackOut)
              feedbackOut->sendMessageNow(
                  juce::MidiMessage::controllerEvent(c, cc, v));
          });
    // page fade + metro beat
    if (pageFade < 1.0f) {
      pageFade += 0.12f;
      if (pageFade >= 1.0f)
        pageFade = 1.0f;
      repaint();
    }
    auto &clk = engine.getClickTrack();
    if (clk.isEnabled()) {
      const auto now = juce::Time::getMillisecondCounter();
      const int period = (int)(60000.0f / juce::jmax(40.0f, clk.getBpm()));
      if ((int)(now / period) != lastBeat) {
        lastBeat = (int)(now / period);
        beatFlash = 1.0f;
        repaint();
      }
    }
    if (beatFlash > 0.0f) {
      beatFlash *= 0.86f;
      if (beatFlash < 0.02f)
        beatFlash = 0.0f;
    }
    syncClickButtons();
    // widget values follow plugin params
    bool changed = false;
    for (auto &w : widgets) {
      if (w.paramIndex < 0)
        continue;
      auto *slot = engine.getSlot(w.chainIndex);
      if (!slot)
        continue;
      auto *pl = slot->getPluginInstance(w.chainIndex);
      if (!pl)
        continue;
      auto &params = pl->getParameters();
      if (w.paramIndex < (int)params.size()) {
        const float v = params[w.paramIndex]->getValue();
        if (std::abs(v - w.value) > 0.002f) {
          w.value = v;
          changed = true;
          pushWidget(w);
        }
      }
    }
    if (changed)
      repaint();
    // audio device name + clock
    if (auto *d = deviceManager.getCurrentAudioDevice()) {
      auto nm = d->getTypeName() + " · " + d->getName();
      if (nm != audioDeviceName) {
        audioDeviceName = nm;
        repaint();
      }
    }
  }

  // ============ plugin / param / feedback ============
  void showPluginPicker(const juce::String &deviceId) {
    juce::PopupMenu m;
    m.addItem(1, "Scan VST3 folders...");
    const int n = engine.getNumAvailablePlugins();
    for (int i = 0; i < n; ++i)
      m.addItem(2 + i, engine.getAvailablePluginName(i));
    juce::PopupMenu::Options o;
    o = o.withTargetComponent(this);
    m.showMenuAsync(o, [this, deviceId](int r) {
      if (r == 1)
        engine.scanForPlugins();
      else if (r >= 2)
        loadPluginIntoDevice(deviceId, r - 2);
    });
  }

  void loadPluginIntoDevice(const juce::String &deviceId, int pluginIdx) {
    auto it = std::find_if(devices.begin(), devices.end(),
                           [&](const Device &d) { return d.id == deviceId; });
    if (it == devices.end() || pluginIdx < 0 ||
        pluginIdx >= engine.getNumAvailablePlugins())
      return;
    if (it->slot < 0) {
      bool used[24] = {};
      for (auto &d : devices)
        if (d.slot >= 0)
          used[d.slot] = true;
      for (int s = 0; s < 24; ++s)
        if (!used[s]) {
          it->slot = s;
          break;
        }
    }
    const int slotIdx = it->slot;
    detachParamListener();
    closeParamEditor();
    auto *slot = engine.getSlot(slotIdx);
    if (slot) {
      slot->setInputChannelIndex(0);
      slot->setInputStereo(true);
      slot->setFohLevel(0.8f);
      slot->setIemLevel(0.8f);
    }
    const auto name = engine.getAvailablePluginName(pluginIdx);
    engine.loadPluginIntoSlot(
        slotIdx, 0, pluginIdx,
        [this, name, pluginIdx, deviceId](bool ok, const juce::String &) {
          juce::MessageManager::callAsync([this, ok, name, pluginIdx, deviceId] {
            if (ok) {
              loadedPluginPath = engine.getAvailablePluginPath(pluginIdx);
              auto dit = std::find_if(devices.begin(), devices.end(),
                                      [&](const Device &d) {
                                        return d.id == deviceId;
                                      });
              if (dit != devices.end())
                dit->name = name;
              saveRig();
              repaint();
            }
          });
        });
  }

  void mouseDoubleClick(const juce::MouseEvent &e) override {
    if (active != 0 || settingsOpen)
      return;
    for (auto &d : devices)
      if (d.b.contains(e.getPosition())) {
        if (d.inp && d.out)
          showPluginPicker(d.id);
        return;
      }
  }

  class ParamListener : public juce::AudioProcessorListener {
  public:
    std::function<void(int)> onParam;
    void audioProcessorParameterChanged(juce::AudioProcessor *, int i, float) override {
      if (onParam)
        onParam(i);
    }
    void audioProcessorChanged(juce::AudioProcessor *,
                               const juce::AudioProcessorListener::ChangeDetails &) override {}
  };

  void detachParamListener() {
    if (listeningPlugin && paramListener)
      listeningPlugin->removeListener(paramListener.get());
    listeningPlugin = nullptr;
    paramListener.reset();
  }
  void closeParamEditor() {
    if (paramEditorWindow) {
      delete paramEditorWindow.getComponent();
      paramEditorWindow = nullptr;
    }
  }
  void openPluginEditor() {
    auto *slot = engine.getSlot(0);
    auto *pl = slot ? slot->getPluginInstance(0) : nullptr;
    if (!pl)
      return;
    if (auto *ed = pl->createEditorIfNeeded()) {
      juce::DialogWindow::LaunchOptions o;
      o.content.setNonOwned(ed);
      o.dialogTitle = pl->getName();
      o.dialogBackgroundColour = kBg;
      o.useNativeTitleBar = true;
      o.resizable = true;
      paramEditorWindow = o.launchAsync();
    }
  }
  void startParameterLearn() {
    if (selectedWidget < 0 || selectedWidget >= (int)widgets.size())
      return;
    auto *slot = engine.getSlot(0);
    auto *pl = slot ? slot->getPluginInstance(0) : nullptr;
    if (!pl) {
      learnStatus = "Load a plugin first.";
      repaint();
      return;
    }
    auto &w = widgets[selectedWidget];
    if (w.cc < 0) {
      w.cc = 80 + selectedWidget;
      w.channel = 1;
    }
    detachParamListener();
    listeningPlugin = pl;
    const int idx = selectedWidget;
    paramListener = std::make_unique<ParamListener>();
    paramListener->onParam = [this, idx](int pi) {
      juce::MessageManager::callAsync([this, idx, pi] {
        if (idx < 0 || idx >= (int)widgets.size())
          return;
        auto *slot = engine.getSlot(0);
        auto *pl = slot ? slot->getPluginInstance(0) : nullptr;
        if (!pl)
          return;
        auto &params = pl->getParameters();
        if (pi < 0 || pi >= (int)params.size())
          return;
        juce::String pid;
        if (auto *wid = dynamic_cast<juce::AudioProcessorParameterWithID *>(params[pi]))
          pid = wid->paramID;
        auto &w = widgets[idx];
        w.paramIndex = pi;
        w.paramId = pid;
        w.chainIndex = 0;
        slot->mapCCToParameter(w.cc, 0, pid, pi);
        learnStatus = "Bound to " + params[pi]->getName(40);
        detachParamListener();
        saveRig();
        repaint();
      });
    };
    pl->addListener(paramListener.get());
    learnStatus = "Move a control in the plugin window.";
    openPluginEditor();
    repaint();
  }
  void applyWidgetToPlugin(const Widget &w) {
    if (w.paramIndex < 0)
      return;
    auto *slot = engine.getSlot(w.chainIndex);
    auto *pl = slot ? slot->getPluginInstance(w.chainIndex) : nullptr;
    if (!pl)
      return;
    auto &params = pl->getParameters();
    if (w.paramIndex < (int)params.size())
      params[w.paramIndex]->setValueNotifyingHost(juce::jlimit(0.0f, 1.0f, w.value));
  }
  void pushWidget(const Widget &w) {
    if (w.cc < 0)
      return;
    Fanfare::MidiFeedbackBus::getInstance().push(
        w.channel, w.cc, juce::jlimit(0, 127, juce::roundToInt(w.value * 127.0f)));
  }
  void openFeedback() {
    feedbackOut.reset();
    if (!feedbackEnabled || feedbackDeviceId.isEmpty())
      return;
    feedbackOut = juce::MidiOutput::openDevice(feedbackDeviceId);
  }

  void updateClickButtons() {
    auto &clk = engine.getClickTrack();
    playBtn.setButtonText(clk.isEnabled() ? "\xe2\x96\xa0" : "\xe2\x96\xb6");
    playBtn.setColour(juce::TextButton::textColourOffId, clk.isEnabled() ? kAccent : kText);
    tempoBtn.setButtonText(juce::String(juce::roundToInt(clk.getBpm())));
    sigBtn.setButtonText(clickSig);
  }
  void syncClickButtons() {
    auto &clk = engine.getClickTrack();
    const auto bpm = juce::String(juce::roundToInt(clk.getBpm()));
    if (tempoBtn.getButtonText() != bpm || sigBtn.getButtonText() != clickSig)
      updateClickButtons();
  }
  void showClickPopover() {
    auto &clk = engine.getClickTrack();
    struct Pop : public juce::Component {
      Fanfare::IemClickTrack &clk;
      int &beats;
      juce::String &sigText;
      int &mode;
      juce::Slider bpm, level;
      juce::ComboBox sig, modeB;
      juce::ToggleButton on{"Click enabled"};
      Pop(Fanfare::IemClickTrack &c, int &b, juce::String &s, int &m)
          : clk(c), beats(b), sigText(s), mode(m) {
        setSize(300, 320);
        addAndMakeVisible(on);
        on.setToggleState(clk.isEnabled(), juce::dontSendNotification);
        on.onClick = [this] { clk.setEnabled(on.getToggleState()); };
        addAndMakeVisible(bpm);
        bpm.setRange(40, 240, 1);
        bpm.setValue(clk.getBpm(), juce::dontSendNotification);
        bpm.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 24);
        bpm.onValueChange = [this] { clk.setBpm((float)bpm.getValue()); };
        addAndMakeVisible(sig);
        sig.addItemList({"2/4", "3/4", "4/4", "6/8"}, 1);
        sig.setSelectedId(beats == 2 ? 1 : beats == 3 ? 2 : beats == 6 ? 4 : 3,
                          juce::dontSendNotification);
        sig.onChange = [this] {
          const int id = sig.getSelectedId();
          beats = id == 1 ? 2 : id == 2 ? 3 : id == 3 ? 4 : 6;
          sigText = sig.getText();
          clk.setBeatsPerBar(beats);
        };
        addAndMakeVisible(modeB);
        modeB.addItemList({"Continuous", "1-bar count-in", "2-bar count-in"}, 1);
        modeB.setSelectedId(juce::jlimit(1, 3, mode), juce::dontSendNotification);
        modeB.onChange = [this] { mode = modeB.getSelectedId(); clk.setMode(mode); };
        addAndMakeVisible(level);
        level.setRange(0, 1, 0.01);
        level.setValue(clk.getLevel(), juce::dontSendNotification);
        level.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 24);
        level.onValueChange = [this] { clk.setLevel((float)level.getValue()); };
      }
      void resized() override {
        auto r = getLocalBounds().reduced(16, 14);
        on.setBounds(r.removeFromTop(28));
        r.removeFromTop(8);
        bpm.setBounds(r.removeFromTop(34));
        r.removeFromTop(8);
        sig.setBounds(r.removeFromTop(34));
        r.removeFromTop(8);
        modeB.setBounds(r.removeFromTop(34));
        r.removeFromTop(8);
        level.setBounds(r.removeFromTop(34));
      }
    };
    auto *c = new Pop(clk, clickBeats, clickSig, clickMode);
    juce::CallOutBox::launchAsynchronously(std::unique_ptr<juce::Component>(c),
                                           tempoBtn.getScreenBounds(), nullptr);
    updateClickButtons();
  }

  // ============ rig save/load ============
  juce::File rigFile() const {
    return FanfareConstants::getAppDirectory().getChildFile("Surface.rig");
  }
  void saveRigTo(const juce::File &f) {
    juce::DynamicObject::Ptr root = new juce::DynamicObject();
    root->setProperty("version", 2);
    root->setProperty("theme", themeIndex);
    root->setProperty("mode", themeMode);
    root->setProperty("accent", accentIndex);
    root->setProperty("plainFaders", plainFaders);
    root->setProperty("reduceMotion", reduceMotion);
    root->setProperty("showHints", showHints);
    root->setProperty("feedbackDevice", feedbackDeviceId);
    root->setProperty("feedbackEnabled", feedbackEnabled);
    root->setProperty("pluginPath", loadedPluginPath);
    root->setProperty("rigName", rigBtn.getButtonText());
    auto &clk = engine.getClickTrack();
    root->setProperty("clickEnabled", clk.isEnabled());
    root->setProperty("clickBpm", clk.getBpm());
    root->setProperty("clickBeats", clickBeats);
    root->setProperty("clickSig", clickSig);
    root->setProperty("clickMode", clickMode);
    juce::Array<juce::var> arr;
    for (auto &w : widgets) {
      juce::DynamicObject::Ptr o = new juce::DynamicObject();
      o->setProperty("kind", (int)w.kind);
      o->setProperty("id", w.id);
      o->setProperty("label", w.label);
      o->setProperty("colour", (int)w.colour.getARGB());
      o->setProperty("value", w.value);
      o->setProperty("toggle", w.toggle);
      o->setProperty("cc", w.cc);
      o->setProperty("ch", w.channel);
      o->setProperty("phone", w.showOnPhone);
      o->setProperty("paramIndex", w.paramIndex);
      o->setProperty("paramId", w.paramId);
      o->setProperty("chain", w.chainIndex);
      arr.add(juce::var(o.get()));
    }
    root->setProperty("widgets", juce::var(arr));
    auto out = f;
    out.getParentDirectory().createDirectory();
    out.replaceWithText(juce::JSON::toString(juce::var(root.get()), false));
  }
  void saveRig() { saveRigTo(rigFile()); }
  void loadRigFrom(const juce::File &f) {
    if (!f.existsAsFile())
      return;
    auto parsed = juce::JSON::parse(f.loadFileAsString());
    auto *root = parsed.getDynamicObject();
    if (!root)
      return;
    themeIndex = (int)root->getProperty("theme");
    themeMode = (int)root->getProperty("mode");
    accentIndex = (int)root->getProperty("accent");
    plainFaders = (bool)root->getProperty("plainFaders");
    reduceMotion = (bool)root->getProperty("reduceMotion");
    showHints = (bool)root->getProperty("showHints");
    feedbackDeviceId = root->getProperty("feedbackDevice").toString();
    feedbackEnabled = (bool)root->getProperty("feedbackEnabled");
    loadedPluginPath = root->getProperty("pluginPath").toString();
    rigBtn.setButtonText(root->getProperty("rigName").toString().isEmpty()
                             ? "default"
                             : root->getProperty("rigName").toString());
    auto &clk = engine.getClickTrack();
    if (root->hasProperty("clickEnabled"))
      clk.setEnabled((bool)root->getProperty("clickEnabled"));
    if (root->hasProperty("clickBpm"))
      clk.setBpm((float)(double)root->getProperty("clickBpm"));
    if (root->hasProperty("clickBeats"))
      clickBeats = (int)root->getProperty("clickBeats");
    if (root->hasProperty("clickSig"))
      clickSig = root->getProperty("clickSig").toString();
    if (root->hasProperty("clickMode"))
      clickMode = (int)root->getProperty("clickMode");
    clk.setBeatsPerBar(clickBeats);
    clk.setMode(clickMode);
    if (auto *a = root->getProperty("widgets").getArray()) {
      widgets.clear();
      for (auto &v : *a) {
        auto *o = v.getDynamicObject();
        if (!o)
          continue;
        Widget w;
        w.kind = (Widget::Kind)juce::jlimit(0, 4, (int)o->getProperty("kind"));
        w.id = o->getProperty("id").toString();
        w.label = o->getProperty("label").toString();
        w.colour = juce::Colour((juce::uint32)(int)o->getProperty("colour"));
        w.value = (float)(double)o->getProperty("value");
        w.toggle = (bool)o->getProperty("toggle");
        w.cc = (int)o->getProperty("cc");
        w.channel = (int)o->getProperty("ch");
        w.showOnPhone = (bool)o->getProperty("phone");
        w.paramIndex = (int)o->getProperty("paramIndex");
        w.paramId = o->getProperty("paramId").toString();
        w.chainIndex = (int)o->getProperty("chain");
        widgets.push_back(w);
      }
    }
    applySurfaceTheme(themeIndex, themeMode, accentIndex);
    openFeedback();
    updateClickButtons();
  }
  void loadRig() {
    auto f = rigFile();
    if (!f.existsAsFile()) {
      auto legacy = FanfareConstants::getAppDirectory().getChildFile("next-rig.json");
      if (legacy.existsAsFile()) {
        loadRigFrom(legacy);
        saveRig();
        return;
      }
    }
    loadRigFrom(f);
  }
  void saveRigAs() {
    auto chooser = std::make_shared<juce::FileChooser>(
        "Save rig as...", FanfareConstants::getAppDirectory().getChildFile("SurfaceRig.rig"),
        "*.rig");
    juce::Component::SafePointer<SurfaceComponent> safe(this);
    chooser->launchAsync(
        juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles |
            juce::FileBrowserComponent::warnAboutOverwriting,
        [safe, chooser](const juce::FileChooser &fc) {
          if (!safe)
            return;
          auto f = fc.getResult();
          if (f == juce::File{})
            return;
          if (f.getFileExtension().isEmpty())
            f = f.withFileExtension(".rig");
          safe->saveRigTo(f);
        });
  }
  void loadRigAs() {
    auto chooser = std::make_shared<juce::FileChooser>(
        "Load rig...", FanfareConstants::getAppDirectory(), "*.rig;*.json");
    juce::Component::SafePointer<SurfaceComponent> safe(this);
    chooser->launchAsync(
        juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [safe, chooser](const juce::FileChooser &fc) {
          if (!safe)
            return;
          auto f = fc.getResult();
          if (f == juce::File{})
            return;
          safe->loadRigFrom(f);
          safe->repaint();
        });
  }

private:
  static constexpr const char *kTabs[4] = {"Wiring", "Mix", "Visual", "Settings"};

  juce::AudioDeviceManager deviceManager;
  FanfareEngine engine;
  juce::MidiMessageCollector midiCollector;
  juce::MidiBuffer incomingMidi;
  juce::OwnedArray<juce::TextButton> tabs;
  juce::TextButton rigBtn{"default"}, playBtn{"\xe2\x96\xb6"}, tempoBtn{"96"},
      sigBtn{"4/4"}, panic{"PANIC"};
  juce::String audioDeviceName = "no device";

  std::vector<Widget> widgets;
  std::vector<Device> devices;
  std::vector<Cable> cables;
  juce::Rectangle<int> widgetRects[64];
  int deviceCounter = 1;

  int active = 0;
  bool settingsOpen = false;
  int settingsTab = 0;
  juce::Rectangle<int> settingsRect, settingsTabRects[4], themeRects[10], accentRects[8];
  float pageFade = 1.0f;

  juce::String selectedDevice, dragDevice, dragFrom;
  bool draggingCable = false;
  juce::Point<float> dragPos;
  juce::Rectangle<int> addBtnRect;
  juce::Point<int> dragStart;
  float startValue = 0.5f;

  int mixCount = 0, mixTop = 0, mixHeight = 0;
  int mixX[8], mixW[8], mixSlots[8];
  int dragMix = -1;

  int selectedWidget = -1, dragWidget = -1, editTab = 1;
  bool editMode = false, dragWheel = false, dragPitch = false, dragPitchNow = false;
  float modWheel = 0.5f, pitch = 0.5f;
  juce::Rectangle<int> editBtnRect, editTabRects[4], editDoneRect, learnBtnRect,
      midiLearnBtnRect, addWBtnRect, swatchRects[7], wheelRect, pitchRect;

  std::unique_ptr<ParamListener> paramListener;
  juce::AudioProcessor *listeningPlugin = nullptr;
  juce::Component::SafePointer<juce::DialogWindow> paramEditorWindow;
  std::unique_ptr<juce::MidiOutput> feedbackOut;
  juce::String feedbackDeviceId, loadedPluginPath;
  bool feedbackEnabled = true;
  std::atomic<int> midiLearnWidget { -1 };
  juce::String learnStatus;

  int themeIndex = 0, themeMode = 0, accentIndex = -1;
  bool reduceMotion = false, showHints = true, plainFaders = false;
  int clickBeats = 4, clickMode = 1;
  juce::String clickSig = "4/4";
  int lastBeat = 0;
  float beatFlash = 0.0f;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SurfaceComponent)
};

// ================= window =================
class MainWindow : public juce::DocumentWindow {
public:
  explicit MainWindow(const juce::String &name)
      : DocumentWindow(name, kBg, DocumentWindow::allButtons) {
    setUsingNativeTitleBar(true);
    setContentOwned(new SurfaceComponent(), true);
    setResizable(true, true);
    auto area = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea;
    const int w = juce::roundToInt(area.getWidth() * 0.9f);
    const int h = juce::roundToInt(area.getHeight() * 0.9f);
    setResizeLimits(960, 620, area.getWidth(), area.getHeight());
    centreWithSize(juce::jmin(w, area.getWidth()), juce::jmin(h, area.getHeight()));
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
    mainWindow = std::make_unique<MainWindow>("Surface");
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
