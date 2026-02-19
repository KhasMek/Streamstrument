#include "AudioRingBuffer.h"

AudioRingBuffer::AudioRingBuffer (int numChannels, int numSamples)
    : fifo (numSamples), buffer (numChannels, numSamples)
{
    buffer.clear();
}

void AudioRingBuffer::setSize (int numChannels, int numSamples)
{
    fifo.setTotalSize (numSamples);
    buffer.setSize (numChannels, numSamples);
    buffer.clear();
    fifo.reset();
}

void AudioRingBuffer::reset()
{
    fifo.reset();
    buffer.clear();
}

int AudioRingBuffer::getNumSamplesAvailable() const
{
    return fifo.getNumReady();
}

int AudioRingBuffer::getFreeSpace() const
{
    return fifo.getFreeSpace();
}

int AudioRingBuffer::writeSamples (const float* const* channelData, int numChannels, int numSamples)
{
    auto numToWrite = juce::jmin (numSamples, fifo.getFreeSpace());
    if (numToWrite <= 0)
        return 0;

    int start1, size1, start2, size2;
    fifo.prepareToWrite (numToWrite, start1, size1, start2, size2);

    auto channelsToWrite = juce::jmin (numChannels, buffer.getNumChannels());

    if (size1 > 0)
    {
        for (int ch = 0; ch < channelsToWrite; ++ch)
            juce::FloatVectorOperations::copy (buffer.getWritePointer (ch, start1),
                                               channelData[ch], size1);
    }

    if (size2 > 0)
    {
        for (int ch = 0; ch < channelsToWrite; ++ch)
            juce::FloatVectorOperations::copy (buffer.getWritePointer (ch, start2),
                                               channelData[ch] + size1, size2);
    }

    fifo.finishedWrite (size1 + size2);
    return size1 + size2;
}

int AudioRingBuffer::writeSamples (const juce::AudioBuffer<float>& source, int numSamples)
{
    auto numToWrite = juce::jmin (numSamples, source.getNumSamples(), fifo.getFreeSpace());
    if (numToWrite <= 0)
        return 0;

    int start1, size1, start2, size2;
    fifo.prepareToWrite (numToWrite, start1, size1, start2, size2);

    auto channelsToWrite = juce::jmin (source.getNumChannels(), buffer.getNumChannels());

    if (size1 > 0)
    {
        for (int ch = 0; ch < channelsToWrite; ++ch)
            juce::FloatVectorOperations::copy (buffer.getWritePointer (ch, start1),
                                               source.getReadPointer (ch), size1);
    }

    if (size2 > 0)
    {
        for (int ch = 0; ch < channelsToWrite; ++ch)
            juce::FloatVectorOperations::copy (buffer.getWritePointer (ch, start2),
                                               source.getReadPointer (ch, size1), size2);
    }

    fifo.finishedWrite (size1 + size2);
    return size1 + size2;
}

int AudioRingBuffer::readSamples (juce::AudioBuffer<float>& dest, int destStartSample, int numSamples)
{
    auto numToRead = juce::jmin (numSamples, fifo.getNumReady());
    if (numToRead <= 0)
        return 0;

    int start1, size1, start2, size2;
    fifo.prepareToRead (numToRead, start1, size1, start2, size2);

    auto channelsToRead = juce::jmin (dest.getNumChannels(), buffer.getNumChannels());

    if (size1 > 0)
    {
        for (int ch = 0; ch < channelsToRead; ++ch)
            juce::FloatVectorOperations::copy (dest.getWritePointer (ch, destStartSample),
                                               buffer.getReadPointer (ch, start1), size1);
    }

    if (size2 > 0)
    {
        for (int ch = 0; ch < channelsToRead; ++ch)
            juce::FloatVectorOperations::copy (dest.getWritePointer (ch, destStartSample + size1),
                                               buffer.getReadPointer (ch, start2), size2);
    }

    fifo.finishedRead (size1 + size2);
    return size1 + size2;
}
