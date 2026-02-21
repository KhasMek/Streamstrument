#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

class LoopCaptureBuffer
{
public:
    static constexpr int maxCaptureLengthSeconds = 30;
    static constexpr int crossfadeSamples = 64;

    void prepare (double sampleRate, int numChannels);
    void reset();

    // Write pre-stretch audio into circular capture buffer (called when NOT looping)
    void writeCaptureAudio (const juce::AudioBuffer<float>& source, int startSample, int numSamples);

    // Snapshot last N seconds from capture buffer into flat loop buffer, apply crossfade at boundary
    bool engageLoop (int lengthInSeconds);  // returns false if not enough captured audio

    // Read from loop buffer with wrapping playhead (called when looping)
    int readLoopAudio (juce::AudioBuffer<float>& dest, int destStartSample, int numSamples);

    bool isLoopEngaged() const { return loopEngaged; }
    void disengageLoop();

    // Load external audio into loop buffer with crossfade (called from audio thread)
    bool loadExternalLoop (const juce::AudioBuffer<float>& source, int numSamples);

    // Getters for save (loop data is immutable while engaged, safe to read from any thread)
    const juce::AudioBuffer<float>& getLoopBuffer() const { return loopBuffer; }
    int getLoopLength() const { return loopLength; }
    double getSampleRate() const { return currentSampleRate; }
    int getNumChannels() const { return channels; }

private:
    double currentSampleRate = 44100.0;
    int channels = 2;

    // Circular capture buffer (always allocated at max: 30s * sampleRate)
    juce::AudioBuffer<float> captureBuffer;
    int captureWritePos = 0;
    int capturedSamples = 0;  // total written, capped at buffer size

    // Flat loop playback buffer
    juce::AudioBuffer<float> loopBuffer;
    int loopLength = 0;
    int loopPlayhead = 0;
    bool loopEngaged = false;
};
