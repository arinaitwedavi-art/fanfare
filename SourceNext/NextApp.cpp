/*
  Surface Next — milestone 1 shell.
  A new UI on the Fanfare engine. This first commit is the window, the 96 px
  header, the centered pill tabs and the page frame. The engine/audio/plugin
  path is added in the next commit.
*/
#include <JuceHeader.h>
#include "Version.h"
#include "FanfareEngine.h"
#include "AppSettings.h"
#include "MidiFeedbackBus.h"
#include "FanfareConstants.h"

namespace surface {

static juce::Colour kBg       { 0xff0b0b0d };
static juce::Colour kPanel    { 0xff151518 };
static juce::Colour kPanel2   { 0xff1d1d22 };
static juce::Colour kPanel3   { 0xff26262d };
static juce::Colour kPanel4   { 0xff303039 };
static juce::Colour kLine     { 0x12ffffff };
static juce::Colour kLine2    { 0x22ffffff };
static juce::Colour kText     { 0xfff4f4f6 };
static juce::Colour kDim      { 0xffa6a6ae };
static juce::Colour kFaint    { 0xff72727c };
static juce::Colour kAccent   { 0xff5aa9ff };
static juce::Colour kAccentInk{ 0xff06101e };
static juce::Colour kDanger   { 0xffc94a44 };

struct ThemeDef {
  const char *name;
  juce::uint32 bg;
  juce::uint32 accent;
};

static const ThemeDef kThemeDefs[10] = {
  {"opencode",    0xff0b0b0d, 0xff5aa9ff},
  {"tokyonight",  0xff1a1b26, 0xff7aa2f7},
  {"catppuccin",  0xff1e1e2e, 0xffcba6f7},
  {"gruvbox",     0xff1d2021, 0xffd79921},
  {"nord",        0xff2e3440, 0xff88c0d0},
  {"kanagawa",    0xff1f1f28, 0xff7e9cd8},
  {"rose pine",   0xff191724, 0xffebbcba},
  {"solarized",   0xff002b36, 0xff268bd2},
  {"one dark",    0xff282c34, 0xff61afef},
  {"github",      0xff0d1117, 0xff58a6ff},
};

static void applySurfaceTheme(int themeIndex, int themeMode) {
  themeIndex = juce::jlimit(0, 9, themeIndex);
  const bool light = (themeMode == 1);
  const auto def = kThemeDefs[themeIndex];

  if (light) {
    kBg = juce::Colour(0xffe7e3da);
    kPanel = juce::Colour(0xfff1efe9);
    kPanel2 = juce::Colour(0xfff8f6f1);
    kPanel3 = juce::Colour(0xffffffff);
    kPanel4 = juce::Colour(0xffe9e6df);
    kLine = juce::Colour(0x14000000);
    kLine2 = juce::Colour(0x24000000);
    kText = juce::Colour(0xff191a1c);
    kDim = juce::Colour(0xff5e5b54);
    kFaint = juce::Colour(0xff928d81);
    kAccent = juce::Colour(def.accent).darker(0.30f);
    kAccentInk = juce::Colours::white;
    kDanger = juce::Colour(0xffa3342f);
  } else {
    kBg = juce::Colour(def.bg);
    kPanel = kBg.interpolatedWith(juce::Colours::white, 0.05f);
    kPanel2 = kBg.interpolatedWith(juce::Colours::white, 0.08f);
    kPanel3 = kBg.interpolatedWith(juce::Colours::white, 0.12f);
    kPanel4 = kBg.interpolatedWith(juce::Colours::white, 0.16f);
    kLine = juce::Colour(0x12ffffff);
    kLine2 = juce::Colour(0x22ffffff);
    kText = juce::Colour(0xfff4f4f6);
    kDim = juce::Colour(0xffa6a6ae);
    kFaint = juce::Colour(0xff72727c);
    kAccent = juce::Colour(def.accent);
    kAccentInk = juce::Colour(0xff06101e);
    kDanger = juce::Colour(0xffc94a44);
  }

  auto &laf = juce::LookAndFeel::getDefaultLookAndFeel();
  laf.setColour(juce::ResizableWindow::backgroundColourId, kBg);
  laf.setColour(juce::TextButton::buttonColourId, kPanel2);
  laf.setColour(juce::TextButton::buttonOnColourId, kAccent);
  laf.setColour(juce::TextButton::textColourOffId, kText);
  laf.setColour(juce::TextButton::textColourOnId, kAccentInk);
  laf.setColour(juce::Label::textColourId, kText);
  laf.setColour(juce::ComboBox::backgroundColourId, kPanel2);
  laf.setColour(juce::ComboBox::textColourId, kText);
  laf.setColour(juce::ComboBox::outlineColourId, kLine2);
  laf.setColour(juce::ComboBox::arrowColourId, kDim);
  laf.setColour(juce::ToggleButton::textColourId, kText);
  laf.setColour(juce::ToggleButton::tickColourId, kAccent);
  laf.setColour(juce::TabbedComponent::backgroundColourId, kBg);
  laf.setColour(juce::TabbedComponent::outlineColourId, kLine);
  laf.setColour(juce::TabbedButtonBar::tabTextColourId, kDim);
  laf.setColour(juce::TabbedButtonBar::frontTextColourId, kText);
}

class SurfaceLookAndFeel : public juce::LookAndFeel_V4 {
public:
  SurfaceLookAndFeel() {
    setColour(juce::ResizableWindow::backgroundColourId, kBg);
    setColour(juce::TextButton::buttonColourId, kPanel2);
    setColour(juce::TextButton::buttonOnColourId, kAccent);
    setColour(juce::TextButton::textColourOffId, kText);
    setColour(juce::TextButton::textColourOnId, kAccentInk);
    setColour(juce::Label::textColourId, kText);
    setColour(juce::ComboBox::backgroundColourId, kPanel2);
    setColour(juce::ComboBox::textColourId, kText);
    setColour(juce::ComboBox::outlineColourId, kLine2);
    setColour(juce::ComboBox::arrowColourId, kDim);
    setColour(juce::ToggleButton::textColourId, kText);
    setColour(juce::ToggleButton::tickColourId, kAccent);
    setColour(juce::TabbedComponent::backgroundColourId, kBg);
    setColour(juce::TabbedComponent::outlineColourId, kLine);
    setColour(juce::TabbedButtonBar::tabTextColourId, kDim);
    setColour(juce::TabbedButtonBar::frontTextColourId, kText);
  }
  juce::Font getTextButtonFont(juce::TextButton &, int height) override {
    return juce::Font(juce::FontOptions("Segoe UI", juce::jmin(15.0f, height * 0.45f),
                                        juce::Font::plain));
  }
};

static void settingsLabel(juce::Label &l, const juce::String &text) {
  l.setText(text, juce::dontSendNotification);
  l.setColour(juce::Label::textColourId, kFaint);
  l.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::plain)));
  l.setJustificationType(juce::Justification::centredLeft);
}

static void settingsCombo(juce::ComboBox &c) {
  c.setColour(juce::ComboBox::backgroundColourId, kPanel2);
  c.setColour(juce::ComboBox::textColourId, kText);
  c.setColour(juce::ComboBox::outlineColourId, kLine2);
  c.setColour(juce::ComboBox::arrowColourId, kDim);
}

class SettingsAudioPanel : public juce::Component {
public:
  explicit SettingsAudioPanel(juce::AudioDeviceManager &m) : dm(m) {
    for (auto *l : {&typeL, &deviceL, &rateL, &bufferL})
      addAndMakeVisible(*l);
    settingsLabel(typeL, "DRIVER"); settingsLabel(deviceL, "DEVICE");
    settingsLabel(rateL, "SAMPLE RATE"); settingsLabel(bufferL, "BUFFER");
    for (auto *c : {&typeB, &deviceB, &rateB, &bufferB}) {
      addAndMakeVisible(*c); settingsCombo(*c);
    }
    addAndMakeVisible(applyB);
    applyB.setColour(juce::TextButton::buttonColourId, kAccent);
    applyB.setColour(juce::TextButton::textColourOffId, kAccentInk);
    applyB.onClick = [this] { apply(); };
    addAndMakeVisible(statusL);
    settingsLabel(statusL, "");
    typeB.onChange = [this] {
      dm.setCurrentAudioDeviceType(typeB.getText(), true);
      refreshDevices();
    };
    deviceB.onChange = [this] { refreshFormats(); };
    refreshTypes();
  }
  void resized() override {
    auto r = getLocalBounds().reduced(26, 22);
    auto row = [&](juce::Label &l, juce::ComboBox &c) {
      auto line = r.removeFromTop(46);
      l.setBounds(line.removeFromLeft(160));
      c.setBounds(line.removeFromRight(420));
      r.removeFromTop(6);
    };
    row(typeL, typeB); row(deviceL, deviceB); row(rateL, rateB);
    row(bufferL, bufferB);
    r.removeFromTop(10);
    applyB.setBounds(r.removeFromTop(42).removeFromLeft(160));
    r.removeFromTop(18);
    statusL.setBounds(r.removeFromTop(30));
  }
private:
  void refreshTypes() {
    typeB.clear(juce::dontSendNotification);
    auto &types = dm.getAvailableDeviceTypes();
    for (int i = 0; i < types.size(); ++i)
      typeB.addItem(types[i]->getTypeName(), i + 1);
    if (auto *cur = dm.getCurrentDeviceTypeObject())
      typeB.setText(cur->getTypeName(), juce::dontSendNotification);
    refreshDevices();
  }
  void refreshDevices() {
    deviceB.clear(juce::dontSendNotification);
    if (auto *t = dm.getCurrentDeviceTypeObject()) {
      t->scanForDevices();
      const auto names = t->getDeviceNames();
      for (int i = 0; i < names.size(); ++i)
        deviceB.addItem(names[i], i + 1);
      const auto setup = dm.getAudioDeviceSetup();
      if (setup.outputDeviceName.isNotEmpty())
        deviceB.setText(setup.outputDeviceName, juce::dontSendNotification);
      else if (!names.isEmpty())
        deviceB.setSelectedId(1, juce::dontSendNotification);
    }
    refreshFormats();
  }
  void refreshFormats() {
    rateB.clear(juce::dontSendNotification);
    bufferB.clear(juce::dontSendNotification);
    rates.clear(); buffers.clear();
    if (auto *dev = dm.getCurrentAudioDevice()) {
      for (double r : dev->getAvailableSampleRates()) {
        rates.push_back(r);
        rateB.addItem(juce::String(r, 0), (int)rates.size());
      }
      for (int b : dev->getAvailableBufferSizes()) {
        buffers.push_back(b);
        bufferB.addItem(juce::String(b), (int)buffers.size());
      }
      rateB.setText(juce::String(dev->getCurrentSampleRate(), 0),
                    juce::dontSendNotification);
      bufferB.setText(juce::String(dev->getCurrentBufferSizeSamples()),
                      juce::dontSendNotification);
    }
  }
  void apply() {
    auto setup = dm.getAudioDeviceSetup();
    setup.outputDeviceName = deviceB.getText();
    setup.inputDeviceName = deviceB.getText();
    const int ri = rateB.getSelectedId() - 1;
    if (ri >= 0 && ri < (int)rates.size())
      setup.sampleRate = rates[ri];
    const int bi = bufferB.getSelectedId() - 1;
    if (bi >= 0 && bi < (int)buffers.size())
      setup.bufferSize = buffers[bi];
    setup.useDefaultInputChannels = true;
    setup.useDefaultOutputChannels = true;
    const auto err = dm.setAudioDeviceSetup(setup, true);
    statusL.setText(err.isEmpty() ? "Applied." : err, juce::dontSendNotification);
  }

  juce::AudioDeviceManager &dm;
  juce::Label typeL, deviceL, rateL, bufferL, statusL;
  juce::ComboBox typeB, deviceB, rateB, bufferB;
  juce::TextButton applyB{"Apply"};
  std::vector<double> rates;
  std::vector<int> buffers;
};

class SettingsMidiPanel : public juce::Component {
public:
  explicit SettingsMidiPanel(juce::AudioDeviceManager &m) : dm(m) {
    addAndMakeVisible(titleL);
    settingsLabel(titleL, "MIDI INPUTS (enable the devices Surface should listen to)");
    addAndMakeVisible(outL);
    settingsLabel(outL, "FEEDBACK OUTPUT (values back to the phone / hardware)");
    addAndMakeVisible(outB);
    settingsCombo(outB);
    refreshInputs();
    const auto outs = juce::MidiOutput::getAvailableDevices();
    for (int i = 0; i < outs.size(); ++i)
      outB.addItem(outs[i].name, i + 1);
    if (!outs.isEmpty())
      outB.setSelectedId(1, juce::dontSendNotification);
  }
  void resized() override {
    auto r = getLocalBounds().reduced(26, 22);
    titleL.setBounds(r.removeFromTop(24));
    r.removeFromTop(8);
    for (auto *t : inputs)
      t->setBounds(r.removeFromTop(32));
    r.removeFromTop(18);
    outL.setBounds(r.removeFromTop(24));
    r.removeFromTop(6);
    outB.setBounds(r.removeFromTop(40).removeFromRight(420));
  }
private:
  void refreshInputs() {
    inputs.clear();
    const auto devs = juce::MidiInput::getAvailableDevices();
    for (const auto &d : devs) {
      auto *t = new juce::ToggleButton(d.name);
      t->setToggleState(dm.isMidiInputDeviceEnabled(d.identifier),
                        juce::dontSendNotification);
      t->onClick = [this, id = d.identifier, t] {
        dm.setMidiInputDeviceEnabled(id, t->getToggleState());
      };
      addAndMakeVisible(t);
      inputs.add(t);
    }
  }
  juce::AudioDeviceManager &dm;
  juce::Label titleL, outL;
  juce::ComboBox outB;
  juce::OwnedArray<juce::ToggleButton> inputs;
};

class SettingsAppearancePanel : public juce::Component {
public:
  SettingsAppearancePanel(std::function<void(bool)> faderCb,
                          std::function<void(int, int)> themeCb,
                          int themeIndex, int modeIndex)
      : onFader(std::move(faderCb)), onTheme(std::move(themeCb)) {
    addAndMakeVisible(themeL); settingsLabel(themeL, "THEME");
    addAndMakeVisible(themeB); settingsCombo(themeB);
    themeB.addItemList({"opencode","tokyonight","catppuccin","gruvbox","nord",
                        "kanagawa","rose pine","solarized","one dark","github"}, 1);
    themeB.setSelectedId(juce::jlimit(1, 10, themeIndex + 1),
                         juce::dontSendNotification);
    addAndMakeVisible(modeL); settingsLabel(modeL, "MODE");
    addAndMakeVisible(modeB); settingsCombo(modeB);
    modeB.addItemList({"Dark","Light","Follow system"}, 1);
    modeB.setSelectedId(juce::jlimit(1, 3, modeIndex + 1),
                        juce::dontSendNotification);
    addAndMakeVisible(faderL); settingsLabel(faderL, "FADER STYLE");
    addAndMakeVisible(faderB); settingsCombo(faderB);
    faderB.addItem("Liquid tank", 1);
    faderB.addItem("Plain colour", 2);
    faderB.setSelectedId(1, juce::dontSendNotification);
    faderB.onChange = [this] {
      if (onFader)
        onFader(faderB.getSelectedId() == 2);
    };
    addAndMakeVisible(scaleL); settingsLabel(scaleL, "UI SCALE");
    addAndMakeVisible(scaleB); settingsCombo(scaleB);
    scaleB.addItemList({"100%","110%","115%","125%","150%","175%"}, 1);
    scaleB.setSelectedId(1, juce::dontSendNotification);
    addAndMakeVisible(fontL); settingsLabel(fontL, "FONT");
    addAndMakeVisible(fontB); settingsCombo(fontB);
    fontB.addItemList({"Source Sans","Segoe UI","Bahnschrift","Trebuchet MS",
                       "Georgia","Consolas"}, 1);
    fontB.setSelectedId(1, juce::dontSendNotification);
    addAndMakeVisible(noteL);
    settingsLabel(noteL, "Theme and mode apply live. Scale and font land next.");
    auto pushTheme = [this] {
      if (onTheme)
        onTheme(themeB.getSelectedId() - 1, modeB.getSelectedId() - 1);
    };
    themeB.onChange = pushTheme;
    modeB.onChange = pushTheme;
  }
  void resized() override {
    auto r = getLocalBounds().reduced(26, 22);
    auto row = [&](juce::Label &l, juce::ComboBox &c) {
      auto line = r.removeFromTop(46);
      l.setBounds(line.removeFromLeft(160));
      c.setBounds(line.removeFromRight(420));
      r.removeFromTop(6);
    };
    row(themeL, themeB); row(modeL, modeB); row(faderL, faderB);
    row(scaleL, scaleB); row(fontL, fontB);
    r.removeFromTop(16);
    noteL.setBounds(r.removeFromTop(44));
  }
private:
  std::function<void(bool)> onFader;
  std::function<void(int, int)> onTheme;
  juce::Label themeL, modeL, faderL, scaleL, fontL, noteL;
  juce::ComboBox themeB, modeB, faderB, scaleB, fontB;
};

class SettingsFeedbackPanel : public juce::Component {
public:
  SettingsFeedbackPanel(std::function<void(const juce::String &)> outCb,
                        std::function<void(bool)> enCb, bool enabled,
                        const juce::String &currentId)
      : onOutput(std::move(outCb)), onEnable(std::move(enCb)) {
    addAndMakeVisible(enable);
    enable.setButtonText("Enable MIDI feedback to the phone");
    enable.setToggleState(enabled, juce::dontSendNotification);
    enable.onClick = [this] {
      if (onEnable)
        onEnable(enable.getToggleState());
    };
    addAndMakeVisible(outL); settingsLabel(outL, "OUTPUT");
    addAndMakeVisible(outB); settingsCombo(outB);
    const auto outs = juce::MidiOutput::getAvailableDevices();
    for (int i = 0; i < outs.size(); ++i) {
      ids.push_back(outs[i].identifier);
      outB.addItem(outs[i].name, i + 1);
      if (outs[i].identifier == currentId)
        outB.setSelectedId(i + 1, juce::dontSendNotification);
    }
    if (outB.getSelectedId() == 0 && !ids.empty())
      outB.setSelectedId(1, juce::dontSendNotification);
    outB.onChange = [this] {
      const int i = outB.getSelectedId() - 1;
      if (i >= 0 && i < (int)ids.size() && onOutput)
        onOutput(ids[i]);
    };
    addAndMakeVisible(echoL); settingsLabel(echoL, "ECHO SUPPRESSION");
    addAndMakeVisible(echoB); settingsCombo(echoB);
    echoB.addItemList({"400 ms","700 ms","1000 ms"}, 1);
    echoB.setSelectedId(2, juce::dontSendNotification);
    addAndMakeVisible(noteL);
    settingsLabel(noteL, "Feedback is sent as CC on the selected output.");
  }
  void resized() override {
    auto r = getLocalBounds().reduced(26, 22);
    enable.setBounds(r.removeFromTop(34));
    r.removeFromTop(18);
    outL.setBounds(r.removeFromTop(24));
    outB.setBounds(r.removeFromTop(40).removeFromRight(420));
    r.removeFromTop(18);
    echoL.setBounds(r.removeFromTop(24));
    echoB.setBounds(r.removeFromTop(40).removeFromRight(420));
    r.removeFromTop(18);
    noteL.setBounds(r.removeFromTop(30));
  }
private:
  std::function<void(const juce::String &)> onOutput;
  std::function<void(bool)> onEnable;
  std::vector<juce::String> ids;
  juce::ToggleButton enable;
  juce::Label outL, echoL, noteL;
  juce::ComboBox outB, echoB;
};

class SettingsAboutPanel : public juce::Component {
public:
  SettingsAboutPanel() {
    addAndMakeVisible(nameL);
    nameL.setText("Surface", juce::dontSendNotification);
    nameL.setColour(juce::Label::textColourId, kText);
    nameL.setFont(juce::Font(juce::FontOptions("Segoe UI", 24.0f, juce::Font::bold)));
    addAndMakeVisible(verL);
    settingsLabel(verL, "Version " OPENRIG_VERSION_STRING " · Windows x64");
    addAndMakeVisible(protoL);
    settingsLabel(protoL, "Phone link protocol 1 · TCP 47832 · USB MIDI values");
    addAndMakeVisible(srcL);
    settingsLabel(srcL, "Source: https://github.com/arinaitwedavi-art/fanfare (branch next)");
    addAndMakeVisible(licL);
    settingsLabel(licL, "GPL-3.0 / AGPL-3.0 · built on JUCE and the Fanfare engine");
  }
  void resized() override {
    auto r = getLocalBounds().reduced(30, 26);
    nameL.setBounds(r.removeFromTop(40));
    r.removeFromTop(8);
    verL.setBounds(r.removeFromTop(24));
    r.removeFromTop(8);
    protoL.setBounds(r.removeFromTop(24));
    r.removeFromTop(8);
    srcL.setBounds(r.removeFromTop(24));
    r.removeFromTop(8);
    licL.setBounds(r.removeFromTop(24));
  }
private:
  juce::Label nameL, verL, protoL, srcL, licL;
};

class SettingsComponent : public juce::Component {
public:
  SettingsComponent(juce::AudioDeviceManager &dm, std::function<void(bool)> fader,
                    std::function<void(int, int)> theme, int themeIndex,
                    int modeIndex,
                    std::function<void(const juce::String &)> fbOut,
                    std::function<void(bool)> fbEnable, bool fbEnabled,
                    const juce::String &fbId)
      : tabs(juce::TabbedButtonBar::TabsAtTop) {
    addAndMakeVisible(tabs);
    tabs.setTabBarDepth(46);
    tabs.addTab("MIDI", kPanel2, new SettingsMidiPanel(dm), true);
    tabs.addTab("Audio", kPanel2, new SettingsAudioPanel(dm), true);
    tabs.addTab("Appearance", kPanel2,
                new SettingsAppearancePanel(std::move(fader), std::move(theme),
                                            themeIndex, modeIndex),
                true);
    tabs.addTab("Feedback", kPanel2,
                new SettingsFeedbackPanel(std::move(fbOut), std::move(fbEnable),
                                          fbEnabled, fbId),
                true);
    tabs.addTab("About", kPanel2, new SettingsAboutPanel(), true);
    tabs.setCurrentTabIndex(1);
  }
  void resized() override { tabs.setBounds(getLocalBounds().reduced(14)); }
  void paint(juce::Graphics &g) override { g.fillAll(kBg); }
private:
  juce::TabbedComponent tabs;
};

class SettingsWindow : public juce::DocumentWindow {
public:
  SettingsWindow(juce::AudioDeviceManager &dm, std::function<void(bool)> fader,
                 std::function<void(int, int)> theme, int themeIndex,
                 int modeIndex,
                 std::function<void(const juce::String &)> fbOut,
                 std::function<void(bool)> fbEnable, bool fbEnabled,
                 const juce::String &fbId, std::function<void()> closed)
      : DocumentWindow("Settings", kBg, DocumentWindow::allButtons),
        onClosed(std::move(closed)) {
    setUsingNativeTitleBar(true);
    setContentOwned(new SettingsComponent(dm, std::move(fader), std::move(theme),
                                          themeIndex, modeIndex, std::move(fbOut),
                                          std::move(fbEnable), fbEnabled, fbId),
                    true);
    setResizable(true, true);
    centreWithSize(1100, 760);
    setVisible(true);
  }
  void closeButtonPressed() override {
    if (onClosed)
      onClosed();
  }
private:
  std::function<void()> onClosed;
};


class SurfaceComponent : public juce::Component,
                         private juce::AudioIODeviceCallback,
                         private juce::MidiInputCallback,
                         private juce::Timer {
public:
  struct Widget {
    enum Kind { Fader, Knob, Button, Label };
    Kind kind = Fader;
    juce::String id, label;
    juce::Rectangle<float> b; // normalised 0..1 inside the page content
    juce::Colour colour { 0xff5aa9ff };
    float value = 0.5f;
    bool toggle = false;
    int cc = -1;
    int channel = 1;
    bool showOnPhone = true;
    int paramIndex = -1;
    juce::String paramId;
    int chainIndex = 0;
  };

  class ParamListener : public juce::AudioProcessorListener {
  public:
    std::function<void(int)> onParam;
    void audioProcessorParameterChanged(juce::AudioProcessor *, int index,
                                        float) override {
      if (onParam)
        onParam(index);
    }
    void audioProcessorChanged(
        juce::AudioProcessor *,
        const juce::AudioProcessorListener::ChangeDetails &) override {}
  };

  SurfaceComponent() {
    setOpaque(true);
    setWantsKeyboardFocus(true);
    themeIndex = Fanfare::AppSettings::getInstance().getInt("themeIndex", 0);
    themeMode = Fanfare::AppSettings::getInstance().getInt("themeMode", 0);
    applySurfaceTheme(themeIndex, themeMode);
    feedbackDeviceId = Fanfare::AppSettings::getInstance().getString("feedbackDevice", {});
    feedbackEnabled = Fanfare::AppSettings::getInstance().getBool("feedbackEnabled", true);
    openFeedback();
    addAndMakeVisible(panic);
    panic.setButtonText("PANIC");
    panic.setColour(juce::TextButton::buttonColourId, kDanger);
    panic.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    panic.onClick = [] {};

    addAndMakeVisible(rigBtn);
    rigBtn.onClick = [this] { showRigMenu(); };

    addAndMakeVisible(clickBtn);
    addAndMakeVisible(tempoBtn);
    addAndMakeVisible(sigBtn);
    clickBtn.onClick = [this] {
      auto &clk = engine.getClickTrack();
      clk.setEnabled(!clk.isEnabled());
      updateClickButtons();
      saveRig();
    };
    tempoBtn.onClick = [this] { showClickPopover(); };
    sigBtn.onClick = [this] { showClickPopover(); };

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
    startTimerHz(30);

    const auto midiInputs = juce::MidiInput::getAvailableDevices();
    midiDeviceName = midiInputs.isEmpty() ? "All MIDI inputs · 16 parts"
                                         : midiInputs[0].name + " · 16 parts";

    addAndMakeVisible(editBtn);
    editBtn.setVisible(false);
    editBtn.onClick = [this] {
      editMode = !editMode;
      editBtn.setButtonText(editMode ? "Done" : "Edit");
      addBtn.setVisible(editMode && active == 2);
      selectedWidget = -1;
      repaint();
    };
    addAndMakeVisible(addBtn);
    addBtn.setVisible(false);
    addBtn.onClick = [this] {
      juce::PopupMenu menu;
      menu.addItem(1, "Fader");
      menu.addItem(2, "Knob");
      menu.addItem(3, "Button");
      menu.addItem(4, "Label");
      menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&addBtn),
                         [this](int result) {
                           if (result > 0)
                             addWidget(result);
                         });
    };
    buildDefaultWidgets();

    // Audio + MIDI: the engine runs inside the audio callback. A plugin is
    // loaded in the next commit; for now this proves the device/engine path.
    deviceManager.initialise(2, 4, nullptr, true);
    deviceManager.addAudioCallback(this);
    deviceManager.addMidiInputDeviceCallback({}, this);
    loadRig();
    updateClickButtons();
    repaint();
  }

  ~SurfaceComponent() override {
    stopTimer();
    saveRig();
    settingsWindow.reset();
    feedbackOut.reset();
    closeParamEditor();
    detachParamListener();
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

    // metronome pill (buttons are child components)
    auto metro = juce::Rectangle<int>(getWidth() - 520, 26, 190, 44).toFloat();
    g.setColour(kPanel2);
    g.fillRoundedRectangle(metro, 22.0f);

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

    if (active == 0) {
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
    } else if (active == 1) {
      const juce::String names[4] = {"Master", "Plugin", "Audio In", "Click"};
      const float levels[4] = {
        0.80f,
        engine.getSlot(0) ? engine.getSlot(0)->getFohLevel() : 0.0f,
        0.50f, 0.70f };
      const juce::Colour cols[4][3] = {
        { juce::Colour(0xff155a66), juce::Colour(0xff2f8fa3), juce::Colour(0xff63c4d6) },
        { juce::Colour(0xff6b4318), juce::Colour(0xffc98a4a), juce::Colour(0xffe8b77e) },
        { juce::Colour(0xff4a3a2a), juce::Colour(0xff9a7b5a), juce::Colour(0xffc9ad8a) },
        { juce::Colour(0xff3d3a6e), juce::Colour(0xff7b74c9), juce::Colour(0xffa9a3e8) } };
      const int fw = 120, gap = 64;
      const int total = 4 * fw + 3 * gap;
      int x = page.getCentreX() - total / 2;
      const int top = page.getY() + 150;
      const int h = page.getHeight() - 280;
      for (int i = 0; i < 4; ++i) {
        g.setColour(i == 0 ? kText : kDim);
        g.setFont(juce::Font(juce::FontOptions("Segoe UI", 16.0f, juce::Font::plain)));
        g.drawText(names[i], x - 20, top - 34, fw + 40, 24,
                   juce::Justification::centred);

        juce::Rectangle<float> tank((float)x, (float)top, (float)fw, (float)h);
        g.setColour(juce::Colour(0xff0a0b0e));
        g.fillRoundedRectangle(tank, 18.0f);

        const float lvl = juce::jlimit(0.0f, 1.0f, levels[i]);
        const float fh = (h - 4) * lvl;
        {
          juce::Graphics::ScopedSaveState ss(g);
          juce::Path clip; clip.addRoundedRectangle(tank, 18.0f);
          g.reduceClipRegion(clip);
          juce::Rectangle<float> liquid(tank.getX() + 2,
                                        tank.getBottom() - 2 - fh,
                                        tank.getWidth() - 4, fh);
          if (plainFaders) {
            g.setColour(cols[i][2]);
            g.fillRect(liquid);
          } else {
            juce::ColourGradient grad(cols[i][0], liquid.getX(), liquid.getBottom(),
                                      cols[i][2], liquid.getX(), liquid.getY(), false);
            grad.addColour(0.32, cols[i][1]);
            g.setGradientFill(grad);
            g.fillRect(liquid);

            if (fh > 3.0f) {
              juce::Path ripple;
              const float ry = liquid.getY();
              ripple.startNewSubPath(tank.getX() + 2, ry);
              for (float t = 0.0f; t <= 1.0f; t += 0.08f)
                ripple.lineTo(tank.getX() + 2 + t * (tank.getWidth() - 4),
                              ry + std::sin(t * 6.28318f * 2.0f) * 2.0f);
              g.setColour(cols[i][2].withAlpha(0.9f));
              g.strokePath(ripple, juce::PathStrokeType(1.5f));
            }
          }
          g.setColour(juce::Colours::white.withAlpha(0.05f));
          g.fillRoundedRectangle(tank.reduced(8.0f, 12.0f), 14.0f);
        }
        g.setColour(juce::Colour(0x22ffffff));
        g.drawRoundedRectangle(tank, 18.0f, 1.0f);

        const float db = lvl > 0.0001f ? 20.0f * std::log10(lvl) : -100.0f;
        g.setColour(kDim);
        g.setFont(juce::Font(juce::FontOptions("Segoe UI", 14.0f, juce::Font::plain)));
        g.drawText(db <= -99.0f ? "-inf dB"
                                : juce::String(db, 1) + " dB",
                   x - 20, top + h + 10, fw + 40, 22,
                   juce::Justification::centred);
        x += fw + gap;
      }
    } else if (active == 2) {
      paintVisual(g);
    } else {
      g.setColour(kDim);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 22.0f, juce::Font::bold)));
      g.drawText("Settings", page.reduced(48, 40).withTrimmedTop(20),
                 juce::Justification::topLeft);
      g.setColour(kFaint);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 14.0f, juce::Font::plain)));
      g.drawText("The separate Settings window lands next.",
                 page.reduced(48, 40).withTrimmedTop(54),
                 juce::Justification::topLeft);
    }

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
    rigBtn.setBounds(360, 30, 84, 36);
    clickBtn.setBounds(getWidth() - 512, 30, 76, 36);
    tempoBtn.setBounds(getWidth() - 432, 30, 46, 36);
    sigBtn.setBounds(getWidth() - 382, 30, 44, 36);

    auto tabRow = juce::Rectangle<int>(0, 96, getWidth(), 72);
    const int tabW = 118;
    int x = getWidth() / 2 - (tabW * 4) / 2;
    for (auto *b : tabs) {
      b->setBounds(x + 6, tabRow.getY() + 15, tabW - 12, 42);
      x += tabW;
    }

    auto page = getLocalBounds().withTrimmedTop(96 + 72).withTrimmedBottom(36)
                    .reduced(28, 10);
    pageRect = page;
    editBtn.setBounds(getWidth() - 170, 96 + 18, 90, 36);
    addBtn.setBounds(getWidth() - 70, 96 + 18, 36, 36);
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

  // ---- plugin browser (milestone 3) ----
  void timerCallback() override {
    if (feedbackOut != nullptr) {
      Fanfare::MidiFeedbackBus::getInstance().drain(
          [this](int channel, int cc, int value) {
            if (feedbackOut != nullptr)
              feedbackOut->sendMessageNow(
                  juce::MidiMessage::controllerEvent(channel, cc, value));
          });
    }
    if (auto *d = deviceManager.getCurrentAudioDevice()) {
      const auto name = d->getTypeName() + " · " + d->getName();
      if (name != audioDeviceName) {
        audioDeviceName = name;
        repaint();
      }
    }
    bool valuesChanged = false;
    if (auto *slot = engine.getSlot(0)) {
      if (auto *plugin = slot->getPluginInstance(0)) {
        auto &params = plugin->getParameters();
        for (auto &w : widgets) {
          if (w.paramIndex >= 0 && w.paramIndex < (int)params.size()) {
            const float v = params[w.paramIndex]->getValue();
            if (std::abs(v - w.value) > 0.002f) {
              w.value = v;
              valuesChanged = true;
              pushWidget(w);
            }
          }
        }
      }
    }
    if (valuesChanged)
      repaint();
    syncClickButtons();
    refreshPluginList();
  }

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
    if (pendingPluginPath.isNotEmpty()) {
      for (int i = 0; i < n; ++i) {
        if (engine.getAvailablePluginPath(i) == pendingPluginPath) {
          pluginBox.setSelectedId(i + 1, juce::dontSendNotification);
          pendingPluginPath.clear();
          loadSelectedPlugin();
          break;
        }
      }
    }
    repaint();
  }

  void loadSelectedPlugin() {
    const int idx = pluginBox.getSelectedId() - 1;
    if (idx < 0 || idx >= engine.getNumAvailablePlugins()) {
      statusLabel.setText("Pick a plugin first.", juce::dontSendNotification);
      return;
    }
    detachParamListener();
    closeParamEditor();
    if (auto *slot = engine.getSlot(0)) {
      slot->setInputChannelIndex(0);
      slot->setInputStereo(true);
      slot->setFohLevel(0.8f);
      slot->setIemLevel(0.8f);
    }
    const auto name = engine.getAvailablePluginName(idx);
    statusLabel.setText("Loading " + name + "...", juce::dontSendNotification);
    engine.loadPluginIntoSlot(0, 0, idx,
                              [this, name, idx](bool ok, const juce::String &error) {
      juce::MessageManager::callAsync([this, ok, error, name, idx] {
        if (ok)
          loadedPluginName = name;
        if (ok) {
          loadedPluginPath = engine.getAvailablePluginPath(idx);
          saveRig();
        }
        statusLabel.setText(ok ? ("Loaded " + name + ". Play the keyboard.")
                               : ("Load failed: " + error),
                            juce::dontSendNotification);
        repaint();
      });
    });
  }

  // ---- parameter mapping ----
  void detachParamListener() {
    if (listeningPlugin && paramListener)
      listeningPlugin->removeListener(paramListener.get());
    listeningPlugin = nullptr;
    paramListener.reset();
  }

  void closeParamEditor() {
    if (paramEditorWindow != nullptr) {
      delete paramEditorWindow.getComponent();
      paramEditorWindow = nullptr;
    }
  }

  void openPluginEditor() {
    auto *slot = engine.getSlot(0);
    auto *plugin = slot ? slot->getPluginInstance(0) : nullptr;
    if (!plugin)
      return;
    if (auto *editor = plugin->createEditorIfNeeded()) {
      juce::DialogWindow::LaunchOptions o;
      o.content.setNonOwned(editor);
      o.dialogTitle = plugin->getName();
      o.dialogBackgroundColour = kBg;
      o.escapeKeyTriggersCloseButton = true;
      o.useNativeTitleBar = true;
      o.resizable = true;
      paramEditorWindow = o.launchAsync();
    }
  }

  void startParameterLearn() {
    if (selectedWidget < 0 || selectedWidget >= (int)widgets.size())
      return;
    auto *slot = engine.getSlot(0);
    auto *plugin = slot ? slot->getPluginInstance(0) : nullptr;
    if (!plugin) {
      learnStatus = "Load a plugin first.";
      repaint();
      return;
    }
    auto &w = widgets[selectedWidget];
    if (w.cc < 0) {
      int cc = 80;
      bool used = true;
      while (used && cc < 128) {
        used = false;
        for (auto &other : widgets)
          if (other.cc == cc) {
            used = true;
            break;
          }
        if (used)
          ++cc;
      }
      w.cc = cc < 128 ? cc : 80;
      w.channel = 1;
    }
    detachParamListener();
    listeningPlugin = plugin;
    const int idx = selectedWidget;
    paramListener = std::make_unique<ParamListener>();
    paramListener->onParam = [this, idx](int parameterIndex) {
      juce::MessageManager::callAsync([this, idx, parameterIndex] {
        if (idx < 0 || idx >= (int)widgets.size())
          return;
        auto *slot = engine.getSlot(0);
        auto *plugin = slot ? slot->getPluginInstance(0) : nullptr;
        if (!plugin)
          return;
        auto &params = plugin->getParameters();
        if (parameterIndex < 0 || parameterIndex >= (int)params.size())
          return;
        juce::String id;
        if (auto *withId = dynamic_cast<juce::AudioProcessorParameterWithID *>(
                params[parameterIndex]))
          id = withId->paramID;
        auto &w = widgets[idx];
        w.paramIndex = parameterIndex;
        w.paramId = id;
        w.chainIndex = 0;
        slot->mapCCToParameter(w.cc, 0, id, parameterIndex);
        learnStatus = "Bound to " + params[parameterIndex]->getName(40) +
                      " · CC " + juce::String(w.cc);
        detachParamListener();
        repaint();
      });
    };
    plugin->addListener(paramListener.get());
    learnStatus = "Move a control in the plugin window.";
    openPluginEditor();
    repaint();
  }

  void applyWidgetToPlugin(const Widget &w) {
    if (w.paramIndex < 0)
      return;
    auto *slot = engine.getSlot(w.chainIndex);
    auto *plugin = slot ? slot->getPluginInstance(w.chainIndex) : nullptr;
    if (!plugin)
      return;
    auto &params = plugin->getParameters();
    if (w.paramIndex < (int)params.size())
      params[w.paramIndex]->setValueNotifyingHost(
          juce::jlimit(0.0f, 1.0f, w.value));
  }

  void openFeedback() {
    feedbackOut.reset();
    if (!feedbackEnabled || feedbackDeviceId.isEmpty())
      return;
    feedbackOut = juce::MidiOutput::openDevice(feedbackDeviceId);
  }

  void pushWidget(const Widget &w) {
    if (w.cc < 0)
      return;
    Fanfare::MidiFeedbackBus::getInstance().push(
        w.channel, w.cc,
        juce::jlimit(0, 127, juce::roundToInt(w.value * 127.0f)));
  }

  juce::File rigFile() const {
    return FanfareConstants::getAppDirectory().getChildFile("Surface.rig");
  }

  void saveRigTo(const juce::File &f) {
    juce::DynamicObject::Ptr root = new juce::DynamicObject();
    root->setProperty("version", 1);
    root->setProperty("theme", themeIndex);
    root->setProperty("mode", themeMode);
    root->setProperty("plainFaders", plainFaders);
    root->setProperty("feedbackDevice", feedbackDeviceId);
    root->setProperty("feedbackEnabled", feedbackEnabled);
    root->setProperty("pluginPath", loadedPluginPath);
    root->setProperty("clickEnabled", engine.getClickTrack().isEnabled());
    root->setProperty("clickBpm", engine.getClickTrack().getBpm());
    root->setProperty("clickBeats", clickBeats);
    root->setProperty("clickSig", clickSig);
    root->setProperty("clickMode", clickMode);
    root->setProperty("clickLevel", engine.getClickTrack().getLevel());
    juce::Array<juce::var> arr;
    for (auto &w : widgets) {
      juce::DynamicObject::Ptr o = new juce::DynamicObject();
      o->setProperty("kind", (int)w.kind);
      o->setProperty("id", w.id);
      o->setProperty("label", w.label);
      o->setProperty("x", w.b.getX());
      o->setProperty("y", w.b.getY());
      o->setProperty("w", w.b.getWidth());
      o->setProperty("h", w.b.getHeight());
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
    plainFaders = (bool)root->getProperty("plainFaders");
    feedbackDeviceId = root->getProperty("feedbackDevice").toString();
    feedbackEnabled = (bool)root->getProperty("feedbackEnabled");
    loadedPluginPath = root->getProperty("pluginPath").toString();
    pendingPluginPath = loadedPluginPath;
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
    if (root->hasProperty("clickLevel"))
      clk.setLevel((float)(double)root->getProperty("clickLevel"));
    clk.setBeatsPerBar(clickBeats);
    clk.setMode(clickMode);
    updateClickButtons();
    if (auto *a = root->getProperty("widgets").getArray()) {
      widgets.clear();
      for (auto &v : *a) {
        auto *o = v.getDynamicObject();
        if (!o)
          continue;
        Widget w;
        w.kind = (Widget::Kind)juce::jlimit(0, 3, (int)o->getProperty("kind"));
        w.id = o->getProperty("id").toString();
        w.label = o->getProperty("label").toString();
        w.b = { (float)(double)o->getProperty("x"),
                (float)(double)o->getProperty("y"),
                (float)(double)o->getProperty("w"),
                (float)(double)o->getProperty("h") };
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
    applySurfaceTheme(themeIndex, themeMode);
    openFeedback();
  }

  void loadRig() {
    auto f = rigFile();
    if (!f.existsAsFile()) {
      auto legacy =
          FanfareConstants::getAppDirectory().getChildFile("next-rig.json");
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
        "Save rig as...",
        FanfareConstants::getAppDirectory().getChildFile("SurfaceRig.rig"),
        "*.rig");
    juce::Component::SafePointer<SurfaceComponent> safe(this);
    chooser->launchAsync(
        juce::FileBrowserComponent::saveMode |
            juce::FileBrowserComponent::canSelectFiles |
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
          safe->saveRig();
        });
  }

  void loadRigAs() {
    auto chooser = std::make_shared<juce::FileChooser>(
        "Load rig...", FanfareConstants::getAppDirectory(), "*.rig;*.json");
    juce::Component::SafePointer<SurfaceComponent> safe(this);
    chooser->launchAsync(
        juce::FileBrowserComponent::openMode |
            juce::FileBrowserComponent::canSelectFiles,
        [safe, chooser](const juce::FileChooser &fc) {
          if (!safe)
            return;
          auto f = fc.getResult();
          if (f == juce::File{})
            return;
          safe->loadRigFrom(f);
          safe->saveRig();
          safe->repaint();
        });
  }

  // ---- Visual widget canvas ----
  juce::Rectangle<int> widgetArea() const { return pageRect.reduced(34, 28); }

  juce::Rectangle<float> widgetRect(const Widget &w) const {
    auto a = widgetArea().toFloat();
    return { a.getX() + w.b.getX() * a.getWidth(),
             a.getY() + w.b.getY() * a.getHeight(),
             w.b.getWidth() * a.getWidth(),
             w.b.getHeight() * a.getHeight() };
  }

  void buildDefaultWidgets() {
    widgets.clear();
    const juce::Colour lane[8] = {
      juce::Colour(0xff2f8fa3), juce::Colour(0xffc98a4a),
      juce::Colour(0xff7b74c9), juce::Colour(0xff5aa383),
      juce::Colour(0xff9a7b5a), juce::Colour(0xffa35a72),
      juce::Colour(0xff5a78a3), juce::Colour(0xff8a8a8a) };
    const float laneW = 1.0f / 9.0f;

    for (int i = 0; i < 8; ++i) {
      Widget p;
      p.kind = Widget::Button;
      p.id = "part" + juce::String(i + 1) + ".select";
      p.label = "Part " + juce::String(i + 1);
      p.b = { i * laneW + 0.003f, 0.0f, laneW - 0.006f, 0.05f };
      p.colour = (i == 0 ? kAccent : kPanel3);
      p.toggle = true;
      p.value = (i == 0 ? 1.0f : 0.0f);
      p.cc = 60 + i;
      p.channel = 1;
      widgets.push_back(p);

      Widget l;
      l.kind = Widget::Label;
      l.id = "lane" + juce::String(i + 1) + ".label";
      l.label = "Part " + juce::String(i + 1);
      l.b = { i * laneW + 0.004f, 0.06f, laneW - 0.008f, 0.03f };
      l.showOnPhone = false;
      widgets.push_back(l);

      Widget k;
      k.kind = Widget::Knob;
      k.id = "part" + juce::String(i + 1) + ".knob";
      k.label = "Cutoff";
      k.b = { i * laneW + 0.008f, 0.095f, laneW - 0.016f, 0.115f };
      k.colour = lane[i];
      k.value = 0.30f + 0.06f * i;
      k.cc = 30 + i;
      k.channel = 1;
      widgets.push_back(k);

      Widget f;
      f.kind = Widget::Fader;
      f.id = "part" + juce::String(i + 1) + ".fader";
      f.b = { i * laneW + 0.014f, 0.245f, laneW - 0.028f, 0.55f };
      f.colour = lane[i];
      f.value = 0.44f + 0.05f * i;
      f.cc = 20 + i;
      f.channel = 1;
      widgets.push_back(f);

      Widget m;
      m.kind = Widget::Button;
      m.id = "part" + juce::String(i + 1) + ".mute";
      m.label = "M";
      m.b = { i * laneW + 0.008f, 0.82f, (laneW - 0.024f) / 2.0f, 0.04f };
      m.colour = juce::Colour(0xffe06a63);
      m.toggle = true;
      m.cc = 40 + i;
      m.channel = 1;
      widgets.push_back(m);

      Widget s;
      s.kind = Widget::Button;
      s.id = "part" + juce::String(i + 1) + ".solo";
      s.label = "S";
      s.b = { i * laneW + 0.008f + (laneW - 0.024f) / 2.0f + 0.004f, 0.82f,
              (laneW - 0.024f) / 2.0f, 0.04f };
      s.colour = juce::Colour(0xffe0b25c);
      s.toggle = true;
      s.cc = 50 + i;
      s.channel = 1;
      widgets.push_back(s);
    }

    Widget ml;
    ml.kind = Widget::Label;
    ml.id = "master.label";
    ml.label = "Master";
    ml.b = { 8 * laneW + 0.004f, 0.0f, laneW - 0.008f, 0.05f };
    ml.showOnPhone = false;
    widgets.push_back(ml);

    Widget mf;
    mf.kind = Widget::Fader;
    mf.id = "master.fader";
    mf.label = "Master";
    mf.b = { 8 * laneW + 0.018f, 0.245f, laneW - 0.036f, 0.59f };
    mf.colour = juce::Colour(0xff2f8fa3);
    mf.value = 0.64f;
    mf.cc = 70;
    mf.channel = 1;
    widgets.push_back(mf);

    Widget st;
    st.kind = Widget::Button;
    st.id = "master.stop";
    st.label = "STOP";
    st.b = { 8 * laneW + 0.014f, 0.86f, laneW - 0.028f, 0.05f };
    st.colour = juce::Colour(0xffc94a44);
    st.cc = 71;
    st.channel = 1;
    widgets.push_back(st);
  }

  void addWidget(int kind) {
    Widget w;
    w.kind = static_cast<Widget::Kind>(juce::jlimit(0, 3, kind - 1));
    w.id = "widget" + juce::String((int)widgets.size() + 1);
    w.label = w.kind == Widget::Fader ? "Fader"
             : w.kind == Widget::Knob  ? "Knob"
             : w.kind == Widget::Button ? "Button" : "Label";
    w.b = { 0.42f, 0.34f,
            w.kind == Widget::Fader ? 0.07f : 0.10f,
            w.kind == Widget::Fader ? 0.40f
            : w.kind == Widget::Label ? 0.04f : 0.10f };
    w.colour = kAccent;
    widgets.push_back(w);
    selectedWidget = (int)widgets.size() - 1;
    saveRig();
    repaint();
  }

  static juce::String kindName(Widget::Kind k) {
    switch (k) {
      case Widget::Fader: return "Fader";
      case Widget::Knob: return "Knob";
      case Widget::Button: return "Button";
      default: return "Label";
    }
  }

  juce::Rectangle<int> inspectorBounds() const {
    return { pageRect.getRight() - 440, pageRect.getY() + 16, 420,
             pageRect.getHeight() - 32 };
  }
  juce::Rectangle<int> insTabsRect() const {
    auto r = inspectorBounds().reduced(18, 16);
    return r.removeFromTop(38);
  }
  juce::Rectangle<int> insLearnRect() const {
    auto r = inspectorBounds().reduced(20, 18);
    r.removeFromTop(150);
    return r.removeFromTop(52);
  }
  juce::Rectangle<int> insPhoneRect() const {
    auto r = inspectorBounds().reduced(20, 18);
    r.removeFromTop(220);
    return r.removeFromTop(28);
  }
  juce::Rectangle<int> insSwatchRect(int i) const {
    auto r = inspectorBounds().reduced(20, 18);
    r.removeFromTop(130);
    auto row = r.removeFromTop(34);
    const int w = row.getWidth() / 8;
    return { row.getX() + i * w + 4, row.getY() + 4, 24, 24 };
  }

  void paintVisual(juce::Graphics &g) {
    for (int i = 0; i < (int)widgets.size(); ++i) {      const auto &w = widgets[i];
      auto r = widgetRect(w);

      if (w.kind == Widget::Fader) {
        g.setColour(juce::Colour(0xff0a0b0e));
        g.fillRoundedRectangle(r, 16.0f);

        const float lvl = juce::jlimit(0.0f, 1.0f, w.value);
        const float fh = (r.getHeight() - 2.0f) * lvl;
        {
          juce::Graphics::ScopedSaveState ss(g);
          juce::Path clip;
          clip.addRoundedRectangle(r, 16.0f);
          g.reduceClipRegion(clip);
          juce::Rectangle<float> liquid(r.getX() + 1.0f,
                                        r.getBottom() - 1.0f - fh,
                                        r.getWidth() - 2.0f, fh);
          if (plainFaders) {
            g.setColour(w.colour);
            g.fillRect(liquid);
          } else {
            juce::ColourGradient grad(w.colour.darker(0.70f), liquid.getX(),
                                      liquid.getBottom(), w.colour.brighter(0.15f),
                                      liquid.getX(), liquid.getY(), false);
            g.setGradientFill(grad);
            g.fillRect(liquid);
            if (fh > 4.0f) {
              juce::Path ripple;
              ripple.startNewSubPath(r.getX() + 1.0f, liquid.getY());
              for (float t = 0.0f; t <= 1.0f; t += 0.1f)
                ripple.lineTo(r.getX() + 1.0f + t * (r.getWidth() - 2.0f),
                              liquid.getY() + std::sin(t * 6.28318f * 1.5f) * 2.0f);
              g.setColour(w.colour.brighter(0.30f));
              g.strokePath(ripple, juce::PathStrokeType(1.3f));
            }
          }
        }
        g.setColour(juce::Colour(0x22ffffff));
        g.drawRoundedRectangle(r, 16.0f, 1.0f);
      } else if (w.kind == Widget::Knob) {
        auto c = r.getCentre();
        const float rad = juce::jmin(r.getWidth(), r.getHeight()) * 0.40f;
        g.setColour(kPanel4);
        g.fillEllipse(c.x - rad, c.y - rad, rad * 2.0f, rad * 2.0f);
        g.setColour(kLine2);
        g.drawEllipse(c.x - rad, c.y - rad, rad * 2.0f, rad * 2.0f, 1.0f);

        const float ang0 = -2.356194f;
        const float ang1 = ang0 + 4.712389f * juce::jlimit(0.0f, 1.0f, w.value);
        juce::Path ring;
        ring.addCentredArc(c.x, c.y, rad + 4.0f, rad + 4.0f, 0.0f, ang0, ang1,
                           true);
        g.setColour(w.colour);
        g.strokePath(ring, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved,
                                                juce::PathStrokeType::rounded));
        g.setColour(kText);
        g.drawLine(c.x, c.y,
                   c.x + std::cos(ang1) * (rad - 7.0f),
                   c.y + std::sin(ang1) * (rad - 7.0f), 2.0f);
        g.setColour(kFaint);
        g.setFont(juce::Font(juce::FontOptions("Segoe UI", 11.0f, juce::Font::plain)));
        g.drawText(w.label, r.getX() - 10.0f, r.getBottom() + 1.0f,
                   r.getWidth() + 20.0f, 16.0f, juce::Justification::centred);
      } else if (w.kind == Widget::Button) {
        const bool on = w.value > 0.5f;
        g.setColour(on ? w.colour : kPanel2);
        g.fillRoundedRectangle(r, 10.0f);
        g.setColour(on ? kAccentInk : kText);
        g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f, juce::Font::bold)));
        g.drawText(w.label, r, juce::Justification::centred);
        g.setColour(kLine);
        g.drawRoundedRectangle(r, 10.0f, 1.0f);
      } else {
        g.setColour(kDim);
        g.setFont(juce::Font(juce::FontOptions("Segoe UI", 13.0f,
                                               juce::Font::plain)));
        g.drawText(w.label, r, juce::Justification::centred);
      }

      if (editMode && i == selectedWidget) {
        g.setColour(kAccent);
        g.drawRoundedRectangle(r.expanded(3.0f), 6.0f, 2.0f);
        g.fillRect(r.getRight() - 7.0f, r.getBottom() - 7.0f, 12.0f, 12.0f);
      }
    }
    paintInspector(g);
  }

  void paintInspector(juce::Graphics &g) {
    if (!editMode || selectedWidget < 0 ||
        selectedWidget >= (int)widgets.size())
      return;
    const auto &w = widgets[selectedWidget];
    auto r = inspectorBounds();
    g.setColour(kPanel2);
    g.fillRoundedRectangle(r.toFloat(), 18.0f);
    g.setColour(kLine2);
    g.drawRoundedRectangle(r.toFloat(), 18.0f, 1.0f);

    g.setColour(kText);
    g.setFont(juce::Font(juce::FontOptions("Segoe UI", 16.0f, juce::Font::bold)));
    g.drawText(kindName(w.kind) + " · " + w.label,
               r.reduced(20, 16).removeFromTop(24),
               juce::Justification::centredLeft);

    auto tr = insTabsRect();
    const int tw = tr.getWidth() / 4;
    const char *names[4] = {"Widget", "Parameter", "MIDI", "Style"};
    for (int i = 0; i < 4; ++i) {
      auto tab = tr.withX(tr.getX() + i * tw).withWidth(tw - 4);
      if (i == inspectorTab) {
        g.setColour(kPanel3);
        g.fillRoundedRectangle(tab.toFloat(), 999.0f);
        g.setColour(kAccent);
        g.drawRoundedRectangle(tab.toFloat(), 999.0f, 1.0f);
      }
      g.setColour(i == inspectorTab ? kText : kFaint);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f,
                                             juce::Font::plain)));
      g.drawText(names[i], tab, juce::Justification::centred);
    }

    auto body = r.reduced(20, 18);
    body.removeFromTop(56);
    auto labelLine = [&](const juce::String &text) {
      g.setColour(kFaint);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 11.0f,
                                             juce::Font::plain)));
      g.drawText(text, body.removeFromTop(18), juce::Justification::centredLeft);
    };
    auto valueLine = [&](const juce::String &text) {
      g.setColour(kText);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 14.0f,
                                             juce::Font::plain)));
      g.drawText(text, body.removeFromTop(24), juce::Justification::centredLeft);
      body.removeFromTop(4);
    };

    if (inspectorTab == 0) {
      labelLine("TYPE");
      valueLine(kindName(w.kind));
      labelLine("ID");
      valueLine(w.id);
      labelLine("POSITION");
      valueLine(juce::String(w.b.getX(), 2) + ", " +
                juce::String(w.b.getY(), 2) + " · " +
                juce::String(w.b.getWidth(), 2) + " × " +
                juce::String(w.b.getHeight(), 2));
      auto pr = body.removeFromTop(26).removeFromLeft(46).toFloat();
      g.setColour(w.showOnPhone ? kAccent : kPanel3);
      g.fillRoundedRectangle(pr, 13.0f);
      g.setColour(w.showOnPhone ? kAccentInk : kDim);
      g.fillEllipse(w.showOnPhone ? pr.getRight() - 23.0f : pr.getX() + 3.0f,
                    pr.getY() + 3.0f, 20.0f, 20.0f);
      g.setColour(kDim);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f,
                                             juce::Font::plain)));
      g.drawText("Show on phone", body.withY((int)pr.getY()),
                 juce::Justification::centredLeft);
    } else if (inspectorTab == 1) {
      labelLine("TARGET");
      valueLine("None yet");
      labelLine("RANGE");
      valueLine("Min 0 · Max 127 · Invert off");
      auto lr = insLearnRect();
      g.setColour(kAccent);
      g.fillRoundedRectangle(lr.toFloat(), 12.0f);
      g.setColour(kAccentInk);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f,
                                             juce::Font::bold)));
      g.drawText("LEARN · move a control in the plugin", lr,
                 juce::Justification::centred);
    } else if (inspectorTab == 2) {
      labelLine("CC");
      valueLine(w.cc >= 0 ? juce::String(w.cc) : "Not set");
      labelLine("CHANNEL");
      valueLine(juce::String(w.channel));
      auto lr = insLearnRect();
      g.setColour(kAccent);
      g.fillRoundedRectangle(lr.toFloat(), 12.0f);
      g.setColour(kAccentInk);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f,
                                             juce::Font::bold)));
      g.drawText("LEARN · move a CC", lr, juce::Justification::centred);

      auto pr = insPhoneRect();
      auto sw = pr.removeFromLeft(46).toFloat();
      g.setColour(w.showOnPhone ? kAccent : kPanel3);
      g.fillRoundedRectangle(sw, 13.0f);
      g.setColour(w.showOnPhone ? kAccentInk : kDim);
      g.fillEllipse(w.showOnPhone ? sw.getRight() - 23.0f : sw.getX() + 3.0f,
                    sw.getY() + 3.0f, 20.0f, 20.0f);
      g.setColour(kDim);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f,
                                             juce::Font::plain)));
      g.drawText("Show on phone", pr, juce::Justification::centredLeft);
    } else {
      labelLine("LABEL");
      valueLine(w.label);
      labelLine("COLOUR");
      static const juce::uint32 sw[8] = {
        0xffe06a63, 0xffd98a5b, 0xffd9b25b, 0xff7fb98a,
        0xff5aa9ff, 0xff6f9be8, 0xffb08ab8, 0xff9a9aa0 };
      for (int i = 0; i < 8; ++i) {
        auto sr = insSwatchRect(i);
        g.setColour(juce::Colour(sw[i]));
        g.fillEllipse(sr.toFloat());
        if (w.colour == juce::Colour(sw[i])) {
          g.setColour(kText);
          g.drawEllipse(sr.toFloat().expanded(2.0f), 2.0f);
        }
      }
    }

    if (learnStatus.isNotEmpty()) {
      g.setColour(kFaint);
      g.setFont(juce::Font(juce::FontOptions("Segoe UI", 11.0f,
                                             juce::Font::plain)));
      g.drawText(learnStatus, r.reduced(20, 16).removeFromBottom(22),
                 juce::Justification::centredLeft);
    }
  }

  void mouseDown(const juce::MouseEvent &e) override {
    if (active != 2)
      return;
    const auto pi = e.getPosition();
    if (editMode && selectedWidget >= 0 &&
        selectedWidget < (int)widgets.size() &&
        inspectorBounds().contains(pi)) {
      auto tr = insTabsRect();
      if (tr.contains(pi)) {
        const int tw = juce::jmax(1, tr.getWidth() / 4);
        inspectorTab = juce::jlimit(0, 3, (pi.x - tr.getX()) / tw);
        repaint();
        return;
      }
      if (inspectorTab == 1 && insLearnRect().contains(pi)) {
        startParameterLearn();
        return;
      }
      if (inspectorTab == 2) {
        if (insLearnRect().contains(pi)) {
          midiLearnWidget.store(selectedWidget);
          learnStatus = "Move a CC from the phone or keyboard.";
          repaint();
          return;
        }
        if (insPhoneRect().contains(pi)) {
          widgets[selectedWidget].showOnPhone =
              !widgets[selectedWidget].showOnPhone;
          repaint();
          return;
        }
      }
      if (inspectorTab == 3) {
        static const juce::uint32 sw[8] = {
          0xffe06a63, 0xffd98a5b, 0xffd9b25b, 0xff7fb98a,
          0xff5aa9ff, 0xff6f9be8, 0xffb08ab8, 0xff9a9aa0 };
        for (int i = 0; i < 8; ++i)
          if (insSwatchRect(i).contains(pi)) {
            widgets[selectedWidget].colour = juce::Colour(sw[i]);
            repaint();
            return;
          }
      }
      return; // clicks inside the inspector never select a widget
    }

    const auto p = e.position;
    int hit = -1;
    for (int i = (int)widgets.size() - 1; i >= 0; --i)
      if (widgetRect(widgets[i]).contains(p)) {
        hit = i;
        break;
      }
    if (hit < 0) {
      selectedWidget = -1;
      repaint();
      return;
    }
    selectedWidget = hit;
    auto &w = widgets[hit];
    dragStart = p;
    startB = w.b;
    startValue = w.value;
    if (editMode) {
      auto r = widgetRect(w);
      resizing = p.x > r.getRight() - 16.0f && p.y > r.getBottom() - 16.0f;
    } else if (w.kind == Widget::Fader) {
      editingValue = true;
      auto r = widgetRect(w);
      w.value = juce::jlimit(0.0f, 1.0f,
                             1.0f - (p.y - r.getY()) / r.getHeight());
    } else if (w.kind == Widget::Knob) {
      editingValue = true;
    } else if (w.kind == Widget::Button) {
      w.value = w.toggle ? (w.value > 0.5f ? 0.0f : 1.0f) : 1.0f;
      applyWidgetToPlugin(w);
      pushWidget(w);
    }
    repaint();
  }

  void mouseDrag(const juce::MouseEvent &e) override {
    if (active != 2 || selectedWidget < 0)
      return;
    auto &w = widgets[selectedWidget];
    auto area = widgetArea().toFloat();
    const auto d = e.position - dragStart;
    if (editMode) {
      if (resizing) {
        w.b.setWidth(juce::jmax(0.02f, startB.getWidth() + d.x / area.getWidth()));
        w.b.setHeight(juce::jmax(0.02f, startB.getHeight() + d.y / area.getHeight()));
        w.b.setX(juce::jlimit(0.0f, 1.0f - w.b.getWidth(), startB.getX()));
        w.b.setY(juce::jlimit(0.0f, 1.0f - w.b.getHeight(), startB.getY()));
      } else {
        w.b.setX(juce::jlimit(0.0f, 1.0f - w.b.getWidth(),
                              startB.getX() + d.x / area.getWidth()));
        w.b.setY(juce::jlimit(0.0f, 1.0f - w.b.getHeight(),
                              startB.getY() + d.y / area.getHeight()));
      }
    } else if (editingValue) {
      if (w.kind == Widget::Fader) {
        auto r = widgetRect(w);
        w.value = juce::jlimit(0.0f, 1.0f,
                               1.0f - (e.position.y - r.getY()) / r.getHeight());
      } else if (w.kind == Widget::Knob) {
        w.value = juce::jlimit(0.0f, 1.0f, startValue - d.y / 300.0f);
      }
    }
    if (!editMode && editingValue) {
      applyWidgetToPlugin(w);
      pushWidget(w);
    }
    repaint();
  }

  void mouseUp(const juce::MouseEvent &) override {
    resizing = false;
    editingValue = false;
    saveRig();
  }

  bool keyPressed(const juce::KeyPress &key) override {
    if (active == 2 && editMode) {
      if (key == juce::KeyPress::deleteKey || key == juce::KeyPress::backspaceKey) {
        if (selectedWidget >= 0 &&
            selectedWidget < (int)widgets.size()) {
          widgets.erase(widgets.begin() + selectedWidget);
          selectedWidget = -1;
          saveRig();
          repaint();
          return true;
        }
      }
      if (key == juce::KeyPress::escapeKey) {
        editMode = false;
        editBtn.setButtonText("Edit");
        addBtn.setVisible(false);
        selectedWidget = -1;
        repaint();
        return true;
      }
    }
    return false;
  }

  void updateClickButtons() {
    auto &clk = engine.getClickTrack();
    const bool on = clk.isEnabled();
    clickBtn.setButtonText(on ? "CLICK ON" : "CLICK");
    clickBtn.setColour(juce::TextButton::buttonColourId, on ? kAccent : kPanel2);
    clickBtn.setColour(juce::TextButton::textColourOffId, on ? kAccentInk : kText);
    tempoBtn.setButtonText(juce::String(juce::roundToInt(clk.getBpm())));
    sigBtn.setButtonText(clickSig);
    repaint();
  }

  void syncClickButtons() {
    auto &clk = engine.getClickTrack();
    const auto bpm = juce::String(juce::roundToInt(clk.getBpm()));
    const bool on = (clickBtn.getButtonText() == "CLICK ON");
    if (tempoBtn.getButtonText() != bpm || sigBtn.getButtonText() != clickSig ||
        on != clk.isEnabled())
      updateClickButtons();
  }

  void showClickPopover() {
    auto &clk = engine.getClickTrack();
    struct Pop : public juce::Component {
      Fanfare::IemClickTrack &clk;
      int &beats;
      juce::String &sigText;
      int &mode;
      juce::Label bpmL, sigL, modeL, levelL;
      juce::Slider bpm, level;
      juce::ComboBox sig, modeB;
      juce::ToggleButton on{"Click enabled"};
      Pop(Fanfare::IemClickTrack &c, int &b, juce::String &s, int &m)
          : clk(c), beats(b), sigText(s), mode(m) {
        setSize(330, 340);
        auto lab = [this](juce::Label &l, const juce::String &t) {
          addAndMakeVisible(l);
          l.setText(t, juce::dontSendNotification);
          l.setColour(juce::Label::textColourId, kDim);
          l.setFont(juce::Font(juce::FontOptions("Segoe UI", 12.0f,
                                                 juce::Font::plain)));
        };
        lab(bpmL, "BPM");
        lab(sigL, "TIME SIGNATURE");
        lab(modeL, "COUNT-IN");
        lab(levelL, "LEVEL");
        addAndMakeVisible(on);
        on.setToggleState(clk.isEnabled(), juce::dontSendNotification);
        on.onClick = [this] { clk.setEnabled(on.getToggleState()); };
        addAndMakeVisible(bpm);
        bpm.setRange(40.0, 240.0, 1.0);
        bpm.setValue(clk.getBpm(), juce::dontSendNotification);
        bpm.setTextBoxStyle(juce::Slider::TextBoxRight, false, 64, 24);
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
        modeB.onChange = [this] {
          mode = modeB.getSelectedId();
          clk.setMode(mode);
        };
        addAndMakeVisible(level);
        level.setRange(0.0, 1.0, 0.01);
        level.setValue(clk.getLevel(), juce::dontSendNotification);
        level.setTextBoxStyle(juce::Slider::TextBoxRight, false, 64, 24);
        level.onValueChange = [this] { clk.setLevel((float)level.getValue()); };
      }
      void resized() override {
        auto r = getLocalBounds().reduced(18, 14);
        on.setBounds(r.removeFromTop(28));
        r.removeFromTop(10);
        bpmL.setBounds(r.removeFromTop(18));
        bpm.setBounds(r.removeFromTop(30));
        r.removeFromTop(8);
        sigL.setBounds(r.removeFromTop(18));
        sig.setBounds(r.removeFromTop(30));
        r.removeFromTop(8);
        modeL.setBounds(r.removeFromTop(18));
        modeB.setBounds(r.removeFromTop(30));
        r.removeFromTop(8);
        levelL.setBounds(r.removeFromTop(18));
        level.setBounds(r.removeFromTop(30));
      }
    };
    auto *comp = new Pop(clk, clickBeats, clickSig, clickMode);
    juce::CallOutBox::launchAsynchronously(std::unique_ptr<juce::Component>(comp),
                                           tempoBtn.getScreenBounds(), nullptr);
    updateClickButtons();
  }

  void showRigMenu() {
    juce::PopupMenu m;
    m.addItem(1, "Save rig as... (.rig)");
    m.addItem(2, "Load rig... (.rig / .json)");
    m.addSeparator();
    m.addItem(3, "Reveal data folder");
    m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&rigBtn),
                    [this](int result) {
                      if (result == 1)
                        saveRigAs();
                      else if (result == 2)
                        loadRigAs();
                      else if (result == 3)
                        rigFile().getParentDirectory().revealToUser();
                    });
  }

  void openSettings() {    if (settingsWindow) {
      settingsWindow->toFront(true);
      return;
    }
    juce::Component::SafePointer<SurfaceComponent> safe(this);
    settingsWindow = std::make_unique<SettingsWindow>(
        deviceManager,
        [this](bool plain) {
          plainFaders = plain;
          saveRig();
          repaint();
        },
        [this](int theme, int mode) {
          themeIndex = theme;
          themeMode = mode;
          applySurfaceTheme(themeIndex, themeMode);
          auto &s = Fanfare::AppSettings::getInstance();
          s.setInt("themeIndex", themeIndex);
          s.setInt("themeMode", themeMode);
          saveRig();
          repaint();
        },
        themeIndex, themeMode,
        [this](const juce::String &id) {
          feedbackDeviceId = id;
          Fanfare::AppSettings::getInstance().setString("feedbackDevice", id);
          openFeedback();
          saveRig();
        },
        [this](bool on) {
          feedbackEnabled = on;
          Fanfare::AppSettings::getInstance().setBool("feedbackEnabled", on);
          openFeedback();
          saveRig();
        },
        feedbackEnabled, feedbackDeviceId,
        [safe] {
          juce::MessageManager::callAsync([safe] {
            if (safe)
              safe->settingsWindow.reset();
          });
        });
  }

  void selectTab(int index) {
    if (index == 3) {
      openSettings();
      return;
    }
    active = index;
    for (int i = 0; i < tabs.size(); ++i) {
      tabs[i]->setColour(juce::TextButton::buttonColourId,
                         i == active ? kPanel3 : kPanel2);
      tabs[i]->setColour(juce::TextButton::textColourOffId,
                         i == active ? kText : kDim);
      tabs[i]->setColour(juce::TextButton::buttonOnColourId, kPanel3);
    }
    const bool wiring = (index == 0);
    scanBtn.setVisible(wiring);
    pluginBox.setVisible(wiring);
    loadBtn.setVisible(wiring);
    statusLabel.setVisible(wiring);
    editBtn.setVisible(index == 2);
    addBtn.setVisible(index == 2 && editMode);
    repaint();
  }

  static constexpr const char *kTabs[4] = {"Wiring", "Mix", "Visual", "Settings"};

  std::vector<Widget> widgets;
  int selectedWidget = -1;
  int inspectorTab = 1;       // 0 Widget, 1 Parameter, 2 MIDI, 3 Style
  std::atomic<int> midiLearnWidget { -1 };
  juce::String learnStatus;
  std::unique_ptr<ParamListener> paramListener;
  juce::AudioProcessor *listeningPlugin = nullptr;
  juce::Component::SafePointer<juce::DialogWindow> paramEditorWindow;
  std::unique_ptr<juce::MidiOutput> feedbackOut;
  juce::String feedbackDeviceId;
  bool feedbackEnabled = true;
  juce::String loadedPluginPath;
  juce::String pendingPluginPath;
  bool plainFaders = false;
  int themeIndex = 0;
  int themeMode = 0;
  bool editMode = false;
  bool resizing = false;
  bool editingValue = false;
  juce::Point<float> dragStart;
  juce::Rectangle<float> startB;
  float startValue = 0.5f;
  juce::Rectangle<int> pageRect;
  juce::TextButton editBtn{"Edit"};
  juce::TextButton addBtn{"+"};
  std::unique_ptr<SettingsWindow> settingsWindow;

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
  juce::TextButton rigBtn{"Rig"};
  juce::TextButton clickBtn{"CLICK"}, tempoBtn{"96"}, sigBtn{"4/4"};
  int clickBeats = 4;
  juce::String clickSig = "4/4";
  int clickMode = 1;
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
