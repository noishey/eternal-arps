#pragma once

#include "Typical/TypicalProcessor.h"
#include "Shared/CommonGUIState.h"
#include "Shared/CommonProcessorState.h"
#include "UserManagement/Security/Registration.h"
#if !JucePlugin_IsMidiEffect
    #include "Processor/SubProcessors/HostManager.h"
    #include "Processor/SubProcessors/Sampler.h"
#endif

//==============================================================================
/**
*/


class Processor  : public TypicalProcessor
{
public:
    //==============================================================================
    Processor();

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void process(juce::AudioBuffer<float>&, juce::MidiBuffer&);
    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

#if !JucePlugin_IsMidiEffect
    HostManager& getHostManager() {return hostManager;}
#endif
    
#if !JucePlugin_IsMidiEffect
    HostManager hostManager { hostedPlugin, getSampler(0), getSampler(1), getReverb(), this, state.params.saveStateChange, state.params.forwardingParameters };
#endif
    
#if !JucePlugin_IsMidiEffect
    State state {hostManager, getSampler(0), getSampler(1), getReverb() };
#else
    State state;
#endif
    
    CommonProcessorState cps    {state};
    CommonGUIState cgs          {state};
#if !JucePlugin_IsMidiEffect
    Sampler sampler1, sampler2;
    PI::dsp::RoomReverb reverb;
#endif
    
    Registration regInfo{ state };
    Registration& getRegInfo();
    
    AudioProcessorParameter* getBypassParameter() const  override  { return state.params.bypass.getParam(); }
    Parameters& getParameters()         { return state.params; }
#if !JucePlugin_IsMidiEffect
    Sampler& getSampler(int idx)
    {
        switch (idx)
        {
            case 0:  return sampler1; break;
            case 1:  return sampler2; break;
            default: return sampler1; break;
        }
    }
    PI::dsp::RoomReverb& getReverb() { return reverb; }
    void setVelocityBasedOnCurve();
#endif
        
    //arp
    juce::AudioPlayHead::PositionInfo playHeadPosInfo;
    AudioPlayHead::LoopPoints loopPoint;
    double samplesPerTick = 0.f;

    float getSamplesForTick(float tickPosition);
    float getTickForSamples(int samplePosition);
    void readInputMidiMessages(juce::MidiBuffer&);
    NoteInputSet getLiveInputs();
    
    void processMidiControls(juce::MidiBuffer&); 
    
#if !JucePlugin_IsMidiEffect
    void setRmsValues(juce::AudioBuffer<float>& buffer);
#endif

private:
    //General
    float getArpVelocity();
    int arpMidiNoteVelocity = 0; // values set from Midi Inputs triggered by User

    MidiBuffer arpBuffer;
    MidiBuffer melodyBuffer;
    MidiBuffer melodyBufferMod;

    Vector<int>scaleQuantizedIntervals;
    void updateSQIntervals();
    int getScaleQuantizedNoteNumber(int);

    //local variables
    int inputUpdatedIdx = 0;
    bool sustainHeld = false;

#if !JucePlugin_IsMidiEffect
    MultiMidiBuffer processedBuffer;
    ForwardingProcessors hostedPlugin;
#endif
    double samplesPerMinute = 0.f, samplesPerBeat = 0.f;

    //Midi Capture
    void midiCaptureProcess(juce::AudioBuffer<float>& buffer);
    MidiFile midiFile;
    MidiMessageSequence midiSeq;
    bool captureStart = false, firstBuffer = false;
    double startSampleOffset = 0;
    int  recordBufferCounter = 0, deltaSample = 0;
    int bufferCountToResetSeq = -1, maxSamplesPerBlock = 512, bufferCountLimit = 0;
    bool noteOff = false;

    //pitchwheel
    int pitchWheelValue = 8192, pitchWheelChannel = 1;
    //==============================================================================

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Processor)
};
