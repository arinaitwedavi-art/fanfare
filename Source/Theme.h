#pragma once

#include <JuceHeader.h>
#include <vector>

// Theme.h - role-based color system (7 themes):
//
//   - Studio (default) + Studio Scarlett / Sapphire / Emerald / Violet:
//     Nota-style flat neutral greys or subtle tinted studio surfaces with a
//     single hardware accent, FOH green / IEM blue. Rendered flat by BoutiqueLookAndFeel.
//
// Shared source of truth with the Tablet HUD (`Source/Web/static/style.css`):
//   - Front Panel Dark: charcoal metal (#1B1F22), hairline borders, engraved
//     labels, single teal decorative accent (#3FD0C9), gold FOH (#D9A441),
//     cyan IEM (#53B9D6), guarded red PANIC (#D63B32).
//   - Front Panel Bright: warm paper (#ECEBE5) + deep teal (#0E7C6B) for
//     high-legibility sunlit outdoor stages.

struct Theme {
    juce::String id;
    juce::String name;
    bool flat = true;
    bool dark = true;

    // ===== CORE SURFACES =====
    juce::Colour background;     // app canvas (#131619 dark / #DDDAD2 bright)
    juce::Colour panel;          // main rack panel face (#1B1F22 / #ECEBE5)
    juce::Colour panelAlt;       // alternating / raised panel (#23282D / #E3E1DA)
    juce::Colour raised;         // active/raised plate (#2A3036 / #F7F6F2)
    juce::Colour border;         // standard hairline border
    juce::Colour borderStrong;   // emphasized hairline border

    // ===== TEXT =====
    juce::Colour text;
    juce::Colour textDim;
    juce::Colour textFaint;
    juce::Colour textOnAccent;

    // ===== ACCENT + DUAL BUS =====
    juce::Colour accent;         // panel teal - the single decorative accent
    juce::Colour accentDim;
    juce::Colour foh;            // FOH bus = hardware gold
    juce::Colour iem;            // IEM bus = hardware cyan

    // ===== STATUS =====
    juce::Colour ok;             // sage green (assigned / healthy)
    juce::Colour warn;           // brass amber (caution / preloading)
    juce::Colour danger;         // brick red (mute / error)
    juce::Colour panic;          // guarded PANIC red cap
    juce::Colour active;         // active highlight
    juce::Colour bypassed;       // bypassed / unlit LED segment

    // ===== METERS =====
    juce::Colour meterLow;
    juce::Colour meterMid;
    juce::Colour meterPeak;

    // ===== SLOT CATEGORIES (3px top stage-tape stripes) =====
    juce::Colour catMonitor;
    juce::Colour catKeyboard;
    juce::Colour catAccordion;
    juce::Colour catReturn;
    juce::Colour catDefault;

    // ===== MIDI MONITOR =====
    juce::Colour midiNote;
    juce::Colour midiCC;
    juce::Colour midiPC;
    juce::Colour midiArm;
    juce::Colour midiOther;

    // ===== MISC / HARDWARE RENDERING =====
    juce::Colour scrim;
    juce::Colour knobFace;
    juce::Colour trackGroove;
    juce::Colour knobThumb;

    // ===== FRONT PANEL HARDWARE ROLES =====
    juce::Colour canvas;
    juce::Colour sunken;         // recessed LCD / meter / slot well
    juce::Colour hairline;       // crisp 1px panel seam
    juce::Colour hairlineStrong;
    juce::Colour engrave;        // silk-screened uppercase panel labels
    juce::Colour faceTop;        // hardware switch top gradient
    juce::Colour faceBot;        // hardware switch bottom gradient
    juce::Colour pressTop;       // pressed switch top gradient
    juce::Colour pressBot;       // pressed switch bottom gradient
    juce::Colour bevelHi;        // 1px top bevel highlight
    juce::Colour vuFace;         // cream analog VU faceplate
    juce::Colour faderCapFoh;
    juce::Colour faderCapIem;
    juce::Colour helpFaceTop;    // warm amber help cap top
    juce::Colour helpFaceBot;    // warm amber help cap bottom
    juce::Colour helpText;       // dark engraved ink on help cap

    enum class Role {
        background, panel, panelAlt, raised, border, borderStrong,
        text, textDim, textFaint, textOnAccent,
        accent, accentDim, foh, iem,
        ok, warn, danger, panic, active, bypassed,
        meterLow, meterMid, meterPeak,
        catMonitor, catKeyboard, catAccordion, catReturn, catDefault,
        midiNote, midiCC, midiPC, midiArm, midiOther,
        scrim, knobFace, trackGroove, knobThumb,
        canvas, sunken, hairline, hairlineStrong, engrave,
        faceTop, faceBot, pressTop, pressBot, bevelHi,
        vuFace, faderCapFoh, faderCapIem,
        helpFaceTop, helpFaceBot, helpText
    };

    juce::Colour get(Role r) const {
        switch (r) {
            case Role::background:      return background;
            case Role::panel:           return panel;
            case Role::panelAlt:        return panelAlt;
            case Role::raised:          return raised;
            case Role::border:          return border;
            case Role::borderStrong:    return borderStrong;
            case Role::text:            return text;
            case Role::textDim:         return textDim;
            case Role::textFaint:       return textFaint;
            case Role::textOnAccent:    return textOnAccent;
            case Role::accent:          return accent;
            case Role::accentDim:       return accentDim;
            case Role::foh:             return foh;
            case Role::iem:             return iem;
            case Role::ok:              return ok;
            case Role::warn:            return warn;
            case Role::danger:          return danger;
            case Role::panic:           return panic;
            case Role::active:          return active;
            case Role::bypassed:        return bypassed;
            case Role::meterLow:        return meterLow;
            case Role::meterMid:        return meterMid;
            case Role::meterPeak:       return meterPeak;
            case Role::catMonitor:      return catMonitor;
            case Role::catKeyboard:     return catKeyboard;
            case Role::catAccordion:    return catAccordion;
            case Role::catReturn:       return catReturn;
            case Role::catDefault:      return catDefault;
            case Role::midiNote:        return midiNote;
            case Role::midiCC:          return midiCC;
            case Role::midiPC:          return midiPC;
            case Role::midiArm:         return midiArm;
            case Role::midiOther:       return midiOther;
            case Role::scrim:           return scrim;
            case Role::knobFace:        return knobFace;
            case Role::trackGroove:     return trackGroove;
            case Role::knobThumb:       return knobThumb;
            case Role::canvas:          return canvas;
            case Role::sunken:          return sunken;
            case Role::hairline:        return hairline;
            case Role::hairlineStrong:  return hairlineStrong;
            case Role::engrave:         return engrave;
            case Role::faceTop:         return faceTop;
            case Role::faceBot:         return faceBot;
            case Role::pressTop:        return pressTop;
            case Role::pressBot:        return pressBot;
            case Role::bevelHi:         return bevelHi;
            case Role::vuFace:          return vuFace;
            case Role::faderCapFoh:     return faderCapFoh;
            case Role::faderCapIem:     return faderCapIem;
            case Role::helpFaceTop:     return helpFaceTop;
            case Role::helpFaceBot:     return helpFaceBot;
            case Role::helpText:        return helpText;
        }
        return juce::Colours::magenta;
    }

    // Studio style = Nota-like flat rendering: no bevels/gradients/engraving,
    // sentence-case labels, 1px hairlines, single orange accent. The Front
    // Panel themes keep the hardware look. BoutiqueLookAndFeel branches on this.
    // Every Surface theme uses the flat, hairline rendering path. Kept as a
    // named helper because the look-and-feel branches on it in many places.
    bool isStudio() const { return flat; }

    // Builds one Surface theme from a background, an accent and two bus
    // colours. Everything else is derived, so every palette stays consistent
    // and nothing is a raw primary.
    static Theme makeSurface(const juce::String& id, const juce::String& name,
                             juce::Colour bg, juce::Colour accent,
                             juce::Colour foh, juce::Colour iem, bool dark) {
        Theme t;
        t.id = id;
        t.name = name;
        t.flat = true;
        t.dark = dark;

        const juce::Colour ink = dark ? juce::Colour(0xFFF5F5F5)
                                      : juce::Colour(0xFF17181A);
        const juce::Colour lift = dark ? juce::Colours::white
                                       : juce::Colours::black;

        t.background   = bg;
        t.canvas       = bg;
        t.panel        = bg.interpolatedWith(lift, 0.030f);
        t.panelAlt     = bg.interpolatedWith(lift, 0.055f);
        t.raised       = bg.interpolatedWith(lift, 0.095f);
        t.border       = bg.interpolatedWith(lift, 0.150f);
        t.borderStrong = bg.interpolatedWith(lift, 0.260f);

        t.text         = ink;
        t.textDim      = ink.interpolatedWith(bg, 0.42f);
        t.textFaint    = ink.interpolatedWith(bg, 0.64f);
        t.textOnAccent = dark ? juce::Colour(0xFF0B0B0B)
                              : juce::Colour(0xFFFFFFFF);

        t.accent    = accent;
        t.accentDim = accent.interpolatedWith(bg, 0.48f);
        t.foh       = foh;
        t.iem       = iem;

        t.ok       = juce::Colour(0xFF7FB98A);
        t.warn     = juce::Colour(0xFFD9A05B);
        t.danger   = juce::Colour(0xFFD96A63);
        t.panic    = juce::Colour(0xFFC94A44);
        t.active   = accent;
        t.bypassed = bg.interpolatedWith(lift, 0.075f);

        t.meterLow  = foh;
        t.meterMid  = juce::Colour(0xFFD9A05B);
        t.meterPeak = juce::Colour(0xFFD96A63);

        t.catMonitor   = ink.interpolatedWith(bg, 0.48f);
        t.catKeyboard  = accent;
        t.catAccordion = iem;
        t.catReturn    = ink.interpolatedWith(bg, 0.58f);
        t.catDefault   = bg.interpolatedWith(lift, 0.130f);

        t.midiNote  = juce::Colour(0xFF7FB98A);
        t.midiCC    = accent;
        t.midiPC    = iem;
        t.midiArm   = accent;
        t.midiOther = t.textDim;

        t.scrim = juce::Colour(0xE6000000);

        t.knobFace    = bg.interpolatedWith(lift, 0.070f);
        t.trackGroove = dark ? bg.interpolatedWith(juce::Colours::black, 0.55f)
                             : bg.interpolatedWith(juce::Colours::black, 0.10f);
        t.knobThumb   = ink;

        t.sunken = dark ? bg.interpolatedWith(juce::Colours::black, 0.40f)
                        : bg.interpolatedWith(juce::Colours::black, 0.045f);
        t.hairline       = ink.withAlpha(0.13f);
        t.hairlineStrong = ink.withAlpha(0.24f);
        t.engrave        = ink.interpolatedWith(bg, 0.36f);

        t.faceTop = t.raised;
        t.faceBot = t.raised;
        t.pressTop = t.panel;
        t.pressBot = t.panel;
        t.bevelHi = juce::Colour(0x00FFFFFF);

        t.vuFace = dark ? juce::Colour(0xFFF3EFE6) : juce::Colour(0xFFFFFFFF);

        t.faderCapFoh = foh;
        t.faderCapIem = iem;

        t.helpFaceTop = t.raised;
        t.helpFaceBot = t.raised;
        t.helpText = ink;
        return t;
    }

    static const std::vector<Theme>& all() {
        static const std::vector<Theme> themes = {
            // 1. Surface Black - the icon palette: black, cyan, amber.
            makeSurface("studio", "Surface Black",
                        juce::Colour(0xFF000000), juce::Colour(0xFF3CC8FF),
                        juce::Colour(0xFF3CC8FF), juce::Colour(0xFFFFB020), true),
            // 2. Ember - warm charcoal, terracotta, dusty blue.
            makeSurface("ember", "Ember",
                        juce::Colour(0xFF14100E), juce::Colour(0xFFE08A5B),
                        juce::Colour(0xFFD9A05B), juce::Colour(0xFF8FA9C9), true),
            // 3. Moss - green-black, sage, slate blue.
            makeSurface("moss", "Moss",
                        juce::Colour(0xFF0E1210), juce::Colour(0xFF8FBF9F),
                        juce::Colour(0xFF8FBF9F), juce::Colour(0xFF7FA6BF), true),
            // 4. Dusk - blue-black, periwinkle, mauve.
            makeSurface("dusk", "Dusk",
                        juce::Colour(0xFF0E1016), juce::Colour(0xFF9BA7E8),
                        juce::Colour(0xFF9BA7E8), juce::Colour(0xFFC9A7D9), true),
            // 5. Clay - brown-black, clay rose, cool grey.
            makeSurface("clay", "Clay",
                        juce::Colour(0xFF141110), juce::Colour(0xFFD89A8C),
                        juce::Colour(0xFFD89A8C), juce::Colour(0xFFA9B8C9), true),
            // 6. Steel - cool charcoal, steel blue, brass.
            makeSurface("steel", "Steel",
                        juce::Colour(0xFF0F1214), juce::Colour(0xFF7FA6BF),
                        juce::Colour(0xFF7FA6BF), juce::Colour(0xFFC9B98F), true),
            // 7. Plum - aubergine-black, muted mauve, sage.
            makeSurface("plum", "Plum",
                        juce::Colour(0xFF120E14), juce::Colour(0xFFB08AB8),
                        juce::Colour(0xFFB08AB8), juce::Colour(0xFF8FBFA9), true),
            // 8. Ink - near-black, brass, dusty blue.
            makeSurface("ink", "Ink",
                        juce::Colour(0xFF08090B), juce::Colour(0xFFC9B98F),
                        juce::Colour(0xFFC9B98F), juce::Colour(0xFF8FA9C9), true),
            // 9. Paper - warm paper, deep teal, plum.
            makeSurface("paper", "Paper",
                        juce::Colour(0xFFEDEAE3), juce::Colour(0xFF2F6F6A),
                        juce::Colour(0xFF2F6F6A), juce::Colour(0xFF7A5C8A), false),
            // 10. Sand - warm cream, olive brown, slate teal.
            makeSurface("sand", "Sand",
                        juce::Colour(0xFFE8E2D4), juce::Colour(0xFF8A6A3B),
                        juce::Colour(0xFF8A6A3B), juce::Colour(0xFF4F6E7A), false),
            // 11. Fog - cool grey, slate, muted mauve.
            makeSurface("fog", "Fog",
                        juce::Colour(0xFFE6E8EA), juce::Colour(0xFF4A5A6A),
                        juce::Colour(0xFF4A5A6A), juce::Colour(0xFF7A6A8A), false),
        };
        return themes;
    }

    static juce::String normalizeThemeId(const juce::String& rawId) {
        // Old ids from before the Surface palette set, so saved settings keep
        // working after the redesign.
        if (rawId == "crimson" || rawId == "scarlett" || rawId == "studioScarlett")
            return "ember";
        if (rawId == "sapphire" || rawId == "studioSapphire")
            return "steel";
        if (rawId == "jade" || rawId == "studioJade")
            return "moss";
        if (rawId == "daylight" || rawId == "studioDaylight" ||
            rawId == "frontPanelBright")
            return "paper";
        if (rawId == "highContrast" || rawId == "stageBlack" ||
            rawId == "amberConsole" || rawId == "frontPanelDark")
            return "studio";
        return rawId;
    }

    static const Theme* findById(const juce::String& targetId) {
        juce::String norm = normalizeThemeId(targetId);
        for (const auto& t : all())
            if (t.id == norm)
                return &t;
        return nullptr;
    }
};
