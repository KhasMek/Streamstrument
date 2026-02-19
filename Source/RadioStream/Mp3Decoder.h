#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "minimp3.h"

class Mp3Decoder
{
public:
    Mp3Decoder();
    ~Mp3Decoder();

    void reset();

    struct DecodedFrame
    {
        int numSamples = 0;      // 0 if no frame decoded (need more data)
        int numChannels = 0;
        int sampleRate = 0;
        int bytesConsumed = 0;
    };

    // Decode one MP3 frame from the input buffer.
    // Output samples are written to getOutputBuffer().
    // Returns info about the decoded frame.
    DecodedFrame decodeFrame (const uint8_t* inputData, int inputSize);

    // Access the decoded PCM output (up to MINIMP3_MAX_SAMPLES_PER_FRAME floats).
    // Valid after a successful decodeFrame() call.
    const float* getOutputBuffer() const { return outputBuffer.data(); }

    // Get decoded output as a multi-channel AudioBuffer view (valid until next decode call).
    // Caller must not hold this reference past the next decodeFrame() call.
    void getDecodedAudio (juce::AudioBuffer<float>& dest, int numSamples, int numChannels);

private:
    mp3dec_t decoder;
    std::vector<float> outputBuffer;      // MINIMP3_MAX_SAMPLES_PER_FRAME
    juce::AudioBuffer<float> deinterleavedBuffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Mp3Decoder)
};
