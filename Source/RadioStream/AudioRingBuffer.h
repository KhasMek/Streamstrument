#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

class AudioRingBuffer
{
public:
    AudioRingBuffer (int numChannels, int numSamples);

    void setSize (int numChannels, int numSamples);
    void reset();

    int getNumSamplesAvailable() const;
    int getFreeSpace() const;

    // Write interleaved or non-interleaved float samples.
    // Returns the number of samples actually written (per channel).
    int writeSamples (const float* const* channelData, int numChannels, int numSamples);
    int writeSamples (const juce::AudioBuffer<float>& source, int numSamples);

    // Read into an AudioBuffer. Returns number of samples actually read (per channel).
    int readSamples (juce::AudioBuffer<float>& dest, int destStartSample, int numSamples);

private:
    juce::AbstractFifo fifo;
    juce::AudioBuffer<float> buffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioRingBuffer)
};
