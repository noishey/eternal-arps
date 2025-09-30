/*
  ==============================================================================

    FromGUIToProcessor.h
    Created: 8 May 2023 8:38:53am
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include<ea_data_structures/ea_data_structures.h>
#include<ea_common/ea_common.h>
#include "../ArpComps/NoteInput.h"
#include "../ArpComps/ArpPreset.h"


struct FromGUIToProcessor
{
    FromGUIToProcessor();

    int soundOctaveTranspose1 = 0;
    int soundOctaveTranspose2 = 0;
    int velLimitLow = 70;
    int velLimitUp = 120;
    int velCurve = 2;                                   // 0 - Linear, 1 - Soft, 2 - Hard

    //Settings Window - variables
    int tempoSrc = 1;                                   // 1 - Tempo External(from DAW), 2 - Tempo Internal
    double UIbpm = 120.f;                               // default BPM is set for Standalone

    bool isMidiCapturing = false;

    //==== Mode Variables ======
    int mode = 0;                                       // 0 - Trigger, 1 - Sequence, 2 - Live
    
    //Single
    NoteInputSet singleNoteInputs{ true };
    bool singleInputsLocked = false;
    
    //live
    int liveRootNote = -1;
    EA::Vector<int> liveNotes;
    
    //Multi
    bool canUpdateOffsetsFromPreset = true;
    int changeInputsSource = 1; //0::OnPlay, 1::OnTime
    float seqInputslength = 1; //in bars
    EA::Vector<NoteInputSet> multiNoteInputs;
    EA::Vector<ArpPreset> multiInputPresets;
    
    bool multiSeqEnabled = true;
    //---------------------------
    //scale quantization
    int sQRootLive = 0;
    EA::Vector<int> sQIntervalsLive = { 0,1,2,3,4,5,6,7,8,9,10,11 }; //Chromatic

    int sQRootSeq = 0;
    EA::Vector<int> sQIntervalsSeq = { 0,2,3,5,7,8,10 }; // Minor
    //---------------------------
    
    void serialize(EA::Reflector& ref);
    
    static int randomBetween(int lowerLimit, int upperLimit);
    static bool withChanceOf(int truthChancePercentange);  // 80% -> Returns random bool with 80% chance of 'True' & 20% chance of 'False'
};
