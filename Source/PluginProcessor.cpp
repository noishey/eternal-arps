#include "PluginProcessor.h"
#include "PluginEditor.h"


struct PluginSerializer
{
    PluginSerializer(Processor& pr) : processor(pr)
    {
    }

    void serialize(EA::Reflector& ref)
    {
        ref.addChild(EASY_OBFUS("state"), processor.state);
        ref.addChild(EASY_OBFUS("cps"), processor.cps);
        ref.addChild(EASY_OBFUS("cgs"), processor.cgs);
#if !JucePlugin_IsMidiEffect
        ref.addChild("Reverb", processor.reverb);
#endif
        
        if (ref.isLoading())
        {
#if !JucePlugin_IsMidiEffect
            processor.state.refresher.soundPresets[0].getInfo().refreshGUI();
            processor.state.refresher.soundPresets[1].getInfo().refreshGUI();
#endif
        }
    }

    Processor& processor;
};

Processor::Processor()
{
    getParameters().addTo(*this);
#if !JucePlugin_IsMidiEffect
    getParameters().addForwardParameters(*this);
    hostedPlugin.ForEach([&](EA::Audio::ForwardingProcessor& hp){ hp.setOwner(this); });
    
    reverb.setEarlyLevel(51.f);
    reverb.setLateLevel(100.f);
    reverb.setLatePredelay(26.7f);
    reverb.setLateDecay(6.f);
#endif

    inputUpdatedIdx = state.noteInputIdx;
    cgs.wrapperTypeString = getWrapperTypeDescription(wrapperType);
}

void Processor::prepareToPlay (double sr, int samplesPerBlock)
{
    state.sampleRate.store(sr);
    samplesPerMinute = sr * 60.f;
    maxSamplesPerBlock = samplesPerBlock;
#if !JucePlugin_IsMidiEffect
    int maxNumChannels = jmax(getTotalNumOutputChannels(), getTotalNumInputChannels());
    
    sampler1.tempBuffer.setSize(maxNumChannels, samplesPerBlock);
    sampler1.tempBufferDouble.setSize(maxNumChannels, samplesPerBlock);
    sampler2.tempBuffer.setSize(maxNumChannels, samplesPerBlock);
    sampler2.tempBufferDouble.setSize(maxNumChannels, samplesPerBlock);
    
    hostManager.prepareToPlay(sr, samplesPerBlock);
    reverb.setSampleRate(float(sr));
    
    state.rmsLeft.reset(sr, 0.5);
    state.rmsRight.reset(sr, 0.5);
    state.rmsLeft.setCurrentAndTargetValue(-100.f);
    state.rmsRight.setCurrentAndTargetValue(-100.f);
#endif
}

void Processor::releaseResources()
{
}

void Processor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    if(regInfo.isRegistered())
        process(buffer, midiMessages);

#if !JucePlugin_IsMidiEffect
    // Sound Engine
        hostManager.processBlock(buffer, processedBuffer, state.volumeIndB, state.pan, state.reverbSend, state.revMainToggle.load(), state.reverbToggle);
    // Apply master level
        buffer.applyGain(0, buffer.getNumSamples(), Decibels::decibelsToGain(state.masterVol));
    // Update master level meter
        setRmsValues(buffer);
#endif
}

#if !JucePlugin_IsMidiEffect
void Processor::setRmsValues(juce::AudioBuffer<float>& buffer)
{
    state.rmsLeft.skip(buffer.getNumSamples());
    state.rmsRight.skip(buffer.getNumSamples());
    
    // Left
    auto val = Decibels::gainToDecibels(buffer.getRMSLevel(0, 0, buffer.getNumSamples()));
    if (val < state.rmsLeft.getCurrentValue())
        state.rmsLeft.setTargetValue(val);
    else
        state.rmsLeft.setCurrentAndTargetValue(val);
    
    // Right
    val = Decibels::gainToDecibels(buffer.getRMSLevel(1, 0, buffer.getNumSamples()));
    if (val < state.rmsRight.getCurrentValue())
        state.rmsRight.setTargetValue(val);
    else
        state.rmsRight.setCurrentAndTargetValue(val);
}
#endif

void Processor::process(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    arpBuffer.clear();
    melodyBuffer.clear();
    
#if !JucePlugin_IsMidiEffect
    processedBuffer.clearAll();
#endif
    
    if (cps.shouldRTupdateForGUIdata())
        cps.pullGUIdataForRT();
    
    auto bufferSize = buffer.getNumSamples();
    auto prevPlayHeadTicks = state.playHeadPos.load();
    auto totalLoopLengthTicks = (state.Resolution * state.loopLength);
    
    // Midi keyboard inputs
    state.keyState.processNextMidiBuffer(midiMessages, 0, buffer.getNumSamples(), true);
    
    // Handle Midi Learning and CC Inputs
    processMidiControls(midiMessages);
    
    //drops size check
    if (state.params.notesCount.get() != state.drops.size())
        state.createDrops();

    //BYPASS
#if !JucePlugin_IsMidiEffect
    if (state.params.sequencerBypass.get())
    {
        MidiBuffer buffLeft, buffRight;
        for (auto wrapper : midiMessages)
        {
            auto message = wrapper.getMessage();
            if (message.isNoteOnOrOff())
            {
                if (state.splitPoint.first)
                {
                    (message.getNoteNumber() <= state.splitPoint.second)
                        ? buffLeft.addEvent(message, wrapper.samplePosition)
                        : buffRight.addEvent(message, wrapper.samplePosition);
                }
                else
                    buffLeft.addEvent(message, wrapper.samplePosition);
            }
            else {
                buffLeft.addEvent(message, wrapper.samplePosition);
                buffRight.addEvent(message, wrapper.samplePosition);
            }
        }
        if (!state.muteSound[0]) processedBuffer[0].addEvents(buffLeft, 0, bufferSize, 0);
        if (!state.muteSound[1]) processedBuffer[1].addEvents(buffRight, 0, bufferSize, 0);
        return;
    }
#else
    if (state.params.sequencerBypass.get())
        return;
#endif

    //READING INFORMATIONS FROM DAW
    if (JUCEApplicationBase::isStandaloneApp())
    {
        cps.fromGUI->tempoSrc = 2;
        cps.state.bpm = cps.fromGUI->UIbpm;
    }
    else
    {
        if (juce::AudioPlayHead* audioPlayhead = getPlayHead())
        {
            playHeadPosInfo = *audioPlayhead->getPosition();

            if (cps.fromGUI->tempoSrc == 1)
                cps.state.bpm = *playHeadPosInfo.getBpm();
            else if (cps.fromGUI->tempoSrc == 2)
                cps.state.bpm = cps.fromGUI->UIbpm;

            state.timeSignNum = playHeadPosInfo.getTimeSignature()->numerator;
            state.timeSignDeno = playHeadPosInfo.getTimeSignature()->denominator;
            loopPoint = { -1.f, -1.f };
            
            if (state.transportSource == 0)
            {
                state.playheadPlaying.store(playHeadPosInfo.getIsPlaying());
                if (playHeadPosInfo.getIsLooping())
                    loopPoint = *playHeadPosInfo.getLoopPoints();
            }
        }
    }

    //SOME NECESSARY CALCULATIONS BASED ON INFORMATIONs FROM DAW
    //1. Samples Per Beat
    samplesPerBeat = samplesPerMinute / state.bpm;
    
    //2. Samples Per Tick
    float ticksPerQuarterNote = state.Resolution / float(state.timeSignNum);
    float samplesPerQuarterNote = (float)samplesPerBeat;
    samplesPerTick = samplesPerQuarterNote / ticksPerQuarterNote;
    
    //READING MIDI INPUT MESSAGES(BUFFER)
    readInputMidiMessages(midiMessages);

    //NOTE INPUTS :: SELECTION & SETUP
    NoteInputSet noteInputs;

    if (cps.fromGUI->mode == 2) { /* LIVE */
        noteInputs = getLiveInputs();
        cps.fromGUI->canUpdateOffsetsFromPreset = true;
    }
    else if (cps.fromGUI->mode == 0) { /* SINGLE */
        noteInputs = cps.fromGUI->singleNoteInputs;
        cps.fromGUI->canUpdateOffsetsFromPreset = true;
    }
    else if(cps.fromGUI->mode == 1)/* MULTI */
    {
        if (cps.fromGUI->changeInputsSource == 1/*onTime*/)
        {
            auto barCount = int(state.playHeadPos.load()) / int(state.Resolution * cps.fromGUI->seqInputslength);
            inputUpdatedIdx = barCount % cps.fromGUI->multiNoteInputs.size();
        }

        auto prevInputsIdx = state.noteInputIdx;

        (inputUpdatedIdx >= cps.fromGUI->multiNoteInputs.size()) //limit check
            ? (state.noteInputIdx = inputUpdatedIdx = 0)
            : (state.noteInputIdx = inputUpdatedIdx);

        if (prevInputsIdx != state.noteInputIdx)
            cps.fromGUI->canUpdateOffsetsFromPreset = true;

        if (cps.fromGUI->multiSeqEnabled)
            noteInputs = cps.fromGUI->multiNoteInputs[state.noteInputIdx];
        else
        {
            noteInputs = cps.fromGUI->multiNoteInputs[0];
            cps.fromGUI->canUpdateOffsetsFromPreset = false;
        }

        if (cps.fromGUI->canUpdateOffsetsFromPreset && (state.noteInputIdx < cps.fromGUI->multiInputPresets.size()))
        {
            auto& preset = cps.fromGUI->multiInputPresets[state.noteInputIdx];
            if (preset.uniqueId > 1)
            {
                state.params.fOffset->beginChangeGesture();
                state.params.fOffset.set(preset.fOffset.getFloatValue());
                state.params.fOffset->endChangeGesture();

                state.params.evenOffset->beginChangeGesture();
                state.params.evenOffset.set(preset.evenOffset.getFloatValue());
                state.params.evenOffset->endChangeGesture();
            }
            cps.fromGUI->canUpdateOffsetsFromPreset = false;
        }
    }

    state.noteInputsForGUI = noteInputs;

    //LOOP LENGTH LIMITER (helper function)
    auto limitToLoopLength = [&](auto valueInTicks) {
        while (valueInTicks >= totalLoopLengthTicks)
            valueInTicks -= totalLoopLengthTicks;
        
        while (valueInTicks < 0.f)
            valueInTicks += totalLoopLengthTicks;
        
        return valueInTicks;
    };
    
    //Trigger's Position :: setups
    auto triggersInterval = totalLoopLengthTicks / (double)state.triggers.size();
    for (auto& trigger : state.triggers)
        trigger.tickPos = triggersInterval * trigger.idx;
    
    //Drop's Offset :: setups
    double gateInTicks = (totalLoopLengthTicks / 2.f) / state.triggers.size() * state.params.gate.get(); //gateInTicks = totalLoopLengthTicks * state.params.gate.get(); //harmony bloom's interpretation of Gate Length
    auto evenOffsetInTicks = totalLoopLengthTicks * state.params.evenOffset.get();
    auto globalOffsetInTicks = totalLoopLengthTicks * state.params.globalOffset.get();
    auto playHeadOffsetTickPos = limitToLoopLength(state.playHeadPos.load());

    for (int i = 0; i < state.drops.size(); i++)
    {
        auto& drop = state.drops[i];

        //1. F.Offset
        drop.fOffsetTickPos = limitToLoopLength(totalLoopLengthTicks - limitToLoopLength(totalLoopLengthTicks * drop.idx * state.params.fOffset.get()));
        
        //2. Even.Offset
        if(drop.idx % 2 == 0)
            drop.evenOffsetTickPos = 0.f;
        else
            drop.evenOffsetTickPos = evenOffsetInTicks;

        //3. Global Offset
        /* calculated globally (same for all drops) */

        //4. Playhead Offset
        /* calculated globally (same for all drops) */
        
        // --- DROP's PPQ POSITION (combining all the above) ----
        auto dropPos = limitToLoopLength(drop.fOffsetTickPos + drop.evenOffsetTickPos - globalOffsetInTicks + playHeadOffsetTickPos);

        if ((dropPos + getTickForSamples(bufferSize)) > totalLoopLengthTicks)
            dropPos -= totalLoopLengthTicks;  //for limiting within looplength(edge case)

        drop.ppqPos = dropPos / totalLoopLengthTicks;

        // --- DROP's NOTE NUMBER OFFSETs  ---
        if (noteInputs.size() > 0) 
        {
            drop.noteOctaveOffset = drop.idx / noteInputs.size();
            drop.noteIntervalOffset = noteInputs[drop.idx % noteInputs.size()].interval;
        }
        else {
            drop.noteOctaveOffset = 0;
            drop.noteIntervalOffset = 0;
        }
    }
    
    updateSQIntervals(); // Scale Quantization

    auto addNoteOnMessages = [&]
        {
            if (state.params.gate.get() == 0.f)
                return;

            int rootNote = 60;
            if (cps.fromGUI->mode == 2)
                rootNote = cps.fromGUI->liveRootNote;
            else if(state.rootNotes.size() > 0)
                rootNote = state.rootNotes[state.rootNotes.size() - 1];

            for (auto& trigger : state.triggers)
                if (trigger.enabled)
                {
                    EA::Vector<int>addedNoteNums;
                    for (int i = 0; i < state.drops.size(); i++)
                    {
                        auto& drop = state.drops[i];

                        auto dropPos = drop.ppqPos * totalLoopLengthTicks;

                        if (trigger.tickPos >= dropPos && trigger.tickPos < (dropPos + getTickForSamples(bufferSize)))// Drop & Trigger meets in same buffer
                        {
                            bool muted = false;
                            for (auto& input : noteInputs)
                                if (input.interval == drop.noteIntervalOffset)
                                    if (!input.mute)
                                        muted = true;

                            if (muted)
                                continue;

                            int noteNumToAdd = -1;
                            
                            noteNumToAdd = (cps.fromGUI->mode == 2/*Live*/ && cps.fromGUI->liveNotes.size() < 3)
                                ? getScaleQuantizedNoteNumber(rootNote + drop.getNoteNumOffsetOctaveLimitedTo(3))
                                : getScaleQuantizedNoteNumber(rootNote + drop.getNoteNumOffset());

                            noteNumToAdd += cps.fromGUI->soundOctaveTranspose1 * 12;

                            if (noteNumToAdd < 0 || noteNumToAdd > 127)
                                continue;
                            if (addedNoteNums.contains(noteNumToAdd))
                                continue;

                            addedNoteNums.push_back(noteNumToAdd);
                            float notePos = float(trigger.tickPos - dropPos);

                            arpBuffer.addEvent(MidiMessage::noteOn(1, noteNumToAdd, getArpVelocity()), int(getSamplesForTick(notePos)));

                            drop.playingNoteNum = noteNumToAdd;
                            drop.playing = true;
                            drop.passedTicks = getTickForSamples(bufferSize) - notePos;
                        }
                    }
                }
        };
    
    auto addNoteOffMessages = [&]
        {
            auto bufferSizeInTicks = getTickForSamples(bufferSize);

            for (int i = 0; i < state.drops.size(); i++)
            {
                auto& drop = state.drops[i];

                if (drop.playing)
                {
                    if (drop.passedTicks >= gateInTicks)
                    {
                        int samplePos = int(getSamplesForTick(float(drop.passedTicks - gateInTicks)));
                        if (samplePos > bufferSize)
                            samplePos = bufferSize - 1;

                        arpBuffer.addEvent(MidiMessage::noteOff(1, drop.playingNoteNum, 0.5f), samplePos);
                        drop.playing = false;
                        drop.passedTicks = 0;
                    }
                    else
                        drop.passedTicks += bufferSizeInTicks;
                }
            }

            //missed noteOff's
            for (int i = 0; i < state.missedNoteOffs.size(); i++)
            {
                if (state.missedNoteOffs[i].passedTicks >= gateInTicks)
                {
                    int samplePos = int(getSamplesForTick(float(state.missedNoteOffs[i].passedTicks - gateInTicks)));
                    if (samplePos > bufferSize)
                        samplePos = bufferSize - 1;

                    arpBuffer.addEvent(MidiMessage::noteOff(1, state.missedNoteOffs[i].noteNum, 0.5f), samplePos);
                    state.missedNoteOffs.removeAt(i);
                    i--;
                }
                else
                    state.missedNoteOffs[i].passedTicks += bufferSizeInTicks;
            }

        };
    
    auto allNoteOffMessages = [&]
        {
            for (int i = 0; i < state.drops.size(); i++)
            {
                auto& drop = state.drops[i];
                arpBuffer.addEvent(MidiMessage::noteOff(1, drop.playingNoteNum, 0.5f), 0);
                drop.playing = false;
                drop.passedTicks = 0;
            }

            //missed Note Offs
            for (auto& noteOffMissed : state.missedNoteOffs)
            {
                if (noteOffMissed.passedTicks > 0)
                {
                    arpBuffer.addEvent(MidiMessage::noteOff(1, noteOffMissed.noteNum, 0.5f), 0);
                }
            }

            state.missedNoteOffs.clear();
        };
    
    //======================================================================================================
    //=============================== MAIN PROCESSING ======================================================
    //======================================================================================================
    if (state.playheadPlaying)
    {
        if (state.prevPlayheadPlaying) //Playhead is moving
        {
            
        }
        else //Playhead Start hits here
        {
            state.playheadPaused.store(false);
        }
        addNoteOffMessages();
        addNoteOnMessages();
        
        state.playHeadPos.store(state.playHeadPos + getTickForSamples(bufferSize));
        
        //If prev(Playhead) ~ now(Playhead) size is more than 2 buffers
        if (abs(state.playHeadPos - prevPlayHeadTicks) > (2 * getTickForSamples(maxSamplesPerBlock))) // playhead randomly shifted, hits here
        {
            //allNoteOffMessages();
        }
    }
    else
    {
        if (state.prevPlayheadPlaying) //both PAUSE & STOP Hits here
        {
            allNoteOffMessages();

            if (state.transportSource == 1)
                state.rootNotes.clear();
            else
                while(state.rootNotes.size() > 1) //save the recently played root(indexed last), for DAW/Self mode to restart where it left
                    state.rootNotes.removeAt(0);

            if (state.playheadPaused) //PAUSE hits here
            {
            }
            else //STOP hits here
            {
                cgs.state.playHeadPos.store(0.f);
            }
        }
        else //stopped
        {
        }
    }
    
    state.prevPlayheadPlaying.store(state.playheadPlaying);
    midiCaptureProcess(buffer);
    
//======================================================================================================
    
#if !JucePlugin_IsMidiEffect
    if (!state.muteSound[0]) processedBuffer[0].addEvents(arpBuffer, 0, bufferSize, 0);
    
    setVelocityBasedOnCurve();
    
    if (!state.muteSound[1]) processedBuffer[1].addEvents(melodyBuffer, 0, bufferSize, 0);
#endif

    midiMessages.clear();
    midiMessages.addEvents(arpBuffer, 0, bufferSize, 0);
    midiMessages.addEvents(melodyBuffer, 0, bufferSize, 0);
}

#if !JucePlugin_IsMidiEffect
void Processor::setVelocityBasedOnCurve()
{
    if (cps.fromGUI->velCurve == 0) return;
    
    melodyBufferMod.clear();
    
    for (auto wrapper : melodyBuffer)
    {
        auto msg = wrapper.getMessage();
        if (msg.isNoteOn())
        {
            auto vel = msg.getFloatVelocity();
            float newVel = 0.f;
            
            if (cps.fromGUI->velCurve == 1) // Soft Curve
                newVel = std::pow(vel, 2.0f); // y = x^2.0f
            else if (cps.fromGUI->velCurve == 2) // Hard Curve
                newVel = std::pow(vel, 0.5f); // y = x^0.5f
            
            melodyBufferMod.addEvent(MidiMessage::noteOn(msg.getChannel(), msg.getNoteNumber(), newVel), wrapper.samplePosition);
        }
        else if (msg.isNoteOff())
            melodyBufferMod.addEvent(msg, wrapper.samplePosition);
    }
    
    if (!melodyBufferMod.isEmpty())
        melodyBuffer.swapWith(melodyBufferMod);
}
#endif

float Processor::getSamplesForTick(float tickPosition)
{
    return float(tickPosition * samplesPerTick);
}

float Processor::getTickForSamples(int samplePos)
{
    return float(samplePos / samplesPerTick);
}

void Processor::processMidiControls(juce::MidiBuffer& midiMessages)
{
    for (auto wrapper : midiMessages)
    {
        auto message = wrapper.getMessage();
        
        if (message.isNoteOn())
        {
            int noteNum = message.getNoteNumber();
            
            if (state.midiLearning)
            {
                if (state.presetMidiControls.contains(noteNum)) return;
                state.presetMidiControls[state.midiLearnFor] = noteNum;
                state.midiLearnFor.store(-1);
                state.midiLearning.store(false);
            }
            else
            {
                for (int i = 0; i < state.presetMidiControls.size(); i++)
                {
                    if (noteNum == state.presetMidiControls[i])
                        state.changePresetToIdx.store(i);
                }
            }
        }
        else
        {
            if (message.isController() && message.getControllerNumber() == 1) // Mod Wheel
            {
                auto val = message.getControllerValue();
                state.modWheelVal.store(val);
                
                if (state.modCCAssign != 0)
                {
                    if (state.modCCAssign == 1) // Variations Slider
                    {
                        auto param = getParameters().evenOffset;
                        param->beginChangeGesture();
                        param.set(val / 127.f * 1.f);
                        param->endChangeGesture();
                    }
                    else if (state.modCCAssign == 2) // No of notes slider
                    {
                        auto param = getParameters().notesCount;
                        param->beginChangeGesture();
                        param.set(jmap(val, 0, 127, 1, 48));
                        param->endChangeGesture();
                    }
                    else if (state.modCCAssign == 3) // Start slider
                    {
                        auto param = getParameters().globalOffset;
                        param->beginChangeGesture();
                        param.set(val / 127.f * 1.f);
                        param->endChangeGesture();
                    }
                }
            }
        }
    } 
}

void Processor::readInputMidiMessages(juce::MidiBuffer& midiMessages)
{
    for (auto wrapper : midiMessages)
    {
        auto message = wrapper.getMessage();

        if (message.isNoteOn())
        {
            auto noteNum = message.getNoteNumber();
            auto noteVel = message.getVelocity();

            // Initialise Recording Track for Output
            if (recordBufferCounter == 0 && cps.fromGUI->isMidiCapturing && !captureStart)
            {
                captureStart = true;
                midiSeq.addEvent(MidiMessage::textMetaEvent(3, "Eternal Arps Output"));
                midiSeq.addEvent(MidiMessage::timeSignatureMetaEvent(4, 4));
                midiSeq.addEvent(MidiMessage::tempoMetaEvent(static_cast<int>(60.f / cps.state.bpm * 1000000.f)));
            }
            
            if (state.presetMidiControls.contains(noteNum))
                continue;

            /*Melody*/ if (state.splitPoint.first && (noteNum > state.splitPoint.second))
            {
                message.setChannel(2);
                auto noteNumNew = message.getNoteNumber() + 12 * cps.fromGUI->soundOctaveTranspose2;
                if (noteNumNew >= 0 && noteNumNew <= 127)
                    melodyBuffer.addEvent(MidiMessage::noteOn(message.getChannel(), noteNumNew, noteVel), wrapper.samplePosition);
                else
                    melodyBuffer.addEvent(message, wrapper.samplePosition);
            }
            /*Arp*/ else
            {
                if (cps.fromGUI->mode == 2)
                    cps.fromGUI->liveNotes.push_back(noteNum);
                else {

                    if (cps.fromGUI->mode == 1/*Seq*/ && cps.fromGUI->changeInputsSource == 0/*onPlay*/)
                    {
                        if (state.rootNotes.size() > 0)
                            inputUpdatedIdx++;
                    }

                    state.rootNotes.push_back(noteNum);

                    if (state.friendlyMessageLoader < 2)
                        if (state.newInstance && state.rootNotes.size() >= 3)
                            state.friendlyMessageLoader++;
                }

                if (noteVel < cps.fromGUI->velLimitLow)
                    arpMidiNoteVelocity = cps.fromGUI->velLimitLow;
                else if (noteVel > cps.fromGUI->velLimitUp)
                    arpMidiNoteVelocity = cps.fromGUI->velLimitUp;
                else
                    arpMidiNoteVelocity = noteVel;

                if (state.transportSource == 1)
                    state.playheadPlaying.store(true);
            }
        }
        else if (message.isNoteOff())
        {
            auto noteNum = message.getNoteNumber();

            if (state.presetMidiControls.contains(noteNum))
                continue;
            
            /*Melody*/ if (state.splitPoint.first && (noteNum > state.splitPoint.second))
            {
                message.setChannel(2);
                auto noteNumNew = message.getNoteNumber() + 12 * cps.fromGUI->soundOctaveTranspose2;
                if (noteNumNew >= 0 && noteNumNew <= 127)
                    melodyBuffer.addEvent(MidiMessage::noteOff(message.getChannel(), noteNumNew, message.getVelocity()), wrapper.samplePosition);
                else
                    melodyBuffer.addEvent(message, wrapper.samplePosition);
            }
            /*Arp*/ else
            {
                bool breakPlaying = false;

                if (state.transportSource == 1)
                {
                    if (cps.fromGUI->mode == 2/*Live*/)
                    {
                        if (cps.fromGUI->liveNotes.contains(noteNum))
                            if (!sustainHeld)
                                cps.fromGUI->liveNotes.removeAllMatches(noteNum);

                        if (cps.fromGUI->liveNotes.size() == 0)
                        {
                            cps.fromGUI->liveRootNote = -1;
                            breakPlaying = true;
                        }
                    }
                    else
                    {
                        if (cps.fromGUI->mode == 1/*Seq*/)
                        {
                            if (cps.fromGUI->changeInputsSource == 0/*onPlay*/)
                            {
                                state.rootNotes.removeAt(0);

                                if (state.rootNotes.size() == 0)
                                    inputUpdatedIdx++;
                            }
                            else
                            {
                                if (state.rootNotes.contains(noteNum))
                                    if (!sustainHeld)
                                        state.rootNotes.removeAllMatches(noteNum);
                            }
                        }
                        else /*Trigger Mode*/
                        {
                            if (state.rootNotes.contains(noteNum))
                                if (!sustainHeld)
                                    state.rootNotes.removeAllMatches(noteNum);
                        }

                        if (state.rootNotes.size() == 0)
                        breakPlaying = true;
                    }
                }

                if (breakPlaying) {
                    state.playheadPlaying.store(false);
                    if (state.pauseOnMidiNoteOff)
                        state.playheadPaused.store(true);
                }
            }
        }
        else if (message.isSustainPedalOn())
            sustainHeld = true;
        else if (message.isSustainPedalOff())
        {
            if (state.transportSource == 1 && sustainHeld)
            {
                state.rootNotes.clear();
                cps.fromGUI->liveNotes.clear();
                cps.fromGUI->liveRootNote = -1;

                state.playheadPlaying.store(false);
                if (state.pauseOnMidiNoteOff)
                    state.playheadPaused.store(true);
            }
            sustainHeld = false;
        }
    }
}

NoteInputSet Processor::getLiveInputs()
{
    //Root Note :: lowest Note Num
    int rootNote = 128;
    
    bool rootFound = false;
    for (auto& noteNum : cps.fromGUI->liveNotes)
        if (noteNum < rootNote) {
            rootNote = noteNum;
            rootFound = true;
        }

    if(rootFound)
        cps.fromGUI->liveRootNote = rootNote;

    //Note Inputs setup
    NoteInputSet inputs;

    for (int i = 0; i < cps.fromGUI->liveNotes.size(); i++)
    {
        int interval = cps.fromGUI->liveNotes[i] - rootNote;
        inputs.push_back({ interval, true });
    }

    return inputs;
}

void Processor::updateSQIntervals()
{
    scaleQuantizedIntervals.clear();

    if (cps.fromGUI->mode == 2) 
    {
        for (auto& interval : cps.fromGUI->sQIntervalsLive)
        {
            int i = (cps.fromGUI->sQRootLive + interval) % 12;
            scaleQuantizedIntervals.push_back(i);
        }
    }
    else
    {
        for (auto& interval : cps.fromGUI->sQIntervalsSeq)
        {
            int i = (cps.fromGUI->sQRootSeq + interval) % 12;
            scaleQuantizedIntervals.push_back(i);
        }
    }
    scaleQuantizedIntervals.sort();
}

int Processor::getScaleQuantizedNoteNumber(int noteNumber)
{
    if (noteNumber < 0)
        return noteNumber;

    int interval = noteNumber % 12;

    if (scaleQuantizedIntervals.contains(interval))
        return noteNumber;

    for (int i = 1; i <= 12; i++)
    {
        interval = (noteNumber + i) % 12;
        if (scaleQuantizedIntervals.contains(interval))
            return noteNumber + i;

        interval = (noteNumber - i) % 12;
        if (scaleQuantizedIntervals.contains(interval))
            return noteNumber - i;
    }

    return noteNumber;
}

float Processor::getArpVelocity()
{
    auto defaultVel = state.params.velocity.get();
    int velocity;
    
    if (state.useDefaultVelocity)
        velocity = (defaultVel + arpMidiNoteVelocity) / 2;
    else
        velocity = arpMidiNoteVelocity;
    
    // Humanizing using velocity variation
    auto variation = FromGUIToProcessor::randomBetween(1, 10) - 5;
    velocity += variation;
    
    velocity = jlimit(1, 127, velocity);

    return velocity / 127.f;
}

//==============================================================================

void Processor::midiCaptureProcess(juce::AudioBuffer<float>& buffer)
{
    if (cps.fromGUI->isMidiCapturing && captureStart)
        recordBufferCounter++;

    else if (recordBufferCounter != 0) // Next buffer after recording is turned-off
    {
        midiFile.clear();
        midiSeq.updateMatchedPairs();
        midiFile.setTicksPerQuarterNote(240);
        midiFile.addTrack(midiSeq);

        if (cgs.recordedMidiFile.existsAsFile())
            cgs.recordedMidiFile.deleteFile();

        cgs.recordedMidiFile.create();

        FileOutputStream outputStream(cgs.recordedMidiFile);
        midiFile.writeTo(outputStream, 1);
        cgs.midiFileChanged++;

        //reset all
        recordBufferCounter = 0;
        deltaSample = 0;
        captureStart = false;
        midiFile.clear();
        midiSeq.clear();
    }

    if (cps.fromGUI->isMidiCapturing && captureStart)
    {
        if (recordBufferCounter != 1)
            deltaSample += buffer.getNumSamples();
    }

    if (cps.fromGUI->isMidiCapturing && captureStart)
    {
        for (auto event : arpBuffer)
        {
            auto message = event.getMessage();

            if (recordBufferCounter == 1) 
                startSampleOffset = message.getTimeStamp();

            auto time = (message.getTimeStamp() - startSampleOffset + deltaSample) / samplesPerMinute;       // samples / (samples / min) = min
            message.setTimeStamp(time * cps.state.bpm * 240);                                                     // min * (beats / min) * 240 = ticks
            message.setChannel(1);
            midiSeq.addEvent(message);
        }

        for (auto event : melodyBuffer)
        {
            auto message = event.getMessage();

            if (recordBufferCounter == 1)
                startSampleOffset = message.getTimeStamp();

            auto time = (message.getTimeStamp() - startSampleOffset + deltaSample) / samplesPerMinute;       // samples / (samples / min) = min
            message.setTimeStamp(time * cps.state.bpm * 240);                                                     // min * (beats / min) * 240 = ticks
            message.setChannel(2);
            midiSeq.addEvent(message);
        }
    }
}

void Processor::getStateInformation (juce::MemoryBlock& memBlock)
{
    auto serializer = std::make_unique<PluginSerializer>(*this);
    EA::Serializing::toBinary(*serializer, memBlock, EASY_OBFUS("pluginSaveState"));
}

void Processor::setStateInformation (const void* data, int sizeInBytes)
{
    auto serializer = std::make_unique<PluginSerializer>(*this);
    EA::Serializing::fromBinary(*serializer, data, sizeInBytes);
}

Registration& Processor::getRegInfo()
{
    return regInfo;
}

//==============================================================================

juce::AudioProcessorEditor* Processor::createEditor()
{
    return new EternalArpsEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Processor();
}
CREATE_BINARY_DATA_CONVERTER
