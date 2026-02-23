#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <memory>

enum class AudioCodec { Unknown, Mp3, Aac, OggVorbis };

class StreamDecoder
{
public:
    virtual ~StreamDecoder() = default;

    struct DecodedFrame
    {
        int numSamples = 0;      // 0 if no frame decoded (need more data)
        int numChannels = 0;
        int sampleRate = 0;
        int bytesConsumed = 0;
    };

    virtual void reset() = 0;
    virtual DecodedFrame decodeFrame (const uint8_t* inputData, int inputSize) = 0;
    virtual void getDecodedAudio (juce::AudioBuffer<float>& dest, int numSamples, int numChannels) = 0;
};

// Detect codec from raw stream bytes. Returns Unknown if insufficient data.
AudioCodec detectCodec (const uint8_t* data, int size);

// Create decoder for a given codec. Returns nullptr for Unknown.
std::unique_ptr<StreamDecoder> createDecoder (AudioCodec codec);
