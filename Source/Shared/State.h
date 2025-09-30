/*
  ==============================================================================

    State.h
    Created: 27 Apr 2023 5:19:53pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

#include "../Preset/EternalArpsPreset.h"
#include "../Preset/EAPresetTree.h"
#include "FromGUIToProcessor.h"
#include "../Structures/ThreadSynchronizationPrimitives.h"
#include "Parameters.h"
#include "../ArpComps/Drop.h"
#include "../ArpComps/Trigger.h"
#include "../ArpComps/ArpPreset.h"

#if !JucePlugin_IsMidiEffect
    #include "../Preset/SoundPreset.h"
    #include "../Preset/SoundPresetTree.h"
    #include "../Processor/SubProcessors/HostManager.h"
    #include "../Processor/SubProcessors/Sampler.h"
    #include "../Preset/SoundPresetBackendManager.h"
    #include "../Preset/ComboPreset.h"
    #include "PluginScannerThread.h"
#endif

class State
{
public:

#if !JucePlugin_IsMidiEffect
    State(HostManager& hostManagerToUse, Sampler& sampler1, Sampler& sampler2, PI::dsp::RoomReverb& reverb);
    ~State();
#else 
    State();
#endif   

    bool init { true };
    int friendlyMessageLoader = 0;
    
    // Commonly accessed by both GUI and Processor
    EA::Atomic<double> sampleRate;
    PI::SingleReaderSingleWriter<FromGUIToProcessor, 3> fromGUIWrapper; // No need to use this directly
    double bpm = 120.f;
    int timeSignNum = 4;
    int timeSignDeno = 4;

    Parameters params;
    MidiKeyboardState keyState;
    
    Vector<ArpPreset> oasis; // 5 x Presets
    Vector<ArpPreset> favPresets;

#if !JucePlugin_IsMidiEffect
    HostManager& hostManager;
    SoundPresetBackendManager refresher;
    Sampler& sampler1;
    Sampler& sampler2;
    PI::dsp::RoomReverb& reverb;
    std::atomic<bool> sampleMissing = false;
    EA::Vector<float> volumeIndB {0.f, 0.f};
    EA::Vector<float> pan {0.f, 0.f};
    EA::Vector<float> reverbSend {-64.f, -64.f};
    EA::Vector<int> muteSound {0, 0};
    EA::Vector<int> reverbToggle {0, 0};
    std::atomic<bool> revMainToggle = true;
    
    ComboPreset comboPreset;
    int comboPresetChanged = 0;
    String currentPreset = "";
    int comboId = 0;
    bool arpSoundLock = false;

    float masterVol = 0.f;
    LinearSmoothedValue<float> rmsLeft, rmsRight;
    std::atomic<bool> loadingPlugin = false;
    PluginScannerThread* pluginScannerThread;
    
    void resetSound(int, float);
#endif
    
    EternalArpsPreset eaPreset;
    EAPresetTree eaPresetTreeA;
    EAPresetTree eaPresetTreeB;
    std::atomic<bool> guiShouldUseTreeA;
    std::atomic<TreeState> eaPresetRefreshState{ TreeState::init };

    //======= ARP DROP =========
    int transportSource = 1; //0::DAW Sync, 1::On Midi Input, 2::Self Buttons
    EA::Atomic<int> subWindow = 0; // 0 - Visualizer, 1 -  XYPad
    
    bool pauseOnMidiNoteOff = false;

    EA::Vector<Drop> drops;
    EA::Vector<PlayingNote> missedNoteOffs;
    void createDrops();
    void createTriggers();

    EA::Vector<int> rootNotes;
    EA::Atomic<double> playHeadPos = 0.f; // in Ticks

    EA::Atomic<int> loopLength = 4; // in bars

    int noteInputIdx = 0;
    std::atomic<bool> useDefaultVelocity = true;

    Vector<Trigger> triggers;
    std::pair<bool, int> splitPoint = { false, 59 }; //1::Enabled/disbled, 2::split note number
    
    int modCCAssign = 0;
    
    std::atomic<bool> playheadPlaying = false;
    std::atomic<bool> prevPlayheadPlaying = false;
    std::atomic<bool> playheadPaused = false;
    const int Resolution = 480;
    
    // Midi Learning
    std::atomic<bool> midiLearning = false;
    std::atomic<int> midiLearnFor = -1;
    EA::Vector<int> presetMidiControls { 24, 26, 28, 29, 31 }; // Midi note numbers assigned to each preset slot -  C0 to G0
    std::atomic<int> changePresetToIdx = -1;
    std::atomic<int> modWheelVal = 0;

    int getNoteNumber(String noteName);
    String getNoteName(int noteNumber);

    NoteInputSet noteInputsForGUI;
    //==========================

    //Latest Version
    bool isUpdateAvailable = false;
    String latestVersion = "";

    double pluginGUIWidthMultiplier = 1.0;
    
    std::atomic<bool> triggerMidiCapture = false;
    std::atomic<int> updateMidiCapture = 0;
    
    // This will be true till the Editor fully opens once, after that, becomes false
    bool newInstance = true;
    
    int shouldResizeUgly = -1; // 1313 will resize this ugly

    // Functions
    void serialize(EA::Reflector& ref);

    template<typename T>
    static T round_to(T value, float precision = 0.001f)
    {
        return std::round(value / precision) * precision;
    }
private:
    //Arps

    //- - - - Note Number <=> Note Name - - - - 
    Vector<String>allNoteNames;
    
    void setupAllNoteNames() {
        allNoteNames.clear();
        for (int i = 0; i < 128; i++)
            allNoteNames.push_back(MidiMessage::getMidiNoteName(i, true, true, 3));
    }

};
