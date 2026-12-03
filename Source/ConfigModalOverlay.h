#pragma once

#include <JuceHeader.h>
#include <functional>

class ConfigModalOverlay : public juce::Component {
public:
  struct Actions {
    std::function<void()> onAudioSettings;
    std::function<void()> onEngineTuning;
    std::function<void()> onScanPlugins;
    std::function<void()> onBusRouting;
    std::function<void()> onResetAudio;
    std::function<void()> onAbout;
    std::function<void()> onClose;
    std::function<juce::String()> getInfo;
    std::function<void()> onStressTestToggle;
    std::function<bool()> isStressTestActive;
    std::function<bool()> isConfirmOverwriteOnSave;
    std::function<void(bool)> onSetConfirmOverwriteOnSave;

    // MIDI learn & feedback tab
    std::function<void()> onOpenCCManager;
    std::function<bool()> isFeedbackEnabled;
    std::function<void(bool)> onSetFeedbackEnabled;
    std::function<juce::StringArray()> getFeedbackDeviceNames;
    std::function<juce::StringArray()> getFeedbackDeviceIds;
    std::function<juce::String()> getFeedbackDeviceId;
    std::function<void(const juce::String &)> onSetFeedbackDeviceId;

    // Routing tab
    std::function<void()> onOpenWiring;
  };

  explicit ConfigModalOverlay(Actions a);
  void refreshInfo();
  void updateStressTestButtonState();
  void paint(juce::Graphics &g) override;
  void resized() override;
  void lookAndFeelChanged() override;

private:
  void addSettingButton(juce::TextButton &b, const juce::String &text);
  void clicked(std::function<void()> &cb);
  void selectTab(int index);
  void updateTabVisibility();
  void layoutTab(int index, juce::Rectangle<int> area);
  void refreshFeedbackDevices();

  Actions actions;
  juce::Label titleLabel;
  juce::Label infoLabel;

  // Tab bar
  static constexpr int kNumTabs = 5;
  juce::TextButton tabButtons[kNumTabs];
  int activeTab = 0;

  // Appearance tab
  juce::Label themeLabel{"themeLabel", "THEME"};
  juce::ComboBox themeCombo;
  juce::Label uiScaleLabel{"uiScaleLabel", "UI SCALE"};
  juce::ComboBox uiScaleCombo;
  juce::Label fontSizeLabel{"fontSizeLabel", "TEXT SIZE"};
  juce::ComboBox fontSizeCombo;
  juce::Label fontFamilyLabel{"fontFamilyLabel", "FONT"};
  juce::ComboBox fontFamilyCombo;
  juce::Label accentLabel{"accentLabel", "ACCENT"};
  juce::ComboBox accentCombo;
  juce::Label textColorLabel{"textColorLabel", "TEXT COLOR"};
  juce::ComboBox textColorCombo;
  juce::TextButton textColorCustomBtn{"..."};

  // Audio & MIDI tab
  juce::TextButton audioSettingsBtn, engineTuningBtn, scanPluginsBtn, busRoutingBtn,
      resetAudioBtn, aboutBtn, stressTestBtn;
  juce::ToggleButton confirmOverwriteToggle{"CONFIRM OVERWRITE ON SAVE"};

  // MIDI learn & feedback tab
  juce::TextButton ccManagerBtn{"MIDI LEARN & CC MAPPINGS..."};
  juce::ToggleButton feedbackToggle{"SEND CC FEEDBACK TO MIDI SURFACE"};
  juce::Label feedbackDeviceLabel{"feedbackDeviceLabel", "FEEDBACK OUTPUT"};
  juce::ComboBox feedbackDeviceCombo;

  // Shortcuts tab
  juce::TextEditor shortcutsText;

  // Routing tab
  juce::TextButton wiringBtn{"WIRING (PATCH BAY)..."};

  juce::TextButton closeBtn{"X"};
  juce::TextButton helpBtn{"Help"};

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ConfigModalOverlay)
};
