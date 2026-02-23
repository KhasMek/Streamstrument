#include "AacDecoder.h"

AacDecoder::AacDecoder()
    : deinterleavedBuffer (2, 2048)
{
    openDecoder();
}

AacDecoder::~AacDecoder()
{
    if (decoder != nullptr)
        NeAACDecClose (decoder);
}

void AacDecoder::openDecoder()
{
    decoder = NeAACDecOpen();

    auto* config = NeAACDecGetCurrentConfiguration (decoder);
    config->outputFormat = FAAD_FMT_FLOAT;
    NeAACDecSetConfiguration (decoder, config);
}

void AacDecoder::reset()
{
    if (decoder != nullptr)
        NeAACDecClose (decoder);

    initialized = false;
    lastOutput = nullptr;
    lastNumSamples = 0;
    lastNumChannels = 0;
    openDecoder();
}

StreamDecoder::DecodedFrame AacDecoder::decodeFrame (const uint8_t* inputData, int inputSize)
{
    DecodedFrame result;

    if (decoder == nullptr || inputSize <= 0)
        return result;

    // First call — initialize decoder from ADTS header
    if (! initialized)
    {
        unsigned long sampleRate = 0;
        unsigned char channels = 0;
        auto consumed = NeAACDecInit (decoder,
                                      const_cast<unsigned char*> (inputData),
                                      static_cast<unsigned long> (inputSize),
                                      &sampleRate,
                                      &channels);

        if (consumed < 0)
        {
            result.bytesConsumed = 1;
            return result;
        }

        initialized = true;

        // Match FAAD2 CLI behavior: skip the first-frame silence logic
        // by setting the internal frame counter to 1 before the first decode.
        NeAACDecPostSeekReset (decoder, 1);
    }

    // Decode one frame
    NeAACDecFrameInfo frameInfo {};
    auto* output = NeAACDecDecode (decoder,
                                   &frameInfo,
                                   const_cast<unsigned char*> (inputData),
                                   static_cast<unsigned long> (inputSize));

    result.bytesConsumed = static_cast<int> (frameInfo.bytesconsumed);

    if (frameInfo.error != 0)
    {
        lastOutput = nullptr;
        lastNumSamples = 0;
        return result;
    }

    if (frameInfo.samples > 0 && output != nullptr)
    {
        lastNumChannels = static_cast<int> (frameInfo.channels);
        lastNumSamples = static_cast<int> (frameInfo.samples) / juce::jmax (1, lastNumChannels);
        lastOutput = static_cast<const float*> (output);

        result.numSamples = lastNumSamples;
        result.numChannels = lastNumChannels;
        result.sampleRate = static_cast<int> (frameInfo.samplerate);
    }

    return result;
}

void AacDecoder::getDecodedAudio (juce::AudioBuffer<float>& dest, int numSamples, int numChannels)
{
    dest.setSize (numChannels, numSamples, false, false, true);

    if (lastOutput == nullptr)
    {
        dest.clear();
        return;
    }

    // FAAD2 outputs interleaved float — deinterleave into AudioBuffer
    if (numChannels == 1)
    {
        juce::FloatVectorOperations::copy (dest.getWritePointer (0),
                                           lastOutput, numSamples);
    }
    else
    {
        for (int s = 0; s < numSamples; ++s)
        {
            for (int ch = 0; ch < numChannels; ++ch)
                dest.getWritePointer (ch)[s] = lastOutput[s * numChannels + ch];
        }
    }
}
