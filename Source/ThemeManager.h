#pragma once

#include <JuceHeader.h>
#include "Theme.h"

// ThemeManager.h - singleton owning the active Front Panel theme.

class ThemeManager : public juce::ChangeBroadcaster {
public:
    static ThemeManager& getInstance() {
        static ThemeManager instance;
        return instance;
    }

    const Theme& active() const { return effectiveTheme; }

    static juce::Colour get(Theme::Role r) { return getInstance().active().get(r); }
    static bool isStudio() { return getInstance().active().isStudio(); }

    int getCurrentIndex() const { return currentIndex; }
    juce::String getCurrentId() const { return baseTheme().id; }
    float getUiScale() const { return uiScale; }
    float getFontScale() const { return fontScale; }
    // Empty = the bundled Source Sans face. Any other name is a system font.
    juce::String getFontFamily() const { return fontFamily; }
    juce::uint32 getTextColorOverride() const { return textColorArgb; }
    juce::StringArray getThemeNames() const {
        juce::StringArray names;
        for (const auto& t : Theme::all())
            names.add(t.name);
        return names;
    }
    bool isFlat() const { return active().flat; }

    void setCurrentByIndex(int idx) {
        idx = juce::jlimit(0, (int)Theme::all().size() - 1, idx);
        if (idx == currentIndex)
            return;
        currentIndex = idx;
        rebuildEffectiveTheme();
        saveToSettings();
        sendChangeMessage();
    }

    void setUiScale(float scale) {
        scale = juce::jlimit(0.85f, 1.75f, scale);
        if (std::abs(scale - uiScale) < 0.005f)
            return;
        uiScale = scale;
        applyGlobalUiScale();
        saveToSettings();
        sendChangeMessage();
    }

    void setFontScale(float scale) {
        scale = juce::jlimit(0.90f, 1.60f, scale);
        if (std::abs(scale - fontScale) < 0.005f)
            return;
        fontScale = scale;
        saveToSettings();
        sendChangeMessage();
    }

    void setFontFamily(const juce::String& family) {
        if (family == fontFamily)
            return;
        fontFamily = family;
        saveToSettings();
        sendChangeMessage();
    }

    void setTextColorOverride(juce::uint32 argb) {
        if (argb == textColorArgb)
            return;
        textColorArgb = argb;
        rebuildEffectiveTheme();
        saveToSettings();
        sendChangeMessage();
    }

    // One user-chosen accent, applied on top of whichever palette is active.
    // 0 = use the palette's own accent.
    juce::uint32 getAccentOverride() const { return accentArgb; }

    void setAccentOverride(juce::uint32 argb) {
        if (argb == accentArgb)
            return;
        accentArgb = argb;
        rebuildEffectiveTheme();
        saveToSettings();
        sendChangeMessage();
    }

    void setCurrentById(const juce::String& rawId) {
        juce::String id = Theme::normalizeThemeId(rawId);
        if (Theme::findById(id) != nullptr) {
            for (size_t i = 0; i < Theme::all().size(); ++i) {
                if (Theme::all()[i].id == id) {
                    setCurrentByIndex((int)i);
                    return;
                }
            }
        }
    }

    void loadFromSettings() {
        auto f = settingsFile();
        if (!f.existsAsFile()) {
            auto leg = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                           .getChildFile("OpenRig/settings/theme.json");
            if (leg.existsAsFile())
                f = leg;
        }
        if (f.existsAsFile()) {
            auto parsed = juce::JSON::parse(f);
            if (auto* obj = parsed.getDynamicObject()) {
                const bool studioIntroduced = static_cast<bool>(obj->getProperty("studioIntroduced"));
                const juce::String rawId = obj->getProperty("themeId").toString().trim();
                const juce::String normId = Theme::normalizeThemeId(rawId);

                if (obj->hasProperty("uiScale"))
                    uiScale = juce::jlimit(0.85f, 1.75f, (float)obj->getProperty("uiScale"));
                if (obj->hasProperty("fontScale"))
                    fontScale = juce::jlimit(0.90f, 1.60f, (float)obj->getProperty("fontScale"));
                if (obj->hasProperty("fontFamily"))
                    fontFamily = obj->getProperty("fontFamily").toString();
                if (obj->hasProperty("textColorHex")) {
                    const auto hex = obj->getProperty("textColorHex").toString().trim();
                    textColorArgb = hex.isNotEmpty() ? (juce::uint32)hex.getHexValue32() : 0u;
                }
                if (obj->hasProperty("accentHex")) {
                    const auto hex = obj->getProperty("accentHex").toString().trim();
                    accentArgb = hex.isNotEmpty() ? (juce::uint32)hex.getHexValue32() : 0u;
                }

                // Honour any valid saved themeId; only fall back to Studio (index 0)
                // when no valid themeId is present. Persist normalized/migrated state once.
                for (size_t i = 0; i < Theme::all().size(); ++i) {
                    if (Theme::all()[i].id == normId) {
                        currentIndex = (int)i;
                        rebuildEffectiveTheme();
                        applyGlobalUiScale();
                        if (!studioIntroduced || normId != rawId)
                            saveToSettings();
                        return;
                    }
                }

                if (!studioIntroduced) {
                    currentIndex = 0; // Studio
                    rebuildEffectiveTheme();
                    applyGlobalUiScale();
                    saveToSettings();
                    return;
                }
            }
        }
        currentIndex = 0; // Studio
        rebuildEffectiveTheme();
        applyGlobalUiScale();
    }

    void saveToSettings() {
        auto f = settingsFile();
        f.getParentDirectory().createDirectory();
        juce::DynamicObject::Ptr obj = new juce::DynamicObject();
        obj->setProperty("themeId", getCurrentId());
        obj->setProperty("studioIntroduced", true);
        obj->setProperty("uiScale", uiScale);
        obj->setProperty("fontScale", fontScale);
        if (fontFamily.isNotEmpty())
            obj->setProperty("fontFamily", fontFamily);
        if (textColorArgb != 0u)
            obj->setProperty("textColorHex", juce::String::toHexString((int)textColorArgb).paddedLeft('0', 8));
        if (accentArgb != 0u)
            obj->setProperty("accentHex", juce::String::toHexString((int)accentArgb).paddedLeft('0', 8));
        juce::TemporaryFile tmp(f);
        if (tmp.getFile().replaceWithText(juce::JSON::toString(juce::var(obj.get()))))
            tmp.overwriteTargetFileWithTemporary();
    }

private:
    ThemeManager() { rebuildEffectiveTheme(); }

    const Theme& baseTheme() const {
        return Theme::all()[juce::jlimit(0, (int)Theme::all().size() - 1, currentIndex)];
    }

    void rebuildEffectiveTheme() {
        effectiveTheme = baseTheme();
        if (textColorArgb != 0u) {
            const juce::Colour c(textColorArgb);
            effectiveTheme.text = c;
            effectiveTheme.textDim = c.interpolatedWith(effectiveTheme.panel, 0.30f);
            effectiveTheme.textFaint = c.interpolatedWith(effectiveTheme.panel, 0.56f);
            effectiveTheme.engrave = effectiveTheme.textDim;
        }
        if (accentArgb != 0u) {
            const juce::Colour a(accentArgb);
            effectiveTheme.accent = a;
            effectiveTheme.accentDim = a.interpolatedWith(effectiveTheme.background, 0.45f);
            effectiveTheme.active = a;
            effectiveTheme.midiCC = a;
            effectiveTheme.midiArm = a;
            effectiveTheme.catKeyboard = a;
        }
    }

    void applyGlobalUiScale() const {
        if (juce::JUCEApplicationBase::getInstance() != nullptr) {
            if (auto* mm = juce::MessageManager::getInstanceWithoutCreating()) {
                if (mm->isThisTheMessageThread())
                    juce::Desktop::getInstance().setGlobalScaleFactor(uiScale);
            }
        }
    }

    static juce::File settingsFile() {
        return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
            .getChildFile("Surface/settings/theme.json");
    }

    int currentIndex = 0;
    float uiScale = 1.0f;
    float fontScale = 1.0f;
    juce::String fontFamily;
    juce::uint32 textColorArgb = 0u;
    juce::uint32 accentArgb = 0u;
    Theme effectiveTheme = Theme::all()[0];

public:
    ThemeManager(const ThemeManager&) = delete;
    ThemeManager& operator=(const ThemeManager&) = delete;
};
