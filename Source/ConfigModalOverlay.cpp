#include "ConfigModalOverlay.h"
#include "BoutiqueLookAndFeel.h"
#include "ButtonRoles.h"
#include "HelpLauncher.h"
#include "ThemeManager.h"
#include "Version.h"

namespace {
const char *const kTabNames[5] = {
    "AUDIO & MIDI", "APPEARANCE", "MIDI LEARN", "SHORTCUTS", "ROUTING"};
}

ConfigModalOverlay::ConfigModalOverlay(Actions a) : actions(std::move(a)) {
  // Title is drawn as an engraved header in ModalFrame::paintOverlayScrimAndPanel
  titleLabel.setVisible(false);

  // Tab bar
  for (int i = 0; i < kNumTabs; ++i) {
    tabButtons[i].setButtonText(kTabNames[i]);
    Fanfare::setButtonRole(tabButtons[i], Fanfare::ButtonRole::Subtle);
    tabButtons[i].onClick = [this, i] { selectTab(i); };
    addAndMakeVisible(tabButtons[i]);
  }

  infoLabel.setColour(juce::Label::backgroundColourId, juce::Colours::transparentBlack);
  infoLabel.setFont(BoutiqueLookAndFeel::monoFont(11.5f, true));
  infoLabel.setJustificationType(juce::Justification::centredLeft);
  addAndMakeVisible(infoLabel);

  themeLabel.setFont(BoutiqueLookAndFeel::condensedFont(12.0f, 0.08f));
  themeLabel.setJustificationType(juce::Justification::centredLeft);
  addAndMakeVisible(themeLabel);

  themeCombo.addItemList(ThemeManager::getInstance().getThemeNames(), 1);
  themeCombo.setSelectedItemIndex(ThemeManager::getInstance().getCurrentIndex(),
                                  juce::dontSendNotification);
  themeCombo.onChange = [this] {
    ThemeManager::getInstance().setCurrentByIndex(themeCombo.getSelectedItemIndex());
    lookAndFeelChanged();
    themeCombo.sendLookAndFeelChange();
    repaint();
  };
  addAndMakeVisible(themeCombo);

  uiScaleLabel.setFont(BoutiqueLookAndFeel::condensedFont(12.0f, 0.08f));
  uiScaleLabel.setJustificationType(juce::Justification::centredLeft);
  addAndMakeVisible(uiScaleLabel);
  uiScaleCombo.addItem("100% (Default)", 100);
  uiScaleCombo.addItem("115%", 115);
  uiScaleCombo.addItem("125% (32\" QHD/4K)", 125);
  uiScaleCombo.addItem("140%", 140);
  uiScaleCombo.addItem("150%", 150);
  uiScaleCombo.addItem("165%", 165);
  uiScaleCombo.addItem("175% (Max)", 175);
  uiScaleCombo.setSelectedId(juce::roundToInt(ThemeManager::getInstance().getUiScale() * 100.0f),
                             juce::dontSendNotification);
  if (uiScaleCombo.getSelectedId() == 0)
    uiScaleCombo.setSelectedId(100, juce::dontSendNotification);
  uiScaleCombo.onChange = [this] {
    const int pct = uiScaleCombo.getSelectedId();
    if (pct > 0)
      ThemeManager::getInstance().setUiScale((float)pct / 100.0f);
  };
  addAndMakeVisible(uiScaleCombo);

  fontSizeLabel.setFont(BoutiqueLookAndFeel::condensedFont(12.0f, 0.08f));
  fontSizeLabel.setJustificationType(juce::Justification::centredLeft);
  addAndMakeVisible(fontSizeLabel);
  fontSizeCombo.addItem("Normal (100%)", 100);
  fontSizeCombo.addItem("Large (+12%)", 112);
  fontSizeCombo.addItem("XL (+22%)", 122);
  fontSizeCombo.addItem("XXL (+35%)", 135);
  fontSizeCombo.addItem("Huge (+50%)", 150);
  fontSizeCombo.addItem("Max (+60%)", 160);
  fontSizeCombo.setSelectedId(juce::roundToInt(ThemeManager::getInstance().getFontScale() * 100.0f),
                              juce::dontSendNotification);
  if (fontSizeCombo.getSelectedId() == 0)
    fontSizeCombo.setSelectedId(100, juce::dontSendNotification);
  fontSizeCombo.onChange = [this] {
    const int pct = fontSizeCombo.getSelectedId();
    if (pct > 0)
      ThemeManager::getInstance().setFontScale((float)pct / 100.0f);
  };
  addAndMakeVisible(fontSizeCombo);

  fontFamilyLabel.setFont(BoutiqueLookAndFeel::condensedFont(12.0f, 0.08f));
  fontFamilyLabel.setJustificationType(juce::Justification::centredLeft);
  addAndMakeVisible(fontFamilyLabel);
  fontFamilyCombo.addItem("Source Sans (Default)", 1);
  fontFamilyCombo.addItem("Segoe UI", 2);
  fontFamilyCombo.addItem("Bahnschrift", 3);
  fontFamilyCombo.addItem("Trebuchet MS", 4);
  fontFamilyCombo.addItem("Georgia", 5);
  fontFamilyCombo.addItem("Consolas", 6);
  {
    const auto fam = ThemeManager::getInstance().getFontFamily();
    int sel = 1;
    if (fam == "Segoe UI") sel = 2;
    else if (fam == "Bahnschrift") sel = 3;
    else if (fam == "Trebuchet MS") sel = 4;
    else if (fam == "Georgia") sel = 5;
    else if (fam == "Consolas") sel = 6;
    fontFamilyCombo.setSelectedId(sel, juce::dontSendNotification);
  }
  fontFamilyCombo.onChange = [this] {
    static const char *const families[] = {"", "Segoe UI", "Bahnschrift",
                                           "Trebuchet MS", "Georgia", "Consolas"};
    const int id = fontFamilyCombo.getSelectedId();
    if (id >= 1 && id <= 6)
      ThemeManager::getInstance().setFontFamily(families[id - 1]);
  };
  addAndMakeVisible(fontFamilyCombo);

  accentLabel.setFont(BoutiqueLookAndFeel::condensedFont(12.0f, 0.08f));
  accentLabel.setJustificationType(juce::Justification::centredLeft);
  addAndMakeVisible(accentLabel);
  {
    static const char *const names[] = {
        "Cyan", "Ice", "Teal", "Sage", "Moss", "Olive", "Brass", "Amber",
        "Clay", "Rose", "Mauve", "Plum", "Periwinkle", "Steel", "Slate",
        "Graphite", "Sand", "Copper", "Coral", "Lilac"};
    static const juce::uint32 swatches[] = {
        0xFF3CC8FF, 0xFF8FD3E8, 0xFF3FA39B, 0xFF8FBF9F, 0xFF6F9B6A,
        0xFF9A9A5B, 0xFFC9B98F, 0xFFFFB020, 0xFFD89A8C, 0xFFC98A96,
        0xFFB08AB8, 0xFF8E6A9E, 0xFF9BA7E8, 0xFF7FA6BF, 0xFF6A7A8A,
        0xFF9A9A9A, 0xFFC9B08A, 0xFFC98A5B, 0xFFE08A7A, 0xFFC0A8D8};
    for (int i = 0; i < 20; ++i)
      accentCombo.addItem(names[i], i + 1);
    const auto cur = ThemeManager::getInstance().getAccentOverride();
    for (int i = 0; i < 20; ++i)
      if (cur == swatches[i])
        accentCombo.setSelectedId(i + 1, juce::dontSendNotification);
  }
  accentCombo.onChange = [this] {
    static const juce::uint32 swatches[] = {
        0xFF3CC8FF, 0xFF8FD3E8, 0xFF3FA39B, 0xFF8FBF9F, 0xFF6F9B6A,
        0xFF9A9A5B, 0xFFC9B98F, 0xFFFFB020, 0xFFD89A8C, 0xFFC98A96,
        0xFFB08AB8, 0xFF8E6A9E, 0xFF9BA7E8, 0xFF7FA6BF, 0xFF6A7A8A,
        0xFF9A9A9A, 0xFFC9B08A, 0xFFC98A5B, 0xFFE08A7A, 0xFFC0A8D8};
    const int id = accentCombo.getSelectedId();
    if (id >= 1 && id <= 20)
      ThemeManager::getInstance().setAccentOverride(swatches[id - 1]);
  };
  addAndMakeVisible(accentCombo);

  textColorLabel.setFont(BoutiqueLookAndFeel::condensedFont(12.0f, 0.08f));
  textColorLabel.setJustificationType(juce::Justification::centredLeft);
  addAndMakeVisible(textColorLabel);
  textColorCombo.addItem("Theme Default", 1);
  textColorCombo.addItem("Crisp White", 2);
  textColorCombo.addItem("Warm Cream", 3);
  textColorCombo.addItem("Stage Amber", 4);
  textColorCombo.addItem("Mint Green", 5);
  textColorCombo.addItem("Ice Blue", 6);
  textColorCombo.addItem("Custom Color...", 7);
  {
    const auto cur = ThemeManager::getInstance().getTextColorOverride();
    int sel = 1;
    if (cur == 0xFFFFFFFFu) sel = 2;
    else if (cur == 0xFFFFF3D6u) sel = 3;
    else if (cur == 0xFFFFB03Bu) sel = 4;
    else if (cur == 0xFF7BF0B8u) sel = 5;
    else if (cur == 0xFF8FD8FFu) sel = 6;
    else if (cur != 0u) sel = 7;
    textColorCombo.setSelectedId(sel, juce::dontSendNotification);
  }
  auto pickCustomTextColor = [this] {
    auto cs = std::make_unique<juce::ColourSelector>(
        juce::ColourSelector::showColourAtTop | juce::ColourSelector::showSliders |
        juce::ColourSelector::showColourspace);
    cs->setSize(300, 320);
    const auto cur = ThemeManager::getInstance().getTextColorOverride();
    cs->setCurrentColour(cur != 0u ? juce::Colour(cur) : ThemeManager::get(Theme::Role::text));
    class TextColourListener : public juce::ChangeListener {
    public:
      void changeListenerCallback(juce::ChangeBroadcaster *src) override {
        if (auto *sel = dynamic_cast<juce::ColourSelector *>(src))
          ThemeManager::getInstance().setTextColorOverride(sel->getCurrentColour().getARGB());
      }
    };
    auto *listener = new TextColourListener();
    cs->addChangeListener(listener);
    struct Holder : public juce::Component {
      std::unique_ptr<juce::ColourSelector> sel;
      std::unique_ptr<TextColourListener> lis;
      Holder(std::unique_ptr<juce::ColourSelector> s, std::unique_ptr<TextColourListener> l)
          : sel(std::move(s)), lis(std::move(l)) {
        addAndMakeVisible(sel.get());
        setSize(sel->getWidth(), sel->getHeight());
      }
      void resized() override { sel->setBounds(getLocalBounds()); }
      ~Holder() override { sel->removeChangeListener(lis.get()); }
    };
    auto holder = std::make_unique<Holder>(std::move(cs), std::unique_ptr<TextColourListener>(listener));
    juce::CallOutBox::launchAsynchronously(std::move(holder), textColorCustomBtn.getScreenBounds(), nullptr);
  };
  textColorCombo.onChange = [this, pickCustomTextColor] {
    const int id = textColorCombo.getSelectedId();
    if (id == 1)      ThemeManager::getInstance().setTextColorOverride(0u);
    else if (id == 2) ThemeManager::getInstance().setTextColorOverride(0xFFFFFFFFu);
    else if (id == 3) ThemeManager::getInstance().setTextColorOverride(0xFFFFF3D6u);
    else if (id == 4) ThemeManager::getInstance().setTextColorOverride(0xFFFFB03Bu);
    else if (id == 5) ThemeManager::getInstance().setTextColorOverride(0xFF7BF0B8u);
    else if (id == 6) ThemeManager::getInstance().setTextColorOverride(0xFF8FD8FFu);
    else if (id == 7) pickCustomTextColor();
  };
  addAndMakeVisible(textColorCombo);
  Fanfare::setButtonRole(textColorCustomBtn, Fanfare::ButtonRole::Standard);
  textColorCustomBtn.setTooltip("Pick a custom UI text color");
  textColorCustomBtn.onClick = pickCustomTextColor;
  addAndMakeVisible(textColorCustomBtn);

  lookAndFeelChanged();

  // ---- Audio & MIDI tab ----
  addSettingButton(audioSettingsBtn, "AUDIO & MIDI SETTINGS");
  Fanfare::setButtonRole(audioSettingsBtn, Fanfare::ButtonRole::Primary);
  audioSettingsBtn.setTooltip("Low-latency audio driver configuration, buffer size & sample rates.");
  audioSettingsBtn.onClick = [this] { clicked(actions.onAudioSettings); };

  addSettingButton(engineTuningBtn, "ENGINE & CPU TUNING");
  engineTuningBtn.setTooltip("CPU core affinity, CPU 0 sheltering, Windows power throttling & parallel DSP processing.");
  engineTuningBtn.onClick = [this] { clicked(actions.onEngineTuning); };

  addSettingButton(scanPluginsBtn, "SCAN FOR PLUGINS");
  Fanfare::setButtonRole(scanPluginsBtn, Fanfare::ButtonRole::Primary);
  scanPluginsBtn.setTooltip("Scans system VST3 directories to register installed instruments & effects.");
  scanPluginsBtn.onClick = [this] { clicked(actions.onScanPlugins); };

  addSettingButton(resetAudioBtn, "RESET AUDIO DRIVER");
  Fanfare::setButtonRole(resetAudioBtn, Fanfare::ButtonRole::Danger);
  resetAudioBtn.setTooltip("Re-initializes audio driver threads and clears sample-rate locks mid-gig.");
  resetAudioBtn.onClick = [this] { clicked(actions.onResetAudio); };

  addSettingButton(stressTestBtn, "RUN STRESS TEST");
  stressTestBtn.setTooltip("Simulates rapid scene switching and max CPU load to guarantee your rig won't crash mid-solo.");
  stressTestBtn.onClick = [this] {
    clicked(actions.onStressTestToggle);
    updateStressTestButtonState();
  };

  confirmOverwriteToggle.setTooltip(
      "Ask for confirmation before overwriting an existing song file with Save (Ctrl+S).");
  confirmOverwriteToggle.setToggleState(
      actions.isConfirmOverwriteOnSave ? actions.isConfirmOverwriteOnSave() : true,
      juce::dontSendNotification);
  confirmOverwriteToggle.onClick = [this] {
    if (actions.onSetConfirmOverwriteOnSave)
      actions.onSetConfirmOverwriteOnSave(confirmOverwriteToggle.getToggleState());
  };
  addAndMakeVisible(confirmOverwriteToggle);

  // ---- MIDI learn & feedback tab ----
  addSettingButton(ccManagerBtn, "MIDI LEARN & CC MAPPINGS...");
  Fanfare::setButtonRole(ccManagerBtn, Fanfare::ButtonRole::Primary);
  ccManagerBtn.setTooltip("Map MIDI CCs to faders, mutes and plugin parameters.");
  ccManagerBtn.onClick = [this] {
    if (actions.onOpenCCManager)
      actions.onOpenCCManager();
  };

  feedbackToggle.setTooltip(
      "Send fader, mute and plugin-parameter CCs back to the MIDI Surface app.");
  feedbackToggle.setToggleState(
      actions.isFeedbackEnabled ? actions.isFeedbackEnabled() : false,
      juce::dontSendNotification);
  feedbackToggle.onClick = [this] {
    if (actions.onSetFeedbackEnabled)
      actions.onSetFeedbackEnabled(feedbackToggle.getToggleState());
    refreshFeedbackDevices();
  };
  addAndMakeVisible(feedbackToggle);

  feedbackDeviceLabel.setFont(BoutiqueLookAndFeel::condensedFont(12.0f, 0.08f));
  feedbackDeviceLabel.setJustificationType(juce::Justification::centredLeft);
  addAndMakeVisible(feedbackDeviceLabel);
  feedbackDeviceCombo.onChange = [this] {
    if (feedbackDeviceCombo.getSelectedId() <= 0)
      return;
    if (actions.getFeedbackDeviceIds && actions.onSetFeedbackDeviceId) {
      auto ids = actions.getFeedbackDeviceIds();
      const int idx = feedbackDeviceCombo.getSelectedId() - 1;
      if (idx >= 0 && idx < ids.size())
        actions.onSetFeedbackDeviceId(ids[idx]);
    }
  };
  addAndMakeVisible(feedbackDeviceCombo);
  refreshFeedbackDevices();

  // ---- Shortcuts tab ----
  shortcutsText.setMultiLine(true);
  shortcutsText.setReadOnly(true);
  shortcutsText.setScrollbarsShown(true);
  shortcutsText.setCaretVisible(false);
  shortcutsText.setPopupMenuEnabled(false);
  shortcutsText.setFont(BoutiqueLookAndFeel::monoFont(12.0f, false));
  shortcutsText.setText(
      "TRANSPORT & SESSION\n"
      "  Ctrl+S            Save preset\n"
      "  Ctrl+Shift+S      Save preset as...\n"
      "  Ctrl+O            Load preset\n"
      "  Ctrl+L            Toggle live mode\n"
      "  F1                User manual\n"
      "\n"
      "CHANNELS\n"
      "  Drag fader        Set level (hold for fine)\n"
      "  Right-click       Channel menu (plugins, routing, colour)\n"
      "  Long-press M      Learn a mute CC\n"
      "  Middle-click      Reset fader to 0 dB\n"
      "\n"
      "CLICK & MONITORING\n"
      "  Click tempo       BPM, time signature, count-in\n"
      "  Shift-click CLICK Count-in options\n"
      "  PANIC             All notes off, silence everything\n",
      juce::dontSendNotification);
  addAndMakeVisible(shortcutsText);

  // ---- Routing tab ----
  addSettingButton(busRoutingBtn, "FOH / IEM BUS ROUTING");
  busRoutingBtn.setTooltip("Configure FOH (Front of House) and IEM (In-Ear Monitor) output channel offsets.");
  busRoutingBtn.onClick = [this] { clicked(actions.onBusRouting); };

  addSettingButton(wiringBtn, "WIRING (PATCH BAY)");
  wiringBtn.setTooltip("Drag cables to re-patch inputs, channels and outputs.");
  wiringBtn.onClick = [this] {
    if (actions.onOpenWiring)
      actions.onOpenWiring();
  };

  addSettingButton(aboutBtn, "ABOUT SURFACE (v" OPENRIG_VERSION_STRING ")");
  aboutBtn.setTooltip("Surface Stage Engine philosophy, version & stage credits.");
  aboutBtn.onClick = [this] { clicked(actions.onAbout); };

  closeBtn.setButtonText("CLOSE");
  Fanfare::setButtonRole(closeBtn, Fanfare::ButtonRole::Subtle);
  closeBtn.onClick = [this] {
    if (actions.onClose)
      actions.onClose();
  };
  addAndMakeVisible(closeBtn);

  Fanfare::styleHelpButton(helpBtn, "#settings", "Open the Configuration & Settings section of the User's Manual");
  addAndMakeVisible(helpBtn);

  refreshInfo();
  updateStressTestButtonState();
  setSize(460, 676);
  selectTab(0);
}

void ConfigModalOverlay::updateStressTestButtonState() {
  const bool running = (actions.isStressTestActive && actions.isStressTestActive());
  stressTestBtn.setToggleState(running, juce::dontSendNotification);
  if (running) {
    stressTestBtn.setButtonText("STOP STRESS TEST");
    Fanfare::setButtonRole(stressTestBtn, Fanfare::ButtonRole::Mute);
  } else {
    stressTestBtn.setButtonText("RUN STRESS TEST");
    Fanfare::setButtonRole(stressTestBtn, Fanfare::ButtonRole::Standard);
  }
}

void ConfigModalOverlay::refreshInfo() {
  if (actions.getInfo)
    infoLabel.setText(actions.getInfo(), juce::dontSendNotification);
}

void ConfigModalOverlay::refreshFeedbackDevices() {
  const int keepId = feedbackDeviceCombo.getSelectedId();
  feedbackDeviceCombo.clear(juce::dontSendNotification);
  if (!actions.getFeedbackDeviceNames)
    return;
  auto names = actions.getFeedbackDeviceNames();
  for (int i = 0; i < names.size(); ++i)
    feedbackDeviceCombo.addItem(names[i], i + 1);

  const bool enabled = actions.isFeedbackEnabled && actions.isFeedbackEnabled();
  int sel = 0;
  if (enabled && actions.getFeedbackDeviceId && actions.getFeedbackDeviceIds) {
    const auto id = actions.getFeedbackDeviceId();
    auto ids = actions.getFeedbackDeviceIds();
    for (int i = 0; i < ids.size(); ++i)
      if (ids[i] == id)
        sel = i + 1;
  }
  if (sel == 0 && keepId > 0 && keepId <= names.size())
    sel = keepId;
  feedbackDeviceCombo.setSelectedId(sel, juce::dontSendNotification);
  feedbackDeviceCombo.setEnabled(enabled);
}

void ConfigModalOverlay::paint(juce::Graphics &g) {
  Fanfare::ModalFrame::paintOverlayScrimAndPanel(
      g, getLocalBounds(), getLocalBounds(), "SETTINGS", 38);

  if (!infoLabel.getBounds().isEmpty() && activeTab == 0) {
    Fanfare::ModalFrame::paintRecessedWell(g, infoLabel.getBounds().toFloat().expanded(2.0f, 1.0f), 2.5f);
  }

  // Accent underline beneath the active tab.
  if (tabButtons[0].getWidth() > 0) {
    const auto &t = ThemeManager::getInstance().active();
    const auto r = tabButtons[activeTab].getBounds();
    g.setColour(t.accent);
    g.fillRect(r.getX() + 6, r.getBottom() - 2, r.getWidth() - 12, 2);
    g.setColour(t.hairline);
    g.fillRect(r.getX(), r.getBottom(), r.getWidth(), 1);
  }
}

void ConfigModalOverlay::resized() {
  auto full = getLocalBounds();
  auto top = full.removeFromTop(38).reduced(10, 6);
  closeBtn.setBounds(top.removeFromRight(52));
  top.removeFromRight(4);
  helpBtn.setBounds(top.removeFromRight(68));

  auto area = full.reduced(14, 10);
  auto tabRow = area.removeFromTop(30);
  const int tabW = tabRow.getWidth() / kNumTabs;
  for (int i = 0; i < kNumTabs; ++i) {
    auto r = tabRow.removeFromLeft(i == kNumTabs - 1 ? tabRow.getWidth() : tabW);
    tabButtons[i].setBounds(r.reduced(2, 0));
  }
  area.removeFromTop(12);
  layoutTab(activeTab, area);
}

void ConfigModalOverlay::layoutTab(int index, juce::Rectangle<int> area) {
  if (index == 0) {
    // Audio & MIDI
    infoLabel.setBounds(area.removeFromTop(62).reduced(6, 2));
    area.removeFromTop(8);
    const int rowH = 34;
    audioSettingsBtn.setBounds(area.removeFromTop(rowH).reduced(0, 2));
    engineTuningBtn.setBounds(area.removeFromTop(rowH).reduced(0, 2));
    scanPluginsBtn.setBounds(area.removeFromTop(rowH).reduced(0, 2));
    resetAudioBtn.setBounds(area.removeFromTop(rowH).reduced(0, 2));
    stressTestBtn.setBounds(area.removeFromTop(rowH).reduced(0, 2));
    area.removeFromTop(4);
    confirmOverwriteToggle.setBounds(area.removeFromTop(26));
  } else if (index == 1) {
    // Appearance
    auto themeRow = area.removeFromTop(26);
    themeLabel.setBounds(themeRow.removeFromLeft(84));
    themeCombo.setBounds(themeRow);
    area.removeFromTop(6);

    auto scaleRow = area.removeFromTop(26);
    uiScaleLabel.setBounds(scaleRow.removeFromLeft(84));
    uiScaleCombo.setBounds(scaleRow);
    area.removeFromTop(6);

    auto fontRow = area.removeFromTop(26);
    fontSizeLabel.setBounds(fontRow.removeFromLeft(84));
    fontSizeCombo.setBounds(fontRow);
    area.removeFromTop(6);

    auto familyRow = area.removeFromTop(26);
    fontFamilyLabel.setBounds(familyRow.removeFromLeft(84));
    fontFamilyCombo.setBounds(familyRow);
    area.removeFromTop(6);

    auto accentRow = area.removeFromTop(26);
    accentLabel.setBounds(accentRow.removeFromLeft(84));
    accentCombo.setBounds(accentRow);
    area.removeFromTop(6);

    auto colRow = area.removeFromTop(26);
    textColorLabel.setBounds(colRow.removeFromLeft(84));
    textColorCustomBtn.setBounds(colRow.removeFromRight(30));
    colRow.removeFromRight(4);
    textColorCombo.setBounds(colRow);
  } else if (index == 2) {
    // MIDI learn & feedback
    ccManagerBtn.setBounds(area.removeFromTop(34).reduced(0, 2));
    area.removeFromTop(10);
    feedbackToggle.setBounds(area.removeFromTop(28));
    area.removeFromTop(6);
    auto devRow = area.removeFromTop(26);
    feedbackDeviceLabel.setBounds(devRow.removeFromLeft(120));
    feedbackDeviceCombo.setBounds(devRow);
  } else if (index == 3) {
    // Shortcuts
    shortcutsText.setBounds(area);
  } else {
    // Routing
    const int rowH = 34;
    busRoutingBtn.setBounds(area.removeFromTop(rowH).reduced(0, 2));
    wiringBtn.setBounds(area.removeFromTop(rowH).reduced(0, 2));
    area.removeFromTop(10);
    aboutBtn.setBounds(area.removeFromTop(rowH).reduced(0, 2));
    area.removeFromTop(4);
  }
}

void ConfigModalOverlay::selectTab(int index) {
  activeTab = juce::jlimit(0, kNumTabs - 1, index);
  for (int i = 0; i < kNumTabs; ++i) {
    const bool on = (i == activeTab);
    Fanfare::setButtonRole(tabButtons[i],
                           on ? Fanfare::ButtonRole::Primary
                              : Fanfare::ButtonRole::Subtle);
    tabButtons[i].setToggleState(on, juce::dontSendNotification);
  }
  updateTabVisibility();
  resized();
  repaint();
}

void ConfigModalOverlay::updateTabVisibility() {
  const int a = activeTab;

  const bool appearance = (a == 1);
  themeLabel.setVisible(appearance);
  themeCombo.setVisible(appearance);
  uiScaleLabel.setVisible(appearance);
  uiScaleCombo.setVisible(appearance);
  fontSizeLabel.setVisible(appearance);
  fontSizeCombo.setVisible(appearance);
  fontFamilyLabel.setVisible(appearance);
  fontFamilyCombo.setVisible(appearance);
  accentLabel.setVisible(appearance);
  accentCombo.setVisible(appearance);
  textColorLabel.setVisible(appearance);
  textColorCombo.setVisible(appearance);
  textColorCustomBtn.setVisible(appearance);

  const bool audio = (a == 0);
  infoLabel.setVisible(audio);
  audioSettingsBtn.setVisible(audio);
  engineTuningBtn.setVisible(audio);
  scanPluginsBtn.setVisible(audio);
  resetAudioBtn.setVisible(audio);
  stressTestBtn.setVisible(audio);
  confirmOverwriteToggle.setVisible(audio);

  const bool midi = (a == 2);
  ccManagerBtn.setVisible(midi);
  feedbackToggle.setVisible(midi);
  feedbackDeviceLabel.setVisible(midi);
  feedbackDeviceCombo.setVisible(midi);

  shortcutsText.setVisible(a == 3);

  const bool routing = (a == 4);
  busRoutingBtn.setVisible(routing);
  wiringBtn.setVisible(routing);
  aboutBtn.setVisible(routing);
}

void ConfigModalOverlay::addSettingButton(juce::TextButton &b, const juce::String &text) {
  b.setButtonText(text);
  Fanfare::setButtonRole(b, Fanfare::ButtonRole::Standard);
  addAndMakeVisible(b);
}

void ConfigModalOverlay::lookAndFeelChanged() {
  const auto &t = ThemeManager::getInstance().active();
  infoLabel.setColour(juce::Label::textColourId, t.dark ? t.textDim : t.text);
  themeLabel.setColour(juce::Label::textColourId, t.engrave);
  uiScaleLabel.setColour(juce::Label::textColourId, t.engrave);
  fontSizeLabel.setColour(juce::Label::textColourId, t.engrave);
  fontFamilyLabel.setColour(juce::Label::textColourId, t.engrave);
  accentLabel.setColour(juce::Label::textColourId, t.engrave);
  textColorLabel.setColour(juce::Label::textColourId, t.engrave);
  feedbackDeviceLabel.setColour(juce::Label::textColourId, t.engrave);
  shortcutsText.setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
  shortcutsText.setColour(juce::TextEditor::textColourId, t.text);
  shortcutsText.setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
  shortcutsText.setColour(juce::TextEditor::focusedOutlineColourId, juce::Colours::transparentBlack);
}

void ConfigModalOverlay::clicked(std::function<void()> &cb) {
  if (cb)
    cb();
  refreshInfo();
}
