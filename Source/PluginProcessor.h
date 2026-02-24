#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <rubberband/RubberBandStretcher.h>
#include "RadioStream/RadioStreamManager.h"
#include "LoopCaptureBuffer.h"
#include "StreamPresets.h"

class StreamstrumentProcessor : public juce::AudioProcessor,
                                 public juce::AudioProcessorValueTreeState::Listener,
                                 private RadioStreamManager::Listener
{
public:
    StreamstrumentProcessor();
    ~StreamstrumentProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // APVTS
    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // For UI queries
    RadioStreamManager::State getStreamState() const;
    int getBufferedSamples() const;
    int getRetryCount() const;
    bool isLoopActive() const { return loopActive.load(); }
    void requestLoopToggle();

    // Stream preset queries (thread-safe for message thread use)
    int getTotalPresetCount() const;
    juce::String getPresetName (int index) const;
    juce::String getPresetUrl (int index) const;
    bool isCustomPreset (int index) const;
    int getCurrentPresetIndex() const;

    // Stream preset mutations (call from message thread only)
    void setCurrentPresetIndex (int index);
    void addCustomPreset (const juce::String& name, const juce::String& url);
    bool removeCustomPreset (int index);
    const std::vector<CustomPreset>& getCustomPresets() const;

    // Loop save/load support
    void stageLoopForLoad (const juce::AudioBuffer<float>& buffer, int numSamples);
    const juce::AudioBuffer<float>& getLoopBuffer() const { return loopCapture.getLoopBuffer(); }
    int getLoopLength() const { return loopCapture.getLoopLength(); }
    double getLoopSampleRate() const { return loopCapture.getSampleRate(); }
    int getLoopNumChannels() const { return loopCapture.getNumChannels(); }

private:
    // APVTS::Listener
    void parameterChanged (const juce::String& parameterID, float newValue) override;

    // RadioStreamManager::Listener
    void onStateChanged (RadioStreamManager::State newState) override;

    void connectToCurrentPreset();

    RadioStreamManager streamManager;

    // Playback mode: 0=Play, 1=Stop, 2=MIDI
    std::atomic<int> playbackMode { 0 };
    std::atomic<float> targetVolume { 0.8f };

    // MIDI state (mode 2)
    std::atomic<bool> midiGateOpen { false };
    std::atomic<float> midiPitchOffset { 0.0f };
    std::atomic<int> midiRootNote { 60 };

    // Monophonic note stack (last-note priority, audio-thread safe)
    static constexpr int maxHeldNotes = 16;
    int heldNotes[maxHeldNotes] {};
    int numHeldNotes = 0;

    // Volume smoothing
    float currentVolume = 0.8f;
    static constexpr float volumeSmoothingCoeff = 0.995f;

    // Rubber Band stretcher for pitch shifting / time stretching
    std::unique_ptr<RubberBand::RubberBandStretcher> stretcher;
    juce::AudioBuffer<float> stretchInBuffer;
    std::atomic<float> pitchShiftSemitones { 0.0f };
    std::atomic<float> pitchFineCents { 0.0f };
    std::atomic<float> timeStretchRatio { 1.0f };

    // HP/LP filters
    juce::dsp::StateVariableTPTFilter<float> hpFilter;
    juce::dsp::StateVariableTPTFilter<float> lpFilter;
    std::atomic<float> hpCutoff { 20.0f };
    std::atomic<float> lpCutoff { 20000.0f };
    std::atomic<float> filterResonance { 0.0f };
    std::atomic<float> stereoWidth { 1.0f };
    float currentWidth = 1.0f;

    // Underrun recovery: fade-in after a partial/empty read
    bool hadUnderrun = false;

    // Loop capture
    LoopCaptureBuffer loopCapture;
    std::atomic<bool> loopActive { false };
    std::atomic<int> loopCaptureLength { 10 };
    std::atomic<bool> loopKeepStream { true };
    std::atomic<int> loopToggleCC { 1 };
    std::atomic<bool> streamSelectPCEnabled { true };
    std::atomic<int>  streamPrevNextCC { 2 };
    std::atomic<int> pendingLoopAction { 0 };  // 0=none, 1=engage, 2=disengage, 3=load
    juce::AudioBuffer<float> loopStagingBuffer;
    std::atomic<int> loopStagingLength { 0 };

    std::atomic<int> currentPresetIndex { 0 };
    std::vector<CustomPreset> customPresets;
    std::atomic<int> cachedTotalPresetCount { numStreamPresets };

    // Shared persistent storage for custom presets
    std::unique_ptr<juce::PropertiesFile> getSharedPropertiesFile() const;
    void loadCustomPresetsFromDisk();
    void saveCustomPresetsToDisk();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StreamstrumentProcessor)
};
