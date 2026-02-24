#include "RadioStreamManager.h"

RadioStreamManager::RadioStreamManager()
    : ringBuffer (2, 1)  // Will be resized in prepareToPlay
{
    transport.setListener (this);
    encodedBuffer.resize (encodedBufferCapacity);
}

RadioStreamManager::~RadioStreamManager()
{
    stopTimer();
    disconnect();
}

void RadioStreamManager::setStreamUrl (const juce::String& url)
{
    streamUrl = url;
}

void RadioStreamManager::setSpeedRatio (double ratio)
{
    speedRatio.store (juce::jmax (0.0625, juce::jmin (ratio, 2.0)));

    // If currently streaming and buffer has dropped below the new threshold,
    // pause playback and re-buffer to prevent underruns at the higher speed.
    if (state.load() == State::Streaming && hostSampleRate > 0)
    {
        auto requiredSeconds = getRequiredPreBufferSeconds();
        auto bufferedSeconds = static_cast<double> (ringBuffer.getNumSamplesAvailable()) / hostSampleRate;

        if (bufferedSeconds < requiredSeconds)
            setState (State::Buffering);
    }
}

void RadioStreamManager::connect()
{
    stopTimer();
    retryCount = 0;
    startConnection();
}

void RadioStreamManager::disconnect()
{
    stopTimer();
    retryCount = 0;
    transport.disconnect();
    setState (State::Disconnected);
}

void RadioStreamManager::startConnection()
{
    if (streamUrl.isEmpty())
        return;

    transport.disconnect();
    encodedBufferFill = 0;
    streamSampleRate = 0;
    streamChannels = 0;
    decoder.reset();
    detectedCodec = AudioCodec::Unknown;
    resampler.reset();
    ringBuffer.reset();

    setState (State::Connecting);
    transport.connect (streamUrl);
}

void RadioStreamManager::scheduleRetry()
{
    if (retryCount < maxRetries)
    {
        setState (State::Connecting);
        startTimer (1000 * (1 << retryCount));  // 1s, 2s, 4s, 8s, 16s
    }
    else
    {
        setState (State::Error);
    }
}

void RadioStreamManager::timerCallback()
{
    stopTimer();
    ++retryCount;
    startConnection();
}

void RadioStreamManager::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    hostSampleRate = sampleRate;
    hostBlockSize = samplesPerBlock;

    // ~10 seconds of ring buffer at host sample rate, stereo
    auto ringBufferSize = static_cast<int> (hostSampleRate * 10.0);
    ringBuffer.setSize (2, ringBufferSize);

    decodedBuffer.setSize (2, 4096);
    resampledBuffer.setSize (2, 8192);
}

void RadioStreamManager::releaseResources()
{
    disconnect();
}

int RadioStreamManager::readAudio (juce::AudioBuffer<float>& dest, int destStartSample, int numSamples)
{
    if (state.load() != State::Streaming)
        return 0;

    return ringBuffer.readSamples (dest, destStartSample, numSamples);
}

int RadioStreamManager::getBufferedSamples() const
{
    return ringBuffer.getNumSamplesAvailable();
}

void RadioStreamManager::flushAudioBuffer()
{
    ringBuffer.reset();
}

void RadioStreamManager::setState (State newState)
{
    if (newState == State::Buffering)
        bufferingStartMs = juce::Time::getMillisecondCounter();

    state.store (newState);
    if (listener != nullptr)
        listener->onStateChanged (newState);
}

// --- NetworkTransport::Listener callbacks (called from network thread) ---

void RadioStreamManager::onConnectionEstablished()
{
    retryCount = 0;
    setState (State::Buffering);
}

void RadioStreamManager::onConnectionLost (const juce::String& /*reason*/)
{
    juce::MessageManager::callAsync ([this] { scheduleRetry(); });
}

void RadioStreamManager::onDataReceived (const uint8_t* data, int numBytes)
{
    processEncodedData (data, numBytes);
}

void RadioStreamManager::processEncodedData (const uint8_t* data, int numBytes)
{
    // Append to encoded buffer
    auto bytesToCopy = static_cast<size_t> (numBytes);
    if (encodedBufferFill + bytesToCopy > encodedBufferCapacity)
    {
        // If buffer overflows, shift remaining data to front
        if (encodedBufferFill > 0)
        {
            auto excess = (encodedBufferFill + bytesToCopy) - encodedBufferCapacity;
            if (excess < encodedBufferFill)
            {
                std::memmove (encodedBuffer.data(),
                              encodedBuffer.data() + excess,
                              encodedBufferFill - excess);
                encodedBufferFill -= excess;
            }
            else
            {
                encodedBufferFill = 0;
            }
        }

        bytesToCopy = juce::jmin (bytesToCopy, encodedBufferCapacity - encodedBufferFill);
    }

    std::memcpy (encodedBuffer.data() + encodedBufferFill, data, bytesToCopy);
    encodedBufferFill += bytesToCopy;

    // Phase 1: Codec detection (before any decoding)
    if (detectedCodec == AudioCodec::Unknown)
    {
        detectedCodec = detectCodec (encodedBuffer.data(),
                                     static_cast<int> (encodedBufferFill));

        if (detectedCodec == AudioCodec::Unknown)
        {
            if (encodedBufferFill >= codecDetectionBytes)
                detectedCodec = AudioCodec::Mp3;  // Fallback
            else
                return;  // Wait for more data
        }

        decoder = createDecoder (detectedCodec);
    }

    // Phase 2: Decode as many frames as possible
    size_t offset = 0;
    while (offset < encodedBufferFill)
    {
        auto remaining = static_cast<int> (encodedBufferFill - offset);
        auto frame = decoder->decodeFrame (encodedBuffer.data() + offset, remaining);

        if (frame.bytesConsumed == 0)
            break;  // Need more data

        offset += static_cast<size_t> (frame.bytesConsumed);

        if (frame.numSamples == 0)
            continue;  // Skipped frame (ID3 tag, etc.)

        if (streamSampleRate == 0 && frame.sampleRate > 0)
        {
            streamSampleRate = frame.sampleRate;
            streamChannels = frame.numChannels;
            resampler.prepare (static_cast<double> (streamSampleRate),
                               hostSampleRate,
                               juce::jmax (frame.numChannels, 2));
        }

        // Deinterleave
        decoder->getDecodedAudio (decodedBuffer, frame.numSamples, frame.numChannels);

        // Mono → stereo duplication
        if (frame.numChannels == 1 && decodedBuffer.getNumChannels() < 2)
        {
            decodedBuffer.setSize (2, frame.numSamples, true, false, true);
            decodedBuffer.copyFrom (1, 0, decodedBuffer, 0, 0, frame.numSamples);
        }

        // Resample
        auto maxOutputSamples = static_cast<int> (
            static_cast<double> (frame.numSamples) / resampler.getRatio()) + 16;
        resampledBuffer.setSize (2, maxOutputSamples, false, false, true);

        auto outputSamples = resampler.process (decodedBuffer, frame.numSamples,
                                                 resampledBuffer, maxOutputSamples);

        if (outputSamples > 0)
        {
            // Write to ring buffer (overflow = skip, acceptable for live radio)
            ringBuffer.writeSamples (resampledBuffer, outputSamples);
        }

        // Check pre-buffer threshold (scaled by speed ratio)
        if (state.load() == State::Buffering)
        {
            auto requiredSeconds = getRequiredPreBufferSeconds();
            auto bufferedSeconds = static_cast<double> (ringBuffer.getNumSamplesAvailable()) / hostSampleRate;

            if (bufferedSeconds >= requiredSeconds)
                setState (State::Streaming);
        }
    }

    // Shift remaining data to front of buffer
    if (offset > 0 && offset < encodedBufferFill)
    {
        std::memmove (encodedBuffer.data(),
                      encodedBuffer.data() + offset,
                      encodedBufferFill - offset);
        encodedBufferFill -= offset;
    }
    else if (offset >= encodedBufferFill)
    {
        encodedBufferFill = 0;
    }

    // Buffering timeout — catches unsupported streams and other decode failures
    // where data flows but the ring buffer never fills
    if (state.load() == State::Buffering)
    {
        auto elapsed = juce::Time::getMillisecondCounter() - bufferingStartMs;
        if (elapsed > static_cast<juce::int64> (bufferingTimeoutSeconds * 1000.0))
        {
            setState (State::Error);
            juce::MessageManager::callAsync ([this] { transport.disconnect(); });
        }
    }
}
