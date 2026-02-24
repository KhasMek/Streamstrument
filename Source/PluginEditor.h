#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include "PluginProcessor.h"

class StreamstrumentEditor : public juce::AudioProcessorEditor,
                              private juce::Timer
{
public:
    explicit StreamstrumentEditor (StreamstrumentProcessor&);
    ~StreamstrumentEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    juce::String getStateString (RadioStreamManager::State state) const;
    void onModeButtonClicked (int mode);
    void updateModeButtons();
    void updateMidiControlsVisibility();
    void showLoopSettingsPopup();
    void saveLoop();
    void loadLoop();
    void rebuildStreamSelector();
    void showAddStreamDialog();

    StreamstrumentProcessor& processorRef;

    // Custom LookAndFeel for transport-style icon buttons
    class TransportButtonLookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        void drawButtonBackground (juce::Graphics&, juce::Button&,
                                   const juce::Colour&, bool isMouseOver, bool isButtonDown) override;
        void drawButtonText (juce::Graphics&, juce::TextButton&,
                             bool isMouseOver, bool isButtonDown) override;
    };

    TransportButtonLookAndFeel transportLF;

    // Custom LookAndFeel for reset buttons (circular arrow icon)
    class ResetButtonLookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        void drawButtonBackground (juce::Graphics&, juce::Button&,
                                   const juce::Colour&, bool isMouseOver, bool isButtonDown) override;
        void drawButtonText (juce::Graphics&, juce::TextButton&,
                             bool isMouseOver, bool isButtonDown) override;
    };

    ResetButtonLookAndFeel resetLF;

    // UI components
    juce::ComboBox streamSelector;
    juce::TextButton addStreamButton;
    juce::TextButton removeStreamButton;
    juce::TextButton playButton, stopButton, midiButton;
    juce::Slider volumeSlider;
    juce::Slider pitchSlider;
    juce::Slider pitchFineSlider;
    juce::Slider speedSlider;
    juce::Slider rootNoteSlider;
    juce::Slider hpSlider;
    juce::Slider lpSlider;
    juce::Slider resoSlider;
    juce::Slider widthSlider;
    juce::TextButton pitchResetButton, pitchFineResetButton, speedResetButton;
    juce::TextButton hpResetButton, lpResetButton, resoResetButton;
    juce::TextButton widthResetButton;
    juce::Label statusLabel;
    juce::Label streamLabel;
    juce::Label volumeLabel;
    juce::Label pitchLabel;
    juce::Label pitchFineLabel;
    juce::Label speedLabel;
    juce::Label hpLabel;
    juce::Label lpLabel;
    juce::Label resoLabel;
    juce::Label widthLabel;
    juce::Label rootNoteLabel;

    // Loop capture UI
    juce::TextButton loopButton;
    juce::TextButton loopSettingsButton;
    juce::Label loopIndicatorLabel;
    std::unique_ptr<juce::FileChooser> fileChooser;

    // APVTS attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> pitchAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> pitchFineAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> speedAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> rootNoteAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> hpAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lpAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> resoAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> widthAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StreamstrumentEditor)
};
