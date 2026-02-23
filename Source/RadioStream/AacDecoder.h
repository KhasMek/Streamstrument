#pragma once

#include "StreamDecoder.h"

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreserved-identifier"
#include "neaacdec.h"
#pragma clang diagnostic pop

class AacDecoder : public StreamDecoder
{
public:
    AacDecoder();
    ~AacDecoder() override;

    void reset() override;
    DecodedFrame decodeFrame (const uint8_t* inputData, int inputSize) override;
    void getDecodedAudio (juce::AudioBuffer<float>& dest, int numSamples, int numChannels) override;

private:
    void openDecoder();

    NeAACDecHandle decoder = nullptr;
    bool initialized = false;
    const float* lastOutput = nullptr;  // points into FAAD2 internal buffer
    int lastNumSamples = 0;
    int lastNumChannels = 0;
    juce::AudioBuffer<float> deinterleavedBuffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AacDecoder)
};
