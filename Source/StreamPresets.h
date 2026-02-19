#pragma once

#include <juce_core/juce_core.h>

struct StreamPreset
{
    const char* name;
    const char* url;
};

inline constexpr StreamPreset streamPresets[] = {
    { "Radio Aporee",           "https://radio.aporee.org:8443/aporee" },
    { "SomaFM Drone Zone",     "https://ice2.somafm.com/dronezone-128-mp3" },
    { "SomaFM Deep Space One", "https://ice2.somafm.com/deepspaceone-128-mp3" },
};

inline constexpr int numStreamPresets = static_cast<int> (sizeof (streamPresets) / sizeof (streamPresets[0]));

inline juce::StringArray getPresetNames()
{
    juce::StringArray names;
    for (auto& preset : streamPresets)
        names.add (preset.name);
    return names;
}
