#pragma once

#include "StreamDecoder.h"

struct stb_vorbis;

class OggDecoder : public StreamDecoder
{
public:
    OggDecoder();
    ~OggDecoder() override;

    void reset() override;
    DecodedFrame decodeFrame (const uint8_t* inputData, int inputSize) override;
    void getDecodedAudio (juce::AudioBuffer<float>& dest, int numSamples, int numChannels) override;

private:
    stb_vorbis* vorbis = nullptr;
    bool headersParsed = false;
    float** lastChannelOutput = nullptr;  // points into stb_vorbis internal buffers
    int lastNumSamples = 0;
    int lastNumChannels = 0;
    juce::AudioBuffer<float> deinterleavedBuffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OggDecoder)
};
