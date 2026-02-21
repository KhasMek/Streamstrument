#include "LoopCaptureBuffer.h"

void LoopCaptureBuffer::prepare (double sampleRate, int numChannels)
{
    currentSampleRate = sampleRate;
    channels = numChannels;

    auto bufferSize = static_cast<int> (sampleRate * maxCaptureLengthSeconds);
    captureBuffer.setSize (numChannels, bufferSize);
    captureBuffer.clear();
    captureWritePos = 0;
    capturedSamples = 0;

    loopBuffer.setSize (numChannels, bufferSize);
    loopBuffer.clear();
    loopLength = 0;
    loopPlayhead = 0;
    loopEngaged = false;
}

void LoopCaptureBuffer::reset()
{
    captureBuffer.clear();
    captureWritePos = 0;
    capturedSamples = 0;

    loopBuffer.clear();
    loopLength = 0;
    loopPlayhead = 0;
    loopEngaged = false;
}

void LoopCaptureBuffer::writeCaptureAudio (const juce::AudioBuffer<float>& source, int startSample, int numSamples)
{
    auto bufferSize = captureBuffer.getNumSamples();
    if (bufferSize == 0 || numSamples <= 0)
        return;

    auto chans = juce::jmin (channels, source.getNumChannels());

    // Two-segment copy when wrapping around the circular buffer
    auto firstPart = juce::jmin (numSamples, bufferSize - captureWritePos);
    auto secondPart = numSamples - firstPart;

    for (int ch = 0; ch < chans; ++ch)
    {
        juce::FloatVectorOperations::copy (captureBuffer.getWritePointer (ch, captureWritePos),
                                           source.getReadPointer (ch, startSample),
                                           firstPart);
        if (secondPart > 0)
            juce::FloatVectorOperations::copy (captureBuffer.getWritePointer (ch, 0),
                                               source.getReadPointer (ch, startSample + firstPart),
                                               secondPart);
    }

    captureWritePos = (captureWritePos + numSamples) % bufferSize;
    capturedSamples = juce::jmin (capturedSamples + numSamples, bufferSize);
}

bool LoopCaptureBuffer::engageLoop (int lengthInSeconds)
{
    auto requested = static_cast<int> (lengthInSeconds * currentSampleRate);
    loopLength = juce::jmin (requested, capturedSamples);

    if (loopLength < crossfadeSamples * 2)
    {
        loopLength = 0;
        return false;
    }

    auto bufferSize = captureBuffer.getNumSamples();
    auto chans = juce::jmin (channels, captureBuffer.getNumChannels());

    // Copy the last loopLength samples from the capture buffer into the flat loop buffer.
    // Walk backwards from captureWritePos.
    auto readStart = (captureWritePos - loopLength + bufferSize) % bufferSize;

    auto firstPart = juce::jmin (loopLength, bufferSize - readStart);
    auto secondPart = loopLength - firstPart;

    for (int ch = 0; ch < chans; ++ch)
    {
        juce::FloatVectorOperations::copy (loopBuffer.getWritePointer (ch, 0),
                                           captureBuffer.getReadPointer (ch, readStart),
                                           firstPart);
        if (secondPart > 0)
            juce::FloatVectorOperations::copy (loopBuffer.getWritePointer (ch, firstPart),
                                               captureBuffer.getReadPointer (ch, 0),
                                               secondPart);
    }

    // Crossfade: blend the last 64 samples with the first 64 so the loop wraps smoothly
    for (int ch = 0; ch < chans; ++ch)
    {
        auto* data = loopBuffer.getWritePointer (ch);
        for (int i = 0; i < crossfadeSamples; ++i)
        {
            auto fadeOut = static_cast<float> (crossfadeSamples - 1 - i) / static_cast<float> (crossfadeSamples - 1);
            auto fadeIn  = static_cast<float> (i) / static_cast<float> (crossfadeSamples - 1);
            data[loopLength - crossfadeSamples + i] = data[loopLength - crossfadeSamples + i] * fadeOut
                                                    + data[i] * fadeIn;
        }
    }

    loopPlayhead = 0;
    loopEngaged = true;
    return true;
}

int LoopCaptureBuffer::readLoopAudio (juce::AudioBuffer<float>& dest, int destStartSample, int numSamples)
{
    if (! loopEngaged || loopLength == 0)
        return 0;

    auto chans = juce::jmin (channels, dest.getNumChannels());
    auto remaining = numSamples;
    auto destPos = destStartSample;

    while (remaining > 0)
    {
        auto toCopy = juce::jmin (remaining, loopLength - loopPlayhead);

        for (int ch = 0; ch < chans; ++ch)
            juce::FloatVectorOperations::copy (dest.getWritePointer (ch, destPos),
                                               loopBuffer.getReadPointer (ch, loopPlayhead),
                                               toCopy);

        loopPlayhead = (loopPlayhead + toCopy) % loopLength;
        destPos += toCopy;
        remaining -= toCopy;
    }

    return numSamples;
}

void LoopCaptureBuffer::disengageLoop()
{
    loopEngaged = false;
    loopPlayhead = 0;
    loopLength = 0;
}

bool LoopCaptureBuffer::loadExternalLoop (const juce::AudioBuffer<float>& source, int numSamples)
{
    auto maxSamples = loopBuffer.getNumSamples();
    auto len = juce::jmin (numSamples, maxSamples);

    if (len < crossfadeSamples * 2)
        return false;

    auto chans = juce::jmin (channels, source.getNumChannels());

    for (int ch = 0; ch < chans; ++ch)
        juce::FloatVectorOperations::copy (loopBuffer.getWritePointer (ch, 0),
                                           source.getReadPointer (ch, 0),
                                           len);

    // Mono source → duplicate to stereo
    if (chans == 1 && channels >= 2)
        juce::FloatVectorOperations::copy (loopBuffer.getWritePointer (1, 0),
                                           loopBuffer.getReadPointer (0, 0),
                                           len);

    // Crossfade at loop boundary
    auto loopChans = juce::jmin (channels, loopBuffer.getNumChannels());
    for (int ch = 0; ch < loopChans; ++ch)
    {
        auto* data = loopBuffer.getWritePointer (ch);
        for (int i = 0; i < crossfadeSamples; ++i)
        {
            auto fadeOut = static_cast<float> (crossfadeSamples - 1 - i) / static_cast<float> (crossfadeSamples - 1);
            auto fadeIn  = static_cast<float> (i) / static_cast<float> (crossfadeSamples - 1);
            data[len - crossfadeSamples + i] = data[len - crossfadeSamples + i] * fadeOut
                                             + data[i] * fadeIn;
        }
    }

    loopLength = len;
    loopPlayhead = 0;
    loopEngaged = true;
    return true;
}
