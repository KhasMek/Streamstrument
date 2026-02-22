#pragma once

#include <juce_core/juce_core.h>

struct StreamPreset
{
    const char* name;
    const char* url;
};

inline constexpr StreamPreset streamPresets[] = {
    { "Radio Aporee",                "https://radio.aporee.org:8443/aporee" },
    { "Wave Farm - Pond Station",    "https://audio.wavefarm.org/pondstation.mp3" },
    { "Wave Farm - Transmission Arts", "https://audio.wavefarm.org/transmissionarts.mp3" },
    { "Wave Farm - WGXC 90.7",      "https://audio.wavefarm.org/wgxc.mp3" },
    { "Noise Radio",                 "https://a2.asurahosting.com:7890/radio.mp3" },
    { "Cashmere Radio",              "https://cashmereradio.out.airtime.pro/cashmereradio_b" },
    { "Soundart Radio",              "https://radio.canstream.co.uk:8134/live.mp3" },
    { "Resonance FM",                "http://stream.resonance.fm:8000/resonance" },
    { "Ambi Nature Radio",           "https://nature-rex.radioca.st/stream" },
    { "Birdsong.fm",                 "https://a1.radio.co/s5c5da6a36/listen" },
    { "KFJC 89.7 FM",               "http://netcast.kfjc.org/kfjc-128k-mp3" },
    { "Radio Is A Foreign Country",  "https://s5.radio.co/s20251311a/listen" },
    { "SomaFM Drone Zone",          "https://ice2.somafm.com/dronezone-128-mp3" },
    { "SomaFM Deep Space One",      "https://ice2.somafm.com/deepspaceone-128-mp3" },
    { "SomaFM Space Station",       "https://ice2.somafm.com/spacestation-128-mp3" },
    { "SomaFM Dark Zone",           "https://ice2.somafm.com/darkzone-128-mp3" },
    { "SomaFM Mission Control",     "https://ice2.somafm.com/missioncontrol-128-mp3" },
    { "SomaFM n5MD Radio",          "https://ice2.somafm.com/n5md-128-mp3" },
};

inline constexpr int numStreamPresets = static_cast<int> (sizeof (streamPresets) / sizeof (streamPresets[0]));

inline juce::StringArray getPresetNames()
{
    juce::StringArray names;
    for (auto& preset : streamPresets)
        names.add (preset.name);
    return names;
}

struct CustomPreset
{
    juce::String name;
    juce::String url;
};
