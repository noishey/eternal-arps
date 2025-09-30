/*
  ==============================================================================

    State.cpp
    Created: 27 Apr 2023 5:19:53pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "State.h"

#if !JucePlugin_IsMidiEffect
State::State(HostManager& hostManagerToUse, Sampler& p1, Sampler& p2, PI::dsp::RoomReverb& reverbToUse)
    : hostManager(hostManagerToUse)
    , refresher(hostManager)
    , sampler1(p1)
    , sampler2(p2)
    , reverb(reverbToUse)
    , comboPreset(refresher, sampler1, sampler2, volumeIndB, pan, reverbSend, muteSound, reverbToggle, fromGUIWrapper.getForWriter())
    , pluginScannerThread(nullptr)
    , eaPreset(oasis, refresher, sampler1, arpSoundLock)
    , eaPresetTreeA(eaPreset)
    , eaPresetTreeB(eaPreset)
{   
    createTriggers();
    setupAllNoteNames();
    
    if(drops.size() == 0)
        createDrops();
}

#else 
State::State()
    : eaPreset(oasis)
    , eaPresetTreeA(eaPreset)
    , eaPresetTreeB(eaPreset)
{
    createTriggers();
    setupAllNoteNames();

    if (drops.size() == 0)
        createDrops();
}
#endif

#if !JucePlugin_IsMidiEffect
State::~State()
{
    if (pluginScannerThread != nullptr)
    {
        pluginScannerThread->stopThread(100);
        delete pluginScannerThread;
        pluginScannerThread = nullptr;
    }
}
#endif

void State::createDrops()
{
    //before reseting Drops, save the pending NoteOff's data
    for (int i = 0; i < drops.size(); i++)
        if (drops[i].playing) 
        {
            PlayingNote playingNote;
            playingNote.noteNum = drops[i].playingNoteNum;
            playingNote.passedTicks = drops[i].passedTicks;

            missedNoteOffs.push_back(playingNote);
        }

    EA::Vector<Drop> newDrops;
    for (int i = 0; i < params.notesCount.get(); i++)
        newDrops.create(i);

    drops = newDrops;
}

void State::createTriggers()
{
    triggers.clear();
    for (int i = 0; i < 8; i++)
        triggers.create(i);
}

int State::getNoteNumber(String noteName)
{
    for (int i = 0; i < allNoteNames.size(); i++)
        if(allNoteNames[i].equalsIgnoreCase(noteName))
            return i;
    
    return -1;
}

String State::getNoteName(int noteNumber)
{
    if (noteNumber < 0 || noteNumber >= allNoteNames.size()) 
        return "";

    return allNoteNames[noteNumber];
}

void State::serialize(EA::Reflector& ref)
{
    ref.add("init", init);
    
    ref.addChild("Params", params);
    ref.addChild("ArpPreset", eaPreset);

    ref.add("loopLength", loopLength);

    ref.add("transportSource", transportSource);
    ref.add("pauseOnMidiNoteOff", pauseOnMidiNoteOff);

    ref.add("splitMode", splitPoint.first);
    ref.add("splitNoteNumber", splitPoint.second);
    
    ref.add("modCCAssign", modCCAssign);
    ref.add("useDefaultVelocity", useDefaultVelocity);

    if (ref.isSaving())
    {
        auto fromGUIForReader = fromGUIWrapper.getForReader();
        
        auto multiInputsSerializer = VecSerializer<NoteInputSet>(fromGUIForReader->multiNoteInputs, "multiNoteInputs");
        ref.addChild("multiNoteInputs", multiInputsSerializer);

        ref.addChild("singleNoteInputs", fromGUIForReader->singleNoteInputs);
        ref.add("noteInputsSrcChanger", fromGUIForReader->changeInputsSource);
        ref.add("inputMode", fromGUIForReader->mode);
        ref.add("scaleQuantizedRoot", fromGUIForReader->sQRootSeq);
        ref.add("scaleQuantizedRootLive", fromGUIForReader->sQRootLive);

        auto helper1 = VecSerializer<int>{ fromGUIForReader->sQIntervalsSeq, "scaleQuantizedIntervals" };
        ref.addChild("scaleQuantizedIntervals", helper1);

        auto sqLiveHelper = VecSerializer<int>{ fromGUIForReader->sQIntervalsLive, "scaleQuantizedIntervalsLive" };
        ref.addChild("scaleQuantizedIntervalsLive", sqLiveHelper);

        ref.add("friendlyMessageLoader", friendlyMessageLoader);
    }
    else if (ref.isLoading())
    {
        auto& fromGUIForWriter = fromGUIWrapper.getForWriter();
        
        auto multiInputsSerializer = VecSerializer<NoteInputSet>(fromGUIForWriter.multiNoteInputs, "multiNoteInputs");
        ref.addChild("multiNoteInputs", multiInputsSerializer);

        ref.addChild("singleNoteInputs", fromGUIForWriter.singleNoteInputs);
        ref.add("noteInputsSrcChanger", fromGUIForWriter.changeInputsSource);
        ref.add("inputMode", fromGUIForWriter.mode);
        ref.add("scaleQuantizedRoot", fromGUIForWriter.sQRootSeq);
        ref.add("scaleQuantizedRootLive", fromGUIForWriter.sQRootLive);

        auto helper1 = VecSerializer<int>{ fromGUIForWriter.sQIntervalsSeq, "scaleQuantizedIntervals" };
        ref.addChild("scaleQuantizedIntervals", helper1);

        auto sqLiveHelper = VecSerializer<int>{ fromGUIForWriter.sQIntervalsLive, "scaleQuantizedIntervalsLive" };
        ref.addChild("scaleQuantizedIntervalsLive", sqLiveHelper);

        fromGUIWrapper.pushFromWriter();

        ref.add("friendlyMessageLoader", friendlyMessageLoader);
    }
    
    auto helper2 = VecSerializer<Drop>{ drops, "drops" };
    ref.addChild("drops", helper2);

    auto triggersSerializer = VecSerializer<Trigger>{ triggers, "triggers" };
    ref.addChild("triggers", triggersSerializer);
    
    auto helper3 = VecSerializer<int>{ presetMidiControls, "presetMidiControls"};
    ref.addChild("presetMidiControls", helper3);
    
#if !JucePlugin_IsMidiEffect
    ref.add("masterVol", masterVol);
    ref.add("revMainToggle", revMainToggle);
    ref.add("arpSoundLock", arpSoundLock);
    ref.add("comboId", comboId);
    ref.addChild("comboPreset", comboPreset);
#endif
}

#if !JucePlugin_IsMidiEffect
void State::resetSound(int i, float revSendLvl)
{
    comboId = -1;
    reverbSend[i] = revSendLvl;
    reverbToggle[i] = 1;
    muteSound[i] = 0;
    volumeIndB[i] = 0.f;
    pan[i] = 0.f;
    
    comboPresetChanged++;
}
#endif
