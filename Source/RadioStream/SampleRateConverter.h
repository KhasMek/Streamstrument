#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

class SampleRateConverter
{
public:
    SampleRateConverter();

    void prepare (double sourceSampleRate, double destSampleRate, int maxChannels);
    void reset();

    // Process a block of audio, resampling from source rate to dest rate.
    // Returns the number of output samples produced.
    int process (const juce::AudioBuffer<float>& input, int numInputSamples,
                 juce::AudioBuffer<float>& output, int maxOutputSamples);

    double getRatio() const { return ratio; }

private:
    double ratio = 1.0;
    std::vector<juce::LagrangeInterpolator> interpolators;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SampleRateConverter)
};
