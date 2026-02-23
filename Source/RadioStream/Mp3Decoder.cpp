#define MINIMP3_IMPLEMENTATION

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wsign-conversion"
#pragma clang diagnostic ignored "-Wimplicit-int-conversion"
#pragma clang diagnostic ignored "-Wfloat-equal"
#include "Mp3Decoder.h"
#pragma clang diagnostic pop

Mp3Decoder::Mp3Decoder()
    : outputBuffer (MINIMP3_MAX_SAMPLES_PER_FRAME, 0.0f),
      deinterleavedBuffer (2, 1152)
{
    mp3dec_init (&decoder);
}

Mp3Decoder::~Mp3Decoder() = default;

void Mp3Decoder::reset()
{
    mp3dec_init (&decoder);
}

StreamDecoder::DecodedFrame Mp3Decoder::decodeFrame (const uint8_t* inputData, int inputSize)
{
    mp3dec_frame_info_t frameInfo {};
    DecodedFrame result;

    result.numSamples = mp3dec_decode_frame (&decoder,
                                             inputData,
                                             inputSize,
                                             outputBuffer.data(),
                                             &frameInfo);

    result.bytesConsumed = frameInfo.frame_bytes;
    result.numChannels = frameInfo.channels;
    result.sampleRate = frameInfo.hz;

    return result;
}

void Mp3Decoder::getDecodedAudio (juce::AudioBuffer<float>& dest, int numSamples, int numChannels)
{
    dest.setSize (numChannels, numSamples, false, false, true);

    if (numChannels == 1)
    {
        juce::FloatVectorOperations::copy (dest.getWritePointer (0),
                                           outputBuffer.data(), numSamples);
    }
    else
    {
        for (int s = 0; s < numSamples; ++s)
        {
            for (int ch = 0; ch < numChannels; ++ch)
                dest.getWritePointer (ch)[s] = outputBuffer[static_cast<size_t> (s * numChannels + ch)];
        }
    }
}
