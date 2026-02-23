#pragma once

#include "StreamDecoder.h"
#include "minimp3.h"

class Mp3Decoder : public StreamDecoder
{
public:
    Mp3Decoder();
    ~Mp3Decoder() override;

    void reset() override;
    DecodedFrame decodeFrame (const uint8_t* inputData, int inputSize) override;
    void getDecodedAudio (juce::AudioBuffer<float>& dest, int numSamples, int numChannels) override;

private:
    mp3dec_t decoder;
    std::vector<float> outputBuffer;      // MINIMP3_MAX_SAMPLES_PER_FRAME
    juce::AudioBuffer<float> deinterleavedBuffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Mp3Decoder)
};
