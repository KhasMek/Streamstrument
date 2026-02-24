#include "PluginProcessor.h"
#include "PluginEditor.h"

StreamstrumentProcessor::StreamstrumentProcessor()
    : AudioProcessor (BusesProperties()
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
    apvts.addParameterListener ("playbackMode", this);
    apvts.addParameterListener ("volume", this);
    apvts.addParameterListener ("pitchShift", this);
    apvts.addParameterListener ("pitchFine", this);
    apvts.addParameterListener ("timeStretch", this);
    apvts.addParameterListener ("midiRootNote", this);
    apvts.addParameterListener ("hpCutoff", this);
    apvts.addParameterListener ("lpCutoff", this);
    apvts.addParameterListener ("filterResonance", this);
    apvts.addParameterListener ("stereoWidth", this);
    apvts.addParameterListener ("loopCaptureLength", this);
    apvts.addParameterListener ("loopKeepStream", this);
    apvts.addParameterListener ("loopToggleCC", this);
    apvts.addParameterListener ("streamSelectPC", this);
    apvts.addParameterListener ("streamPrevNextCC", this);

    streamManager.setListener (this);

    loadCustomPresetsFromDisk();
}

StreamstrumentProcessor::~StreamstrumentProcessor()
{
    apvts.removeParameterListener ("playbackMode", this);
    apvts.removeParameterListener ("volume", this);
    apvts.removeParameterListener ("pitchShift", this);
    apvts.removeParameterListener ("pitchFine", this);
    apvts.removeParameterListener ("timeStretch", this);
    apvts.removeParameterListener ("midiRootNote", this);
    apvts.removeParameterListener ("hpCutoff", this);
    apvts.removeParameterListener ("lpCutoff", this);
    apvts.removeParameterListener ("filterResonance", this);
    apvts.removeParameterListener ("stereoWidth", this);
    apvts.removeParameterListener ("loopCaptureLength", this);
    apvts.removeParameterListener ("loopKeepStream", this);
    apvts.removeParameterListener ("loopToggleCC", this);
    apvts.removeParameterListener ("streamSelectPC", this);
    apvts.removeParameterListener ("streamPrevNextCC", this);
}

juce::AudioProcessorValueTreeState::ParameterLayout StreamstrumentProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("playbackMode", 1),
        "Playback Mode",
        juce::StringArray { "Play", "Stop", "MIDI" },
        0));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("volume", 1),
        "Volume",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f),
        0.8f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("pitchShift", 1),
        "Pitch Shift",
        juce::NormalisableRange<float> (-72.0f, 72.0f, 1.0f),
        0.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("pitchFine", 1),
        "Pitch Fine",
        juce::NormalisableRange<float> (-1.0f, 1.0f, 0.1f),
        0.0f));

    {
        auto speedRange = juce::NormalisableRange<float> (0.0625f, 2.0f, 0.001f);
        speedRange.setSkewForCentre (1.0f);
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID ("timeStretch", 1),
            "Time Stretch",
            speedRange,
            1.0f));
    }

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("midiRootNote", 1),
        "MIDI Root Note",
        juce::NormalisableRange<float> (0.0f, 127.0f, 1.0f),
        60.0f));

    {
        auto hpRange = juce::NormalisableRange<float> (20.0f, 20000.0f, 0.1f);
        hpRange.setSkewForCentre (1000.0f);
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID ("hpCutoff", 1),
            "HP Cutoff",
            hpRange,
            20.0f));
    }

    {
        auto lpRange = juce::NormalisableRange<float> (20.0f, 20000.0f, 0.1f);
        lpRange.setSkewForCentre (1000.0f);
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID ("lpCutoff", 1),
            "LP Cutoff",
            lpRange,
            20000.0f));
    }

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("filterResonance", 1),
        "Filter Resonance",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f),
        0.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("stereoWidth", 1),
        "Stereo Width",
        juce::NormalisableRange<float> (0.0f, 2.0f, 0.01f),
        1.0f));

    params.push_back (std::make_unique<juce::AudioParameterInt> (
        juce::ParameterID ("loopCaptureLength", 1),
        "Loop Capture Length",
        1, 30, 10));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("loopKeepStream", 1),
        "Loop Keep Stream",
        true));

    params.push_back (std::make_unique<juce::AudioParameterInt> (
        juce::ParameterID ("loopToggleCC", 1),
        "Loop Toggle MIDI CC",
        0, 127, 1));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("streamSelectPC", 1),
        "Program Change Stream Select",
        true));

    params.push_back (std::make_unique<juce::AudioParameterInt> (
        juce::ParameterID ("streamPrevNextCC", 1),
        "Stream Prev/Next MIDI CC",
        0, 127, 2));

    return { params.begin(), params.end() };
}

void StreamstrumentProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    streamManager.prepareToPlay (sampleRate, samplesPerBlock);
    currentVolume = targetVolume.load();

    stretcher = std::make_unique<RubberBand::RubberBandStretcher> (
        (size_t) sampleRate,
        2,
        RubberBand::RubberBandStretcher::OptionProcessRealTime
            | RubberBand::RubberBandStretcher::OptionEngineFiner
            | RubberBand::RubberBandStretcher::OptionThreadingNever
            | RubberBand::RubberBandStretcher::OptionFormantPreserved);

    stretcher->setMaxProcessSize ((size_t) samplesPerBlock * 4);

    stretchInBuffer.setSize (2, samplesPerBlock * 4);

    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, 2 };
    hpFilter.prepare (spec);
    hpFilter.setType (juce::dsp::StateVariableTPTFilterType::highpass);
    lpFilter.prepare (spec);
    lpFilter.setType (juce::dsp::StateVariableTPTFilterType::lowpass);

    loopCapture.prepare (sampleRate, 2);

    connectToCurrentPreset();
}

void StreamstrumentProcessor::releaseResources()
{
    streamManager.releaseResources();
    stretcher.reset();
    hpFilter.reset();
    lpFilter.reset();
    loopCapture.reset();
    loopActive.store (false);
}

bool StreamstrumentProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return true;
}

void StreamstrumentProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    auto numSamples = buffer.getNumSamples();

    // Clear output
    for (int ch = 0; ch < totalNumOutputChannels; ++ch)
        buffer.clear (ch, 0, numSamples);

    // Process MIDI for gate control
    auto mode = playbackMode.load();

    if (mode == 2) // MIDI
    {
        for (const auto metadata : midiMessages)
        {
            auto msg = metadata.getMessage();
            if (msg.isNoteOn())
            {
                auto note = msg.getNoteNumber();

                // Add to note stack (remove first if re-trigger)
                for (int i = 0; i < numHeldNotes; ++i)
                {
                    if (heldNotes[i] == note)
                    {
                        std::memmove (&heldNotes[i], &heldNotes[i + 1],
                                      sizeof (int) * (size_t) (numHeldNotes - i - 1));
                        --numHeldNotes;
                        break;
                    }
                }
                if (numHeldNotes < maxHeldNotes)
                    heldNotes[numHeldNotes++] = note;

                midiPitchOffset.store (static_cast<float> (note - midiRootNote.load()));
                midiGateOpen.store (true);
            }
            else if (msg.isNoteOff())
            {
                auto note = msg.getNoteNumber();

                // Remove from note stack
                for (int i = 0; i < numHeldNotes; ++i)
                {
                    if (heldNotes[i] == note)
                    {
                        std::memmove (&heldNotes[i], &heldNotes[i + 1],
                                      sizeof (int) * (size_t) (numHeldNotes - i - 1));
                        --numHeldNotes;
                        break;
                    }
                }

                if (numHeldNotes > 0)
                {
                    auto topNote = heldNotes[numHeldNotes - 1];
                    midiPitchOffset.store (static_cast<float> (topNote - midiRootNote.load()));
                }
                else
                {
                    midiGateOpen.store (false);
                }
            }
        }
    }

    // Loop engage/disengage helpers (used by both UI button and MIDI CC)
    auto engageLoopNow = [this]
    {
        if (! loopActive.load() && loopCapture.engageLoop (loopCaptureLength.load()))
        {
            loopActive.store (true);
            hadUnderrun = true;

            if (! loopKeepStream.load())
                juce::MessageManager::callAsync ([this] { streamManager.disconnect(); });
        }
    };

    auto disengageLoopNow = [this]
    {
        if (loopActive.load())
        {
            loopCapture.disengageLoop();
            loopActive.store (false);
            hadUnderrun = true;

            if (! loopKeepStream.load())
                juce::MessageManager::callAsync ([this] { connectToCurrentPreset(); });
        }
    };

    // Process UI-triggered loop actions
    auto action = pendingLoopAction.exchange (0);
    if (action == 1)
        engageLoopNow();
    else if (action == 2)
        disengageLoopNow();
    else if (action == 3)
    {
        if (loopCapture.loadExternalLoop (loopStagingBuffer, loopStagingLength))
        {
            loopActive.store (true);
            hadUnderrun = true;
        }
    }

    // Process MIDI CC for loop toggle (all modes, not just MIDI mode)
    {
        auto ccNum = loopToggleCC.load();
        for (const auto metadata : midiMessages)
        {
            auto msg = metadata.getMessage();
            if (msg.isController() && msg.getControllerNumber() == ccNum)
            {
                if (msg.getControllerValue() >= 64)
                    engageLoopNow();
                else
                    disengageLoopNow();
            }
        }
    }

    // Process MIDI Program Change for stream selection (all modes)
    if (streamSelectPCEnabled.load())
    {
        for (const auto metadata : midiMessages)
        {
            auto msg = metadata.getMessage();
            if (msg.isProgramChange())
            {
                auto pc = msg.getProgramChangeNumber();
                auto total = getTotalPresetCount();
                if (pc < total)
                {
                    auto idx = pc;
                    juce::MessageManager::callAsync ([this, idx] { setCurrentPresetIndex (idx); });
                }
            }
        }
    }

    // Process MIDI CC for stream prev/next (all modes)
    {
        auto prevNextCC = streamPrevNextCC.load();
        for (const auto metadata : midiMessages)
        {
            auto msg = metadata.getMessage();
            if (msg.isController() && msg.getControllerNumber() == prevNextCC)
            {
                auto current = currentPresetIndex.load();
                auto total = getTotalPresetCount();
                int newIdx;
                if (msg.getControllerValue() >= 64)
                    newIdx = (current + 1) % total;  // next, wrap around
                else
                    newIdx = (current - 1 + total) % total;  // prev, wrap around

                juce::MessageManager::callAsync ([this, newIdx] { setCurrentPresetIndex (newIdx); });
            }
        }
    }

    // Determine if we should output audio
    bool shouldPlay = false;
    switch (mode)
    {
        case 0: shouldPlay = true; break;                      // Play
        case 1: shouldPlay = false; break;                     // Stop
        case 2: shouldPlay = midiGateOpen.load(); break;       // MIDI
    }

    // Gate on stream readiness — keep volume at 0 until audio is actually flowing
    bool streamReady = (streamManager.getState() == RadioStreamManager::State::Streaming)
                       || loopActive.load();
    if (! streamReady)
        shouldPlay = false;

    int samplesRead = 0;

    if (stretcher == nullptr)
    {
        // Fallback before prepareToPlay has been called
        samplesRead = streamManager.readAudio (buffer, 0, numSamples);
    }
    else
    {
        auto pitchSemitones = pitchShiftSemitones.load() + pitchFineCents.load();
        if (mode == 2)
            pitchSemitones += midiPitchOffset.load();
        auto speedRatio = timeStretchRatio.load();

        stretcher->setPitchScale (std::pow (2.0, pitchSemitones / 12.0));
        stretcher->setTimeRatio (1.0 / (double) speedRatio);

        // Interleave feeding and retrieving: R3 engine's getSamplesRequired()
        // returns 0 whenever ANY output is available, even if it's less than
        // numSamples. We must retrieve partial output, then feed more input,
        // repeating until we have a full block.
        int retrieved = 0;

        while (retrieved < numSamples)
        {
            auto avail = stretcher->available();

            if (avail > 0)
            {
                // Retrieve whatever output is ready
                auto toGet = juce::jmin ((int) avail, numSamples - retrieved);
                float* outPtrs[2] = { buffer.getWritePointer (0, retrieved),
                                       totalNumOutputChannels > 1
                                           ? buffer.getWritePointer (1, retrieved)
                                           : stretchInBuffer.getWritePointer (1) };
                stretcher->retrieve (outPtrs, (size_t) toGet);
                retrieved += toGet;
            }
            else
            {
                // No output ready — feed more input from the ring buffer
                auto required = (int) stretcher->getSamplesRequired();
                if (required == 0)
                    required = numSamples;  // fallback: feed a block if stretcher reports 0

                required = juce::jmin (required, stretchInBuffer.getNumSamples());

                int samplesGot = 0;
                if (loopActive.load())
                {
                    samplesGot = loopCapture.readLoopAudio (stretchInBuffer, 0, required);
                }
                else
                {
                    samplesGot = streamManager.readAudio (stretchInBuffer, 0, required);
                    if (samplesGot > 0)
                        loopCapture.writeCaptureAudio (stretchInBuffer, 0, samplesGot);
                }

                if (samplesGot == 0)
                    break;  // ring buffer empty — genuine underrun

                const float* inPtrs[2] = { stretchInBuffer.getReadPointer (0),
                                            stretchInBuffer.getReadPointer (1) };
                stretcher->process (inPtrs, (size_t) samplesGot, false);
            }
        }

        samplesRead = retrieved;
    }

    // Zero any remaining samples and fade at boundary to avoid clicks
    if (samplesRead < numSamples)
    {
        for (int ch = 0; ch < totalNumOutputChannels; ++ch)
            buffer.clear (ch, samplesRead, numSamples - samplesRead);

        // Fade-out at the audio/silence boundary
        if (samplesRead > 0)
        {
            constexpr int fadeLength = 32;
            auto fadeStart = juce::jmax (0, samplesRead - fadeLength);
            auto actualFadeLen = samplesRead - fadeStart;

            for (int ch = 0; ch < totalNumOutputChannels; ++ch)
            {
                auto* channelData = buffer.getWritePointer (ch);

                for (int i = 0; i < actualFadeLen; ++i)
                {
                    auto gain = 1.0f - static_cast<float> (i + 1) / static_cast<float> (actualFadeLen);
                    channelData[fadeStart + i] *= gain;
                }
            }
        }
    }

    // Fade-in leading samples after any partial block to avoid click when audio resumes
    if (hadUnderrun && samplesRead > 0)
    {
        constexpr int fadeLength = 32;
        auto actualFadeLen = juce::jmin (fadeLength, samplesRead);

        for (int ch = 0; ch < totalNumOutputChannels; ++ch)
        {
            auto* channelData = buffer.getWritePointer (ch);

            for (int i = 0; i < actualFadeLen; ++i)
            {
                auto gain = static_cast<float> (i + 1) / static_cast<float> (actualFadeLen);
                channelData[i] *= gain;
            }
        }
    }

    hadUnderrun = (samplesRead < numSamples);

    // HP/LP filter processing
    {
        auto hp = hpCutoff.load();
        auto lp = lpCutoff.load();
        auto reso = filterResonance.load();
        constexpr auto butterworth = 1.0f / 1.4142135f; // 1/sqrt(2)
        auto q = butterworth + reso * (5.0f - butterworth);

        hpFilter.setCutoffFrequency (hp);
        hpFilter.setResonance (q);
        lpFilter.setCutoffFrequency (lp);
        lpFilter.setResonance (q);

        juce::dsp::AudioBlock<float> block (buffer);

        if (hp > 20.0f)
            hpFilter.process (juce::dsp::ProcessContextReplacing<float> (block));

        if (lp < 20000.0f)
            lpFilter.process (juce::dsp::ProcessContextReplacing<float> (block));
    }

    // Stereo width (mid/side processing)
    {
        auto targetWidth = stereoWidth.load();
        if (totalNumOutputChannels == 2 && (targetWidth != 1.0f || currentWidth != 1.0f))
        {
            auto* left  = buffer.getWritePointer (0);
            auto* right = buffer.getWritePointer (1);
            for (int i = 0; i < numSamples; ++i)
            {
                currentWidth = currentWidth * volumeSmoothingCoeff + targetWidth * (1.0f - volumeSmoothingCoeff);
                auto mid  = (left[i] + right[i]) * 0.5f;
                auto side = (left[i] - right[i]) * 0.5f;
                left[i]  = mid + currentWidth * side;
                right[i] = mid - currentWidth * side;
            }
        }
    }

    // Volume smoothing handles all play/stop/MIDI transitions:
    // target of 0 when stopped fades out smoothly (~23ms at 44.1kHz),
    // target of userVolume when playing fades in smoothly.
    auto tv = shouldPlay ? targetVolume.load() : 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        currentVolume = currentVolume * volumeSmoothingCoeff + tv * (1.0f - volumeSmoothingCoeff);

        for (int ch = 0; ch < totalNumOutputChannels; ++ch)
            buffer.getWritePointer (ch)[i] *= currentVolume;
    }
}

juce::AudioProcessorEditor* StreamstrumentProcessor::createEditor()
{
    return new StreamstrumentEditor (*this);
}

void StreamstrumentProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());

    xml->setAttribute ("currentPresetIndex", currentPresetIndex);

    copyXmlToBinary (*xml, destData);
}

void StreamstrumentProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
    {
        // Migration: if the binary state contains CustomPresets from an older save,
        // merge any presets not already in the shared file, then save to disk.
        {
            juce::XmlElement* lastNonEmpty = nullptr;
            for (auto* child = xml->getFirstChildElement(); child != nullptr;
                 child = child->getNextElement())
            {
                if (child->hasTagName ("CustomPresets")
                    && child->getFirstChildElement() != nullptr)
                    lastNonEmpty = child;
            }

            if (lastNonEmpty != nullptr)
            {
                bool merged = false;
                for (auto* entry : lastNonEmpty->getChildIterator())
                {
                    if (! entry->hasTagName ("Preset"))
                        continue;

                    auto url = entry->getStringAttribute ("url");
                    bool alreadyExists = false;
                    for (auto& cp : customPresets)
                    {
                        if (cp.url == url)
                        {
                            alreadyExists = true;
                            break;
                        }
                    }

                    if (! alreadyExists)
                    {
                        customPresets.push_back ({ entry->getStringAttribute ("name"), url });
                        merged = true;
                    }
                }

                if (merged)
                {
                    cachedTotalPresetCount.store (numStreamPresets + static_cast<int> (customPresets.size()));
                    saveCustomPresetsToDisk();
                }
            }

            while (auto* node = xml->getChildByName ("CustomPresets"))
                xml->removeChildElement (node, true);
        }

        auto savedIndex = xml->getIntAttribute ("currentPresetIndex", 0);
        xml->removeAttribute ("currentPresetIndex");

        // Now pass clean XML to APVTS
        apvts.replaceState (juce::ValueTree::fromXml (*xml));

        // Re-read parameter values after state restore
        if (auto* param = apvts.getRawParameterValue ("playbackMode"))
            playbackMode.store (static_cast<int> (param->load()));
        if (auto* param = apvts.getRawParameterValue ("volume"))
            targetVolume.store (param->load());
        if (auto* param = apvts.getRawParameterValue ("pitchShift"))
            pitchShiftSemitones.store (param->load());
        if (auto* param = apvts.getRawParameterValue ("pitchFine"))
            pitchFineCents.store (param->load());
        if (auto* param = apvts.getRawParameterValue ("timeStretch"))
        {
            timeStretchRatio.store (param->load());
            streamManager.setSpeedRatio (static_cast<double> (param->load()));
        }
        if (auto* param = apvts.getRawParameterValue ("midiRootNote"))
            midiRootNote.store (static_cast<int> (param->load()));
        if (auto* param = apvts.getRawParameterValue ("hpCutoff"))
            hpCutoff.store (param->load());
        if (auto* param = apvts.getRawParameterValue ("lpCutoff"))
            lpCutoff.store (param->load());
        if (auto* param = apvts.getRawParameterValue ("filterResonance"))
            filterResonance.store (param->load());
        if (auto* param = apvts.getRawParameterValue ("stereoWidth"))
            stereoWidth.store (param->load());
        if (auto* param = apvts.getRawParameterValue ("loopCaptureLength"))
            loopCaptureLength.store (static_cast<int> (param->load()));
        if (auto* param = apvts.getRawParameterValue ("loopKeepStream"))
            loopKeepStream.store (param->load() >= 0.5f);
        if (auto* param = apvts.getRawParameterValue ("loopToggleCC"))
            loopToggleCC.store (static_cast<int> (param->load()));
        if (auto* param = apvts.getRawParameterValue ("streamSelectPC"))
            streamSelectPCEnabled.store (param->load() >= 0.5f);
        if (auto* param = apvts.getRawParameterValue ("streamPrevNextCC"))
            streamPrevNextCC.store (static_cast<int> (param->load()));

        // Apply restored stream selection
        if (savedIndex >= 0 && savedIndex < getTotalPresetCount())
            currentPresetIndex = savedIndex;
        else
            currentPresetIndex = 0;

        juce::MessageManager::callAsync ([this] { connectToCurrentPreset(); });
    }
}

void StreamstrumentProcessor::parameterChanged (const juce::String& parameterID, float newValue)
{
    if (parameterID == "playbackMode")
    {
        auto newMode = static_cast<int> (newValue);
        playbackMode.store (newMode);

        // Reset MIDI state when mode changes
        midiPitchOffset.store (0.0f);
        numHeldNotes = 0;
        midiGateOpen.store (false);

        if (newMode == 1) // Stop — disconnect the stream
            juce::MessageManager::callAsync ([this] { streamManager.disconnect(); });
        else // Play or MIDI — ensure stream is connected
            juce::MessageManager::callAsync ([this] { connectToCurrentPreset(); });
    }
    else if (parameterID == "volume")
    {
        targetVolume.store (newValue);
    }
    else if (parameterID == "pitchShift")
    {
        pitchShiftSemitones.store (newValue);
    }
    else if (parameterID == "pitchFine")
    {
        pitchFineCents.store (newValue);
    }
    else if (parameterID == "timeStretch")
    {
        timeStretchRatio.store (newValue);
        streamManager.setSpeedRatio (static_cast<double> (newValue));
    }
    else if (parameterID == "midiRootNote")
    {
        midiRootNote.store (static_cast<int> (newValue));
    }
    else if (parameterID == "hpCutoff")
    {
        hpCutoff.store (newValue);
    }
    else if (parameterID == "lpCutoff")
    {
        lpCutoff.store (newValue);
    }
    else if (parameterID == "filterResonance")
    {
        filterResonance.store (newValue);
    }
    else if (parameterID == "stereoWidth")
    {
        stereoWidth.store (newValue);
    }
    else if (parameterID == "loopCaptureLength")
    {
        loopCaptureLength.store (static_cast<int> (newValue));
    }
    else if (parameterID == "loopKeepStream")
    {
        loopKeepStream.store (newValue >= 0.5f);
    }
    else if (parameterID == "loopToggleCC")
    {
        loopToggleCC.store (static_cast<int> (newValue));
    }
    else if (parameterID == "streamSelectPC")
    {
        streamSelectPCEnabled.store (newValue >= 0.5f);
    }
    else if (parameterID == "streamPrevNextCC")
    {
        streamPrevNextCC.store (static_cast<int> (newValue));
    }
}

void StreamstrumentProcessor::onStateChanged (RadioStreamManager::State /*newState*/)
{
    // Could trigger a repaint or notification here if needed
}

void StreamstrumentProcessor::connectToCurrentPreset()
{
    if (playbackMode.load() == 1) // Stop mode — don't connect
        return;

    auto url = getPresetUrl (currentPresetIndex);
    if (url.isNotEmpty())
    {
        streamManager.setStreamUrl (url.toStdString());
        streamManager.connect();
    }
}

int StreamstrumentProcessor::getTotalPresetCount() const
{
    return cachedTotalPresetCount.load();
}

juce::String StreamstrumentProcessor::getPresetName (int index) const
{
    if (index < numStreamPresets)
        return streamPresets[index].name;
    auto ci = index - numStreamPresets;
    if (ci >= 0 && ci < (int) customPresets.size())
        return customPresets[(size_t) ci].name;
    return {};
}

juce::String StreamstrumentProcessor::getPresetUrl (int index) const
{
    if (index < numStreamPresets)
        return streamPresets[index].url;
    auto ci = index - numStreamPresets;
    if (ci >= 0 && ci < (int) customPresets.size())
        return customPresets[(size_t) ci].url;
    return {};
}

bool StreamstrumentProcessor::isCustomPreset (int index) const
{
    return index >= numStreamPresets;
}

int StreamstrumentProcessor::getCurrentPresetIndex() const
{
    return currentPresetIndex;
}

void StreamstrumentProcessor::setCurrentPresetIndex (int index)
{
    if (index >= 0 && index < getTotalPresetCount() && index != currentPresetIndex)
    {
        currentPresetIndex = index;
        connectToCurrentPreset();
    }
}

void StreamstrumentProcessor::addCustomPreset (const juce::String& name, const juce::String& url)
{
    customPresets.push_back ({ name, url });
    cachedTotalPresetCount.store (numStreamPresets + static_cast<int> (customPresets.size()));
    saveCustomPresetsToDisk();
}

bool StreamstrumentProcessor::removeCustomPreset (int index)
{
    if (index < numStreamPresets)
        return false;
    auto ci = static_cast<size_t> (index - numStreamPresets);
    if (ci >= customPresets.size())
        return false;

    bool wasSelected = (currentPresetIndex == index);

    customPresets.erase (customPresets.begin() + (long) ci);
    cachedTotalPresetCount.store (numStreamPresets + static_cast<int> (customPresets.size()));
    if (wasSelected)
        currentPresetIndex = 0;
    else if (currentPresetIndex > index)
        currentPresetIndex--;

    saveCustomPresetsToDisk();

    if (wasSelected)
        connectToCurrentPreset();

    return true;
}

const std::vector<CustomPreset>& StreamstrumentProcessor::getCustomPresets() const
{
    return customPresets;
}

std::unique_ptr<juce::PropertiesFile> StreamstrumentProcessor::getSharedPropertiesFile() const
{
    juce::PropertiesFile::Options options;
    options.applicationName = "Streamstrument";
    options.folderName = "KhasMek/Streamstrument";
    options.filenameSuffix = ".xml";
    options.osxLibrarySubFolder = "Application Support";
    return std::make_unique<juce::PropertiesFile> (options);
}

void StreamstrumentProcessor::loadCustomPresetsFromDisk()
{
    customPresets.clear();

    auto props = getSharedPropertiesFile();
    auto xml = props->getXmlValue ("CustomPresets");
    if (xml != nullptr)
    {
        for (auto* entry : xml->getChildIterator())
        {
            if (entry->hasTagName ("Preset"))
                customPresets.push_back ({ entry->getStringAttribute ("name"),
                                           entry->getStringAttribute ("url") });
        }
    }
    cachedTotalPresetCount.store (numStreamPresets + static_cast<int> (customPresets.size()));
}

void StreamstrumentProcessor::saveCustomPresetsToDisk()
{
    auto props = getSharedPropertiesFile();

    juce::XmlElement presetsXml ("CustomPresets");
    for (auto& cp : customPresets)
    {
        auto* entry = presetsXml.createNewChildElement ("Preset");
        entry->setAttribute ("name", cp.name);
        entry->setAttribute ("url", cp.url);
    }

    props->setValue ("CustomPresets", &presetsXml);
    props->saveIfNeeded();
}

RadioStreamManager::State StreamstrumentProcessor::getStreamState() const
{
    return streamManager.getState();
}

int StreamstrumentProcessor::getBufferedSamples() const
{
    return streamManager.getBufferedSamples();
}

int StreamstrumentProcessor::getRetryCount() const
{
    return streamManager.getRetryCount();
}

void StreamstrumentProcessor::requestLoopToggle()
{
    pendingLoopAction.store (loopActive.load() ? 2 : 1);
}

void StreamstrumentProcessor::stageLoopForLoad (const juce::AudioBuffer<float>& buffer, int numSamples)
{
    loopStagingBuffer.makeCopyOf (buffer);
    loopStagingLength = numSamples;
    pendingLoopAction.store (3);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new StreamstrumentProcessor();
}
