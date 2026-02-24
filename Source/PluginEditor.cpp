#include "PluginEditor.h"

//==============================================================================
// DarkThemeLookAndFeel
//==============================================================================
StreamstrumentEditor::DarkThemeLookAndFeel::DarkThemeLookAndFeel()
{
    // Labels
    setColour (juce::Label::textColourId, juce::Colour (0xffcccccc));
    setColour (juce::Label::backgroundColourId, juce::Colours::transparentBlack);

    // TextButton
    setColour (juce::TextButton::buttonColourId, juce::Colour (0xff2a2a40));
    setColour (juce::TextButton::textColourOffId, juce::Colour (0xffcccccc));
    setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xff4ecca3));
    setColour (juce::TextButton::textColourOnId, juce::Colour (0xff1a1a2e));

    // ComboBox
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff222236));
    setColour (juce::ComboBox::textColourId, juce::Colour (0xffcccccc));
    setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff555570));
    setColour (juce::ComboBox::arrowColourId, juce::Colour (0xffcccccc));

    // PopupMenu
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff222236));
    setColour (juce::PopupMenu::textColourId, juce::Colour (0xffcccccc));
    setColour (juce::PopupMenu::highlightedBackgroundColourId, juce::Colour (0xff4ecca3));
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colour (0xff1a1a2e));

    // TextEditor
    setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff222236));
    setColour (juce::TextEditor::textColourId, juce::Colour (0xffcccccc));
    setColour (juce::TextEditor::outlineColourId, juce::Colour (0xff555570));

    // AlertWindow
    setColour (juce::AlertWindow::backgroundColourId, juce::Colour (0xff1a1a2e));
    setColour (juce::AlertWindow::textColourId, juce::Colour (0xffcccccc));
    setColour (juce::AlertWindow::outlineColourId, juce::Colour (0xff555570));
}

//==============================================================================
// TransportButtonLookAndFeel
//==============================================================================
void StreamstrumentEditor::TransportButtonLookAndFeel::drawButtonBackground (
    juce::Graphics& g, juce::Button& button,
    const juce::Colour&, bool isMouseOver, bool isButtonDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced (1.0f);
    bool active = button.getToggleState();

    if (active)
        g.setColour (button.getComponentID() == "loop" ? juce::Colour (0xfffc5185)
                                                        : juce::Colour (0xff4ecca3));
    else if (isButtonDown)
        g.setColour (juce::Colour (0xff555570));
    else if (isMouseOver)
        g.setColour (juce::Colour (0xff3a3a50));
    else
        g.setColour (juce::Colour (0xff2a2a40));

    g.fillRoundedRectangle (bounds, 6.0f);

    auto activeColour = button.getComponentID() == "loop" ? juce::Colour (0xfffc5185)
                                                          : juce::Colour (0xff4ecca3);
    g.setColour (active ? activeColour.brighter (0.2f)
                        : juce::Colour (0xff555570));
    g.drawRoundedRectangle (bounds, 6.0f, 1.0f);
}

void StreamstrumentEditor::TransportButtonLookAndFeel::drawButtonText (
    juce::Graphics& g, juce::TextButton& button,
    bool /*isMouseOver*/, bool /*isButtonDown*/)
{
    bool active = button.getToggleState();
    auto iconColour = active ? juce::Colour (0xff1a1a2e) : juce::Colour (0xffcccccc);
    g.setColour (iconColour);

    auto bounds = button.getLocalBounds().toFloat();
    auto cx = bounds.getCentreX();
    auto cy = bounds.getCentreY();
    auto id = button.getComponentID();

    if (id == "play")
    {
        juce::Path triangle;
        float size = 9.0f;
        triangle.addTriangle (cx - size * 0.5f, cy - size,
                              cx - size * 0.5f, cy + size,
                              cx + size,        cy);
        g.fillPath (triangle);
    }
    else if (id == "stop")
    {
        float size = 8.0f;
        g.fillRect (juce::Rectangle<float> (size * 2.0f, size * 2.0f)
                        .withCentre ({ cx, cy }));
    }
    else if (id == "loop")
    {
        // Filled circle — record button style
        float r = 8.0f;
        g.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);
    }
    else if (id == "settings")
    {
        // Three vertical dots (kebab menu)
        float dotR = 2.0f;
        float spread = 5.0f;
        g.fillEllipse (cx - dotR, cy - spread - dotR, dotR * 2.0f, dotR * 2.0f);
        g.fillEllipse (cx - dotR, cy - dotR, dotR * 2.0f, dotR * 2.0f);
        g.fillEllipse (cx - dotR, cy + spread - dotR, dotR * 2.0f, dotR * 2.0f);
    }
    else if (id == "midi")
    {
        float outerR = 10.0f;
        float dotR   = 2.0f;

        // Outer ring
        g.drawEllipse (cx - outerR, cy - outerR, outerR * 2.0f, outerR * 2.0f, 1.5f);

        // 5 pins in horseshoe arrangement (180°, 225°, 270°/top, 315°, 0°)
        float pinR = outerR * 0.55f;
        for (int i = 0; i < 5; ++i)
        {
            float angle = juce::MathConstants<float>::pi + (i * juce::MathConstants<float>::halfPi / 2.0f);
            float px = cx + std::cos (angle) * pinR;
            float py = cy + std::sin (angle) * pinR;
            g.fillEllipse (px - dotR, py - dotR, dotR * 2.0f, dotR * 2.0f);
        }
    }
}

//==============================================================================
// ResetButtonLookAndFeel
//==============================================================================
void StreamstrumentEditor::ResetButtonLookAndFeel::drawButtonBackground (
    juce::Graphics& g, juce::Button& button,
    const juce::Colour&, bool isMouseOver, bool isButtonDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced (1.0f);

    if (isButtonDown)
        g.setColour (juce::Colour (0xff555570));
    else if (isMouseOver)
        g.setColour (juce::Colour (0xff3a3a50));
    else
        g.setColour (juce::Colour (0xff2a2a40));

    g.fillRoundedRectangle (bounds, 4.0f);
    g.setColour (juce::Colour (0xff555570));
    g.drawRoundedRectangle (bounds, 4.0f, 1.0f);
}

void StreamstrumentEditor::ResetButtonLookAndFeel::drawButtonText (
    juce::Graphics& g, juce::TextButton& button,
    bool /*isMouseOver*/, bool /*isButtonDown*/)
{
    // Circular arrow (reset) icon — SVG path from a standard CCW reset arrow
    static const juce::Path icon = juce::Drawable::parseSVGPath (
        "M12 5V1L7 6l5 5V7c3.31 0 6 2.69 6 6s-2.69 6-6 6-6-2.69-6-6H4c0 4.42 3.58 8 8 8s8-3.58 8-8-3.58-8-8-8z");

    auto bounds = button.getLocalBounds().toFloat().reduced (5.0f);
    auto iconBounds = icon.getBounds();

    // Scale to fit the button, preserving aspect ratio
    float scale = juce::jmin (bounds.getWidth()  / iconBounds.getWidth(),
                              bounds.getHeight() / iconBounds.getHeight());

    auto transform = juce::AffineTransform::translation (-iconBounds.getCentreX(),
                                                         -iconBounds.getCentreY())
                         .scaled (scale)
                         .translated (bounds.getCentreX(), bounds.getCentreY());

    g.setColour (juce::Colour (0xffcccccc));
    g.fillPath (icon, transform);
}

//==============================================================================
// SliderLookAndFeel
//==============================================================================
void StreamstrumentEditor::SliderLookAndFeel::drawLinearSlider (
    juce::Graphics& g, int x, int y, int width, int height,
    float sliderPos, float /*minSliderPos*/, float /*maxSliderPos*/,
    juce::Slider::SliderStyle, juce::Slider&)
{
    float padL = 6.0f;
    float padR = 10.0f;
    auto trackX = (float) x + padL;
    auto trackW = (float) width - padL - padR;
    auto trackY = (float) y + (float) height * 0.5f;
    float trackHeight = 8.0f;
    float radius = trackHeight * 0.5f;

    // Background track
    g.setColour (juce::Colour (0xff2a2a40));
    g.fillRoundedRectangle (trackX, trackY - radius, trackW, trackHeight, radius);

    // Filled track (clamped to background bounds)
    auto fillWidth = juce::jmin (sliderPos - trackX, trackW);
    if (fillWidth > 0.0f)
    {
        g.setColour (juce::Colour (0xff4ecca3));
        g.fillRoundedRectangle (trackX, trackY - radius, fillWidth, trackHeight, radius);
    }
}

int StreamstrumentEditor::SliderLookAndFeel::getSliderThumbRadius (juce::Slider&)
{
    return 0;
}

juce::Label* StreamstrumentEditor::SliderLookAndFeel::createSliderTextBox (juce::Slider& slider)
{
    auto* label = juce::LookAndFeel_V4::createSliderTextBox (slider);
    label->setColour (juce::Label::textColourId, juce::Colour (0xffcccccc));
    label->setColour (juce::Label::backgroundColourId, juce::Colour (0xff222236));
    label->setColour (juce::Label::outlineColourId, juce::Colour (0xff555570));
    label->setColour (juce::TextEditor::textColourId, juce::Colour (0xffcccccc));
    label->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff222236));
    label->setColour (juce::TextEditor::outlineColourId, juce::Colour (0xff555570));
    return label;
}

//==============================================================================
// StreamstrumentEditor
//==============================================================================
StreamstrumentEditor::StreamstrumentEditor (StreamstrumentProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    setLookAndFeel (&darkThemeLF);

    // Stream selector
    streamLabel.setText ("Stream:", juce::dontSendNotification);
    streamLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (streamLabel);

    rebuildStreamSelector();
    streamSelector.onChange = [this]
    {
        auto selected = streamSelector.getSelectedId() - 1;
        processorRef.setCurrentPresetIndex (selected);
    };
    addAndMakeVisible (streamSelector);

    addStreamButton.setButtonText ("+");
    addStreamButton.onClick = [this] { showAddStreamDialog(); };
    addAndMakeVisible (addStreamButton);

    removeStreamButton.setButtonText ("-");
    removeStreamButton.onClick = [this]
    {
        auto index = streamSelector.getSelectedId() - 1;
        if (processorRef.isCustomPreset (index))
        {
            processorRef.removeCustomPreset (index);
            rebuildStreamSelector();
            streamSelector.setSelectedId (processorRef.getCurrentPresetIndex() + 1, juce::dontSendNotification);
        }
    };
    addAndMakeVisible (removeStreamButton);

    // Transport-style mode buttons
    playButton.setComponentID ("play");
    stopButton.setComponentID ("stop");
    loopButton.setComponentID ("loop");
    loopSettingsButton.setComponentID ("settings");
    midiButton.setComponentID ("midi");

    for (auto* btn : { &playButton, &stopButton, &loopButton, &loopSettingsButton, &midiButton })
    {
        btn->setClickingTogglesState (false);
        btn->setLookAndFeel (&transportLF);
        addAndMakeVisible (btn);
    }

    playButton.onClick = [this] { onModeButtonClicked (0); };
    stopButton.onClick = [this] { onModeButtonClicked (1); };
    midiButton.onClick = [this] { onModeButtonClicked (2); };
    loopButton.onClick = [this] { processorRef.requestLoopToggle(); };
    loopSettingsButton.onClick = [this] { showLoopSettingsPopup(); };

    // Volume slider
    volumeLabel.setText ("Volume:", juce::dontSendNotification);
    volumeLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (volumeLabel);

    volumeSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    volumeSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 65, 20);
    volumeSlider.setRange (0.0, 1.0, 0.01);
    addAndMakeVisible (volumeSlider);

    // Pitch slider
    pitchLabel.setText ("Pitch:", juce::dontSendNotification);
    pitchLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (pitchLabel);

    pitchSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    pitchSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 65, 20);
    pitchSlider.setRange (-72.0, 72.0, 1.0);
    pitchSlider.setTextValueSuffix ("st");
    addAndMakeVisible (pitchSlider);

    pitchResetButton.setLookAndFeel (&resetLF);
    pitchResetButton.onClick = [this]
    {
        auto* param = processorRef.apvts.getParameter ("pitchShift");
        param->setValueNotifyingHost (param->convertTo0to1 (0.0f));
    };
    addAndMakeVisible (pitchResetButton);

    // Fine pitch slider
    pitchFineLabel.setText ("Fine:", juce::dontSendNotification);
    pitchFineLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (pitchFineLabel);

    pitchFineSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    pitchFineSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 65, 20);
    pitchFineSlider.setRange (-1.0, 1.0, 0.1);
    pitchFineSlider.setTextValueSuffix ("st");
    addAndMakeVisible (pitchFineSlider);

    pitchFineResetButton.setLookAndFeel (&resetLF);
    pitchFineResetButton.onClick = [this]
    {
        auto* param = processorRef.apvts.getParameter ("pitchFine");
        param->setValueNotifyingHost (param->convertTo0to1 (0.0f));
    };
    addAndMakeVisible (pitchFineResetButton);

    // Speed slider
    speedLabel.setText ("Speed:", juce::dontSendNotification);
    speedLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (speedLabel);

    speedSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    speedSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 65, 20);
    speedSlider.setRange (0.0625, 2.0, 0.001);
    speedSlider.setTextValueSuffix ("x");
    addAndMakeVisible (speedSlider);

    speedResetButton.setLookAndFeel (&resetLF);
    speedResetButton.onClick = [this]
    {
        auto* param = processorRef.apvts.getParameter ("timeStretch");
        param->setValueNotifyingHost (param->convertTo0to1 (1.0f));
    };
    addAndMakeVisible (speedResetButton);

    // HP cutoff slider
    hpLabel.setText ("HP:", juce::dontSendNotification);
    hpLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (hpLabel);

    hpSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    hpSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 65, 20);
    hpSlider.setRange (20.0, 20000.0, 0.1);
    hpSlider.setTextValueSuffix (" Hz");
    hpSlider.setSkewFactorFromMidPoint (1000.0);
    addAndMakeVisible (hpSlider);

    hpResetButton.setLookAndFeel (&resetLF);
    hpResetButton.onClick = [this]
    {
        auto* param = processorRef.apvts.getParameter ("hpCutoff");
        param->setValueNotifyingHost (param->convertTo0to1 (20.0f));
    };
    addAndMakeVisible (hpResetButton);

    // LP cutoff slider
    lpLabel.setText ("LP:", juce::dontSendNotification);
    lpLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (lpLabel);

    lpSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    lpSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 65, 20);
    lpSlider.setRange (20.0, 20000.0, 0.1);
    lpSlider.setTextValueSuffix (" Hz");
    lpSlider.setSkewFactorFromMidPoint (1000.0);
    addAndMakeVisible (lpSlider);

    lpResetButton.setLookAndFeel (&resetLF);
    lpResetButton.onClick = [this]
    {
        auto* param = processorRef.apvts.getParameter ("lpCutoff");
        param->setValueNotifyingHost (param->convertTo0to1 (20000.0f));
    };
    addAndMakeVisible (lpResetButton);

    // Resonance slider
    resoLabel.setText ("Reso:", juce::dontSendNotification);
    resoLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (resoLabel);

    resoSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    resoSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 65, 20);
    resoSlider.setRange (0.0, 1.0, 0.01);
    addAndMakeVisible (resoSlider);

    resoResetButton.setLookAndFeel (&resetLF);
    resoResetButton.onClick = [this]
    {
        auto* param = processorRef.apvts.getParameter ("filterResonance");
        param->setValueNotifyingHost (param->convertTo0to1 (0.0f));
    };
    addAndMakeVisible (resoResetButton);

    // Width slider
    widthLabel.setText ("Width:", juce::dontSendNotification);
    widthLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (widthLabel);

    widthSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    widthSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 65, 20);
    widthSlider.setRange (0.0, 2.0, 0.01);
    addAndMakeVisible (widthSlider);

    widthResetButton.setLookAndFeel (&resetLF);
    widthResetButton.onClick = [this]
    {
        auto* param = processorRef.apvts.getParameter ("stereoWidth");
        param->setValueNotifyingHost (param->convertTo0to1 (1.0f));
    };
    addAndMakeVisible (widthResetButton);

    // Root note slider
    rootNoteLabel.setText ("Root:", juce::dontSendNotification);
    rootNoteLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (rootNoteLabel);

    rootNoteSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    rootNoteSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 65, 20);
    rootNoteSlider.setRange (0.0, 127.0, 1.0);
    addAndMakeVisible (rootNoteSlider);

    // Loop indicator label
    loopIndicatorLabel.setText ("", juce::dontSendNotification);
    loopIndicatorLabel.setFont (juce::FontOptions (14.0f, juce::Font::bold));
    loopIndicatorLabel.setColour (juce::Label::textColourId, juce::Colour (0xffe8c547));
    loopIndicatorLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (loopIndicatorLabel);

    // Status label
    statusLabel.setText ("Disconnected", juce::dontSendNotification);
    statusLabel.setJustificationType (juce::Justification::centredLeft);
    statusLabel.setFont (juce::FontOptions (14.0f));
    addAndMakeVisible (statusLabel);

    // Apply slider LookAndFeel
    for (auto* s : { &volumeSlider, &pitchSlider, &pitchFineSlider, &speedSlider,
                     &rootNoteSlider, &hpSlider, &lpSlider, &resoSlider, &widthSlider })
        s->setLookAndFeel (&sliderLF);

    // APVTS attachments
    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "volume", volumeSlider);
    pitchAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "pitchShift", pitchSlider);
    pitchFineAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "pitchFine", pitchFineSlider);
    speedAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "timeStretch", speedSlider);
    rootNoteAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "midiRootNote", rootNoteSlider);
    hpAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "hpCutoff", hpSlider);
    lpAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "lpCutoff", lpSlider);
    resoAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "filterResonance", resoSlider);
    widthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "stereoWidth", widthSlider);

    updateModeButtons();
    updateMidiControlsVisibility();
    startTimerHz (10);
}

StreamstrumentEditor::~StreamstrumentEditor()
{
    setLookAndFeel (nullptr);
    stopTimer();
    for (auto* btn : { &playButton, &stopButton, &loopButton, &loopSettingsButton, &midiButton })
        btn->setLookAndFeel (nullptr);
    for (auto* btn : { &pitchResetButton, &pitchFineResetButton, &speedResetButton,
                       &hpResetButton, &lpResetButton, &resoResetButton, &widthResetButton })
        btn->setLookAndFeel (nullptr);
    for (auto* s : { &volumeSlider, &pitchSlider, &pitchFineSlider, &speedSlider,
                     &rootNoteSlider, &hpSlider, &lpSlider, &resoSlider, &widthSlider })
        s->setLookAndFeel (nullptr);
}

void StreamstrumentEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff1a1a2e));

    g.setColour (juce::Colour (0xffe2e2e2));
    g.setFont (juce::FontOptions (22.0f, juce::Font::bold));
    g.drawText ("Streamstrument", getLocalBounds().removeFromTop (40),
                juce::Justification::centred, true);
}

void StreamstrumentEditor::resized()
{
    auto area = getLocalBounds().reduced (16);
    area.removeFromTop (36);  // Title space

    auto rowHeight = 28;
    auto labelWidth = 70;
    auto spacing = 8;

    // Transport buttons row: [Play] [Stop] [MIDI] [Loop][Gear]
    auto modeRow = area.removeFromTop (36);
    auto gearWidth = 28;
    auto buttonWidth = (modeRow.getWidth() - spacing * 3 - gearWidth) / 4;
    playButton.setBounds (modeRow.removeFromLeft (buttonWidth));
    modeRow.removeFromLeft (spacing);
    stopButton.setBounds (modeRow.removeFromLeft (buttonWidth));
    modeRow.removeFromLeft (spacing);
    midiButton.setBounds (modeRow.removeFromLeft (buttonWidth));
    modeRow.removeFromLeft (spacing);
    loopButton.setBounds (modeRow.removeFromLeft (buttonWidth));
    loopSettingsButton.setBounds (modeRow);

    area.removeFromTop (spacing);

    // Stream selector row
    auto streamRow = area.removeFromTop (rowHeight);
    streamLabel.setBounds (streamRow.removeFromLeft (labelWidth));
    streamRow.removeFromLeft (spacing);
    removeStreamButton.setBounds (streamRow.removeFromRight (28));
    streamRow.removeFromRight (4);
    addStreamButton.setBounds (streamRow.removeFromRight (28));
    streamRow.removeFromRight (4);
    streamSelector.setBounds (streamRow);

    area.removeFromTop (spacing);

    // Volume row
    auto volumeRow = area.removeFromTop (rowHeight);
    volumeLabel.setBounds (volumeRow.removeFromLeft (labelWidth));
    volumeRow.removeFromLeft (spacing);
    volumeRow.removeFromLeft (28); // align with rows that have reset buttons
    volumeSlider.setBounds (volumeRow);

    area.removeFromTop (spacing);

    // Pitch row
    auto pitchRow = area.removeFromTop (rowHeight);
    pitchLabel.setBounds (pitchRow.removeFromLeft (labelWidth));
    pitchRow.removeFromLeft (spacing);
    pitchResetButton.setBounds (pitchRow.removeFromLeft (24));
    pitchRow.removeFromLeft (4);
    pitchSlider.setBounds (pitchRow);

    area.removeFromTop (spacing);

    // Fine pitch row
    auto fineRow = area.removeFromTop (rowHeight);
    pitchFineLabel.setBounds (fineRow.removeFromLeft (labelWidth));
    fineRow.removeFromLeft (spacing);
    pitchFineResetButton.setBounds (fineRow.removeFromLeft (24));
    fineRow.removeFromLeft (4);
    pitchFineSlider.setBounds (fineRow);

    area.removeFromTop (spacing);

    // Speed row
    auto speedRow = area.removeFromTop (rowHeight);
    speedLabel.setBounds (speedRow.removeFromLeft (labelWidth));
    speedRow.removeFromLeft (spacing);
    speedResetButton.setBounds (speedRow.removeFromLeft (24));
    speedRow.removeFromLeft (4);
    speedSlider.setBounds (speedRow);

    area.removeFromTop (spacing);

    // HP cutoff row
    auto hpRow = area.removeFromTop (rowHeight);
    hpLabel.setBounds (hpRow.removeFromLeft (labelWidth));
    hpRow.removeFromLeft (spacing);
    hpResetButton.setBounds (hpRow.removeFromLeft (24));
    hpRow.removeFromLeft (4);
    hpSlider.setBounds (hpRow);

    area.removeFromTop (spacing);

    // LP cutoff row
    auto lpRow = area.removeFromTop (rowHeight);
    lpLabel.setBounds (lpRow.removeFromLeft (labelWidth));
    lpRow.removeFromLeft (spacing);
    lpResetButton.setBounds (lpRow.removeFromLeft (24));
    lpRow.removeFromLeft (4);
    lpSlider.setBounds (lpRow);

    area.removeFromTop (spacing);

    // Resonance row
    auto resoRow = area.removeFromTop (rowHeight);
    resoLabel.setBounds (resoRow.removeFromLeft (labelWidth));
    resoRow.removeFromLeft (spacing);
    resoResetButton.setBounds (resoRow.removeFromLeft (24));
    resoRow.removeFromLeft (4);
    resoSlider.setBounds (resoRow);

    area.removeFromTop (spacing);

    // Width row
    auto widthRow = area.removeFromTop (rowHeight);
    widthLabel.setBounds (widthRow.removeFromLeft (labelWidth));
    widthRow.removeFromLeft (spacing);
    widthResetButton.setBounds (widthRow.removeFromLeft (24));
    widthRow.removeFromLeft (4);
    widthSlider.setBounds (widthRow);

    area.removeFromTop (spacing);

    // Root note row (MIDI mode only)
    if (rootNoteSlider.isVisible())
    {
        auto rootRow = area.removeFromTop (rowHeight);
        rootNoteLabel.setBounds (rootRow.removeFromLeft (labelWidth));
        rootRow.removeFromLeft (spacing);
        rootRow.removeFromLeft (28); // align with sliders above (R button + gap space)
        rootNoteSlider.setBounds (rootRow);

        area.removeFromTop (spacing);
    }

    // Status row with loop indicator
    auto statusRow = area.removeFromTop (rowHeight);
    loopIndicatorLabel.setBounds (statusRow.removeFromRight (80));
    statusLabel.setBounds (statusRow);
}

void StreamstrumentEditor::timerCallback()
{
    auto state = processorRef.getStreamState();
    auto bufferedSamples = processorRef.getBufferedSamples();

    auto stateStr = getStateString (state);

    if (state == RadioStreamManager::State::Connecting)
    {
        auto retry = processorRef.getRetryCount();
        if (retry > 0)
            stateStr = juce::String::formatted ("Reconnecting... (%d/%d)",
                                                 retry, RadioStreamManager::maxRetries);
    }

    if (state == RadioStreamManager::State::Streaming || state == RadioStreamManager::State::Buffering)
    {
        auto sampleRate = processorRef.getSampleRate();
        auto bufferedSeconds = sampleRate > 0 ? static_cast<double> (bufferedSamples) / sampleRate : 0.0;
        stateStr += juce::String::formatted (" (%.1fs buffered)", bufferedSeconds);
    }

    statusLabel.setText (stateStr, juce::dontSendNotification);

    // Loop state
    auto looping = processorRef.isLoopActive();
    loopButton.setToggleState (looping, juce::dontSendNotification);
    loopIndicatorLabel.setText (looping ? "LOOPING" : "",
                                juce::dontSendNotification);

    // Sync stream selector with processor (handles external changes like state restore)
    auto currentIdx = processorRef.getCurrentPresetIndex();
    if (streamSelector.getSelectedId() != currentIdx + 1)
    {
        if (streamSelector.getNumItems() != processorRef.getTotalPresetCount())
            rebuildStreamSelector();
        else
            streamSelector.setSelectedId (currentIdx + 1, juce::dontSendNotification);
    }
    removeStreamButton.setEnabled (processorRef.isCustomPreset (currentIdx));

    updateModeButtons();
    updateMidiControlsVisibility();

    // Color the status label based on state
    switch (state)
    {
        case RadioStreamManager::State::Streaming:
            statusLabel.setColour (juce::Label::textColourId, juce::Colour (0xff4ecca3));
            break;
        case RadioStreamManager::State::Buffering:
        case RadioStreamManager::State::Connecting:
            statusLabel.setColour (juce::Label::textColourId, juce::Colour (0xffe8c547));
            break;
        case RadioStreamManager::State::Error:
            statusLabel.setColour (juce::Label::textColourId, juce::Colour (0xfffc5185));
            break;
        case RadioStreamManager::State::Disconnected:
            statusLabel.setColour (juce::Label::textColourId, juce::Colour (0xff888888));
            break;
    }
}

juce::String StreamstrumentEditor::getStateString (RadioStreamManager::State state) const
{
    switch (state)
    {
        case RadioStreamManager::State::Disconnected: return "Disconnected";
        case RadioStreamManager::State::Connecting:   return "Connecting...";
        case RadioStreamManager::State::Buffering:    return "Buffering...";
        case RadioStreamManager::State::Streaming:    return "Streaming";
        case RadioStreamManager::State::Error:        return "Connection Error";
    }
    return "Unknown";
}

void StreamstrumentEditor::onModeButtonClicked (int mode)
{
    auto* param = processorRef.apvts.getParameter ("playbackMode");
    param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (mode)));
    updateModeButtons();
}

void StreamstrumentEditor::updateModeButtons()
{
    auto* param = processorRef.apvts.getRawParameterValue ("playbackMode");
    int currentMode = juce::roundToInt (param->load());

    playButton.setToggleState (currentMode == 0, juce::dontSendNotification);
    stopButton.setToggleState (currentMode == 1, juce::dontSendNotification);
    midiButton.setToggleState (currentMode == 2, juce::dontSendNotification);
}

void StreamstrumentEditor::updateMidiControlsVisibility()
{
    auto* param = processorRef.apvts.getRawParameterValue ("playbackMode");
    bool isMidi = juce::roundToInt (param->load()) == 2;

    rootNoteLabel.setVisible (isMidi);
    rootNoteSlider.setVisible (isMidi);

    setSize (440, isMidi ? 488 : 452);
}

void StreamstrumentEditor::showLoopSettingsPopup()
{
    juce::PopupMenu menu;

    // --- Loop section ---

    // Capture Length submenu
    juce::PopupMenu lengthMenu;
    auto currentLength = static_cast<int> (processorRef.apvts.getRawParameterValue ("loopCaptureLength")->load());
    for (int len : { 1, 2, 3, 5, 10, 15, 20, 30 })
        lengthMenu.addItem (len + 1000, juce::String (len) + "s", true, len == currentLength);
    menu.addSubMenu ("Capture Length: " + juce::String (currentLength) + "s", lengthMenu);

    // Keep Stream toggle
    auto keepStream = processorRef.apvts.getRawParameterValue ("loopKeepStream")->load() >= 0.5f;
    menu.addItem (2000, "Keep Stream Connected", true, keepStream);

    // Loop Toggle MIDI CC submenu
    juce::PopupMenu loopCCMenu;
    auto currentLoopCC = static_cast<int> (processorRef.apvts.getRawParameterValue ("loopToggleCC")->load());
    for (int cc = 0; cc <= 127; ++cc)
        loopCCMenu.addItem (cc + 3000, "CC " + juce::String (cc), true, cc == currentLoopCC);
    menu.addSubMenu ("Loop Toggle MIDI CC: " + juce::String (currentLoopCC), loopCCMenu);

    menu.addSeparator();
    menu.addItem (4000, "Save Loop...", processorRef.isLoopActive());
    menu.addItem (4001, "Load Loop...");

    // --- Stream Control section ---
    menu.addSeparator();

    // Program Change Stream Select toggle
    auto pcEnabled = processorRef.apvts.getRawParameterValue ("streamSelectPC")->load() >= 0.5f;
    menu.addItem (5000, "Program Change Stream Select", true, pcEnabled);

    // Stream Prev/Next MIDI CC submenu
    juce::PopupMenu prevNextCCMenu;
    auto currentPrevNextCC = static_cast<int> (processorRef.apvts.getRawParameterValue ("streamPrevNextCC")->load());
    for (int cc = 0; cc <= 127; ++cc)
        prevNextCCMenu.addItem (cc + 6000, "CC " + juce::String (cc), true, cc == currentPrevNextCC);
    menu.addSubMenu ("Stream Prev/Next MIDI CC: " + juce::String (currentPrevNextCC), prevNextCCMenu);

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (loopSettingsButton),
        [this] (int result)
        {
            if (result >= 1000 && result < 2000)
            {
                auto* param = processorRef.apvts.getParameter ("loopCaptureLength");
                param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (result - 1000)));
            }
            else if (result == 2000)
            {
                auto* param = processorRef.apvts.getParameter ("loopKeepStream");
                auto current = param->getValue() >= 0.5f;
                param->setValueNotifyingHost (current ? 0.0f : 1.0f);
            }
            else if (result >= 3000 && result < 4000)
            {
                auto* param = processorRef.apvts.getParameter ("loopToggleCC");
                param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (result - 3000)));
            }
            else if (result == 4000)
            {
                saveLoop();
            }
            else if (result == 4001)
            {
                loadLoop();
            }
            else if (result == 5000)
            {
                auto* param = processorRef.apvts.getParameter ("streamSelectPC");
                auto current = param->getValue() >= 0.5f;
                param->setValueNotifyingHost (current ? 0.0f : 1.0f);
            }
            else if (result >= 6000 && result < 7000)
            {
                auto* param = processorRef.apvts.getParameter ("streamPrevNextCC");
                param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (result - 6000)));
            }
        });
}

void StreamstrumentEditor::rebuildStreamSelector()
{
    streamSelector.clear (juce::dontSendNotification);
    auto total = processorRef.getTotalPresetCount();
    for (int i = 0; i < total; ++i)
        streamSelector.addItem (processorRef.getPresetName (i), i + 1);
    streamSelector.setSelectedId (processorRef.getCurrentPresetIndex() + 1, juce::dontSendNotification);
}

static juce::String sanitisePresetName (const juce::String& raw)
{
    juce::String result;
    for (int i = 0; i < raw.length() && result.length() < 64; ++i)
    {
        auto c = raw[i];
        if (c < ' ')           continue;  // control characters
        if (c == '<')          continue;
        if (c == '>')          continue;
        if (c == '&')          continue;
        if (c == '"')          continue;
        if (c == '\'')         continue;
        result += c;
    }
    return result.trim();
}

static bool isValidStreamUrl (const juce::String& url)
{
    if (! url.startsWithIgnoreCase ("http://")
        && ! url.startsWithIgnoreCase ("https://"))
        return false;

    auto afterScheme = url.fromFirstOccurrenceOf ("://", false, true);
    if (afterScheme.isEmpty())
        return false;

    // Extract host (up to first / or end)
    auto host = afterScheme.upToFirstOccurrenceOf ("/", false, false);

    // Strip port if present
    if (host.contains (":"))
        host = host.upToFirstOccurrenceOf (":", false, false);

    // Host must contain at least one dot with content on both sides
    if (! host.contains ("."))
        return false;

    auto beforeDot = host.upToFirstOccurrenceOf (".", false, false);
    auto afterDot  = host.fromLastOccurrenceOf (".", false, false);
    if (beforeDot.isEmpty() || afterDot.isEmpty())
        return false;

    // No whitespace allowed
    if (url.containsChar (' ') || url.containsChar ('\t'))
        return false;

    return true;
}

void StreamstrumentEditor::showAddStreamDialog()
{
    auto* aw = new juce::AlertWindow ("Add Stream", "Enter stream details:", juce::MessageBoxIconType::NoIcon);
    aw->setLookAndFeel (&darkThemeLF);
    aw->addTextEditor ("name", "", "Name:");
    aw->addTextEditor ("url", "https://", "URL:");
    aw->addButton ("Add", 1);
    aw->addButton ("Cancel", 0);
    aw->enterModalState (true, juce::ModalCallbackFunction::create ([this, aw] (int result)
    {
        if (result == 1)
        {
            auto name = sanitisePresetName (aw->getTextEditorContents ("name"));
            auto url  = aw->getTextEditorContents ("url").trim();

            if (name.isEmpty())
            {
                juce::AlertWindow::showMessageBoxAsync (
                    juce::MessageBoxIconType::WarningIcon,
                    "Invalid Name",
                    "Please enter a valid stream name.",
                    {}, this);
            }
            else if (! isValidStreamUrl (url))
            {
                juce::AlertWindow::showMessageBoxAsync (
                    juce::MessageBoxIconType::WarningIcon,
                    "Invalid URL",
                    "URL must start with http:// or https:// and contain a valid host.",
                    {}, this);
            }
            else
            {
                processorRef.addCustomPreset (name, url);
                rebuildStreamSelector();
                streamSelector.setSelectedId (processorRef.getTotalPresetCount(), juce::sendNotificationAsync);
            }
        }
        delete aw;
    }));
}

void StreamstrumentEditor::saveLoop()
{
    fileChooser = std::make_unique<juce::FileChooser> ("Save Loop...", juce::File{}, "*.wav");

    fileChooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles,
        [this] (const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file == juce::File{})
                return;

            // Ensure .wav extension
            if (! file.hasFileExtension ("wav"))
                file = file.withFileExtension ("wav");

            auto sampleRate = processorRef.getLoopSampleRate();
            auto numChannels = processorRef.getLoopNumChannels();
            auto loopLength = processorRef.getLoopLength();
            auto& loopBuffer = processorRef.getLoopBuffer();

            std::unique_ptr<juce::OutputStream> stream (new juce::FileOutputStream (file));
            if (auto* fos = dynamic_cast<juce::FileOutputStream*> (stream.get()))
            {
                if (! fos->openedOk())
                    return;
                fos->setPosition (0);
                fos->truncate();
            }

            juce::WavAudioFormat wavFormat;
            auto options = juce::AudioFormatWriterOptions()
                               .withSampleRate (sampleRate)
                               .withNumChannels (numChannels)
                               .withBitsPerSample (24);

            if (auto writer = wavFormat.createWriterFor (stream, options))
                writer->writeFromAudioSampleBuffer (loopBuffer, 0, loopLength);
        });
}

void StreamstrumentEditor::loadLoop()
{
    fileChooser = std::make_unique<juce::FileChooser> ("Load Loop...", juce::File{}, "*.wav;*.aiff;*.flac;*.mp3;*.m4a");

    fileChooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [this] (const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file == juce::File{})
                return;

            juce::AudioFormatManager formatManager;
            formatManager.registerBasicFormats();

            std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (file));
            if (reader == nullptr)
                return;

            auto fileSamples = static_cast<int> (reader->lengthInSamples);
            auto fileChannels = static_cast<int> (reader->numChannels);
            auto fileSampleRate = reader->sampleRate;
            auto hostSampleRate = processorRef.getSampleRate();

            // Read file into buffer
            juce::AudioBuffer<float> fileBuffer (fileChannels, fileSamples);
            reader->read (&fileBuffer, 0, fileSamples, 0, true, true);

            // Resample if needed
            if (std::abs (fileSampleRate - hostSampleRate) > 1.0)
            {
                double ratio = fileSampleRate / hostSampleRate;
                auto outputLength = static_cast<int> (fileSamples / ratio);
                juce::AudioBuffer<float> resampledBuffer (fileChannels, outputLength);

                for (int ch = 0; ch < fileChannels; ++ch)
                {
                    juce::LagrangeInterpolator interpolator;
                    interpolator.process (ratio,
                                          fileBuffer.getReadPointer (ch),
                                          resampledBuffer.getWritePointer (ch),
                                          outputLength);
                }

                processorRef.stageLoopForLoad (resampledBuffer, outputLength);
            }
            else
            {
                processorRef.stageLoopForLoad (fileBuffer, fileSamples);
            }
        });
}
