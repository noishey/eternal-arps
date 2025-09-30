/*
  ==============================================================================

    History.h
    Created: 17 Aug 2023 11:48:30am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "JuceHeader.h"

// Maintains History of Plugin which aids in Undo / Redo Functionality
class History
{
public:
    History()
    {}

    double scatter = 0.f;
    double variation = 0.f;
    double start = 0.f;

    double gate = 0.f;
    int notesCount = 0;
    int speed = 0.f;

    int sqRootLive = 0, sqRootSeq = 0;
    EA::Vector<int> sQIntervalsLive, sQIntervalsSeq;

    int selRing = -1, selFavIdx = -1, selPresetMakerIdx = -1;
    EA::Vector<ArpPreset> oasis, favPresets;

    //inputs
    NoteInputSet singleNoteInputs;
    EA::Vector<NoteInputSet> multiNoteInputs;
    EA::Vector<ArpPreset> multiInputPresets;
};
