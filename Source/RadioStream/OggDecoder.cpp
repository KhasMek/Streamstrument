#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wcomma"
#pragma clang diagnostic ignored "-Wconversion"
#pragma clang diagnostic ignored "-Wshadow"
#pragma clang diagnostic ignored "-Wsign-conversion"
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-value"
#include "stb_vorbis.c"
#pragma clang diagnostic pop

#include "OggDecoder.h"

OggDecoder::OggDecoder()
    : deinterleavedBuffer (2, 8192)
{
}

OggDecoder::~OggDecoder()
{
    if (vorbis != nullptr)
        stb_vorbis_close (vorbis);
}

void OggDecoder::reset()
{
    if (vorbis != nullptr)
    {
        stb_vorbis_close (vorbis);
        vorbis = nullptr;
    }

    headersParsed = false;
    lastChannelOutput = nullptr;
    lastNumSamples = 0;
    lastNumChannels = 0;
}

StreamDecoder::DecodedFrame OggDecoder::decodeFrame (const uint8_t* inputData, int inputSize)
{
    DecodedFrame result;

    if (inputSize <= 0)
        return result;

    // Phase 1: Parse Ogg/Vorbis headers
    if (! headersParsed)
    {
        int consumed = 0;
        int error = 0;

        vorbis = stb_vorbis_open_pushdata (inputData,
                                           inputSize,
                                           &consumed,
                                           &error,
                                           nullptr);

        if (vorbis == nullptr)
        {
            if (error == VORBIS_need_more_data)
                return result;  // bytesConsumed = 0 → caller waits

            result.bytesConsumed = 1;
            return result;
        }

        headersParsed = true;
        result.bytesConsumed = consumed;

        return result;
    }

    // Phase 2: Decode audio frames
    int numChannels = 0;
    float** channelOutput = nullptr;
    int numSamples = 0;

    int consumed = stb_vorbis_decode_frame_pushdata (vorbis,
                                                     inputData,
                                                     inputSize,
                                                     &numChannels,
                                                     &channelOutput,
                                                     &numSamples);

    result.bytesConsumed = consumed;

    if (numSamples > 0 && channelOutput != nullptr)
    {
        lastChannelOutput = channelOutput;
        lastNumSamples = numSamples;
        lastNumChannels = numChannels;

        auto info = stb_vorbis_get_info (vorbis);

        result.numSamples = numSamples;
        result.numChannels = numChannels;
        result.sampleRate = static_cast<int> (info.sample_rate);
    }

    return result;
}

void OggDecoder::getDecodedAudio (juce::AudioBuffer<float>& dest, int numSamples, int numChannels)
{
    dest.setSize (numChannels, numSamples, false, false, true);

    if (lastChannelOutput == nullptr)
    {
        dest.clear();
        return;
    }

    // stb_vorbis outputs float** (non-interleaved per-channel arrays)
    // Copy directly into AudioBuffer channels
    for (int ch = 0; ch < numChannels; ++ch)
        juce::FloatVectorOperations::copy (dest.getWritePointer (ch),
                                           lastChannelOutput[ch], numSamples);
}
