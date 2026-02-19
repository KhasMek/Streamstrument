#include "SampleRateConverter.h"

SampleRateConverter::SampleRateConverter() = default;

void SampleRateConverter::prepare (double sourceSampleRate, double destSampleRate, int maxChannels)
{
    ratio = sourceSampleRate / destSampleRate;
    interpolators.resize (static_cast<size_t> (maxChannels));
    reset();
}

void SampleRateConverter::reset()
{
    for (auto& interp : interpolators)
        interp.reset();
}

int SampleRateConverter::process (const juce::AudioBuffer<float>& input, int numInputSamples,
                                  juce::AudioBuffer<float>& output, int maxOutputSamples)
{
    if (ratio == 0.0 || numInputSamples <= 0)
        return 0;

    auto numChannels = juce::jmin (input.getNumChannels(), output.getNumChannels(),
                                   static_cast<int> (interpolators.size()));

    // Compute the expected number of output samples from the input count and ratio.
    // LagrangeInterpolator::process() returns input-samples-consumed, NOT output count.
    auto numOutputSamples = juce::jmin (
        static_cast<int> (static_cast<double> (numInputSamples) / ratio),
        maxOutputSamples);

    if (numOutputSamples <= 0)
        return 0;

    for (int ch = 0; ch < numChannels; ++ch)
    {
        interpolators[static_cast<size_t> (ch)].process (
            ratio,
            input.getReadPointer (ch),
            output.getWritePointer (ch),
            numOutputSamples,
            numInputSamples,
            0);
    }

    return numOutputSamples;
}
