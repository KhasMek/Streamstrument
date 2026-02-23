#pragma once

#include <juce_events/juce_events.h>
#include "AudioRingBuffer.h"
#include "StreamDecoder.h"
#include "SampleRateConverter.h"
#include "NetworkTransport.h"

class RadioStreamManager : private NetworkTransport::Listener,
                            private juce::Timer
{
public:
    enum class State
    {
        Disconnected,
        Connecting,
        Buffering,
        Streaming,
        Error
    };

    class Listener
    {
    public:
        virtual ~Listener() = default;
        virtual void onStateChanged (State newState) = 0;
    };

    RadioStreamManager();
    ~RadioStreamManager() override;

    void setListener (Listener* l) { listener = l; }

    int getRetryCount() const { return retryCount; }
    static constexpr int maxRetries = 5;

    void setStreamUrl (const juce::String& url);
    void setSpeedRatio (double ratio);
    void connect();
    void disconnect();

    void prepareToPlay (double sampleRate, int samplesPerBlock);
    void releaseResources();

    // Read audio from the ring buffer (called from audio thread).
    int readAudio (juce::AudioBuffer<float>& dest, int destStartSample, int numSamples);

    State getState() const { return state.load(); }
    int getBufferedSamples() const;

    // Flush ring buffer and return to Buffering state. Called from audio thread
    // when exiting loop mode to discard stale buffered data.
    void flushAudioBuffer();

private:
    // NetworkTransport::Listener
    void onDataReceived (const uint8_t* data, int numBytes) override;
    void onConnectionEstablished() override;
    void onConnectionLost (const juce::String& reason) override;

    void setState (State newState);
    void processEncodedData (const uint8_t* data, int numBytes);
    void startConnection();
    void scheduleRetry();
    void timerCallback() override;

    NetworkTransport transport;
    std::unique_ptr<StreamDecoder> decoder;
    AudioCodec detectedCodec = AudioCodec::Unknown;
    SampleRateConverter resampler;
    AudioRingBuffer ringBuffer;

    juce::String streamUrl;
    double hostSampleRate = 44100.0;
    int hostBlockSize = 512;
    int streamSampleRate = 0;
    int streamChannels = 0;

    std::atomic<State> state { State::Disconnected };
    Listener* listener = nullptr;
    int retryCount = 0;

    // Accumulator for incoming encoded data
    std::vector<uint8_t> encodedBuffer;
    size_t encodedBufferFill = 0;

    // Temp buffers for resampling (allocated on network thread, not audio thread)
    juce::AudioBuffer<float> decodedBuffer;
    juce::AudioBuffer<float> resampledBuffer;

    // Pre-buffer threshold scales quadratically with speed ratio to prevent underruns.
    // Capped at maxPreBufferSeconds to stay within the 10-second ring buffer.
    static constexpr double basePreBufferSeconds = 2.0;
    static constexpr double maxPreBufferSeconds = 8.0;
    std::atomic<double> speedRatio { 1.0 };

    double getRequiredPreBufferSeconds() const
    {
        auto speed = juce::jmax (1.0, speedRatio.load());
        return juce::jmin (basePreBufferSeconds * speed * speed, maxPreBufferSeconds);
    }

    static constexpr double bufferingTimeoutSeconds = 30.0;
    juce::int64 bufferingStartMs = 0;

    static constexpr size_t codecDetectionBytes = 8192;
    static constexpr size_t encodedBufferCapacity = 256 * 1024;  // 256KB

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RadioStreamManager)
};
