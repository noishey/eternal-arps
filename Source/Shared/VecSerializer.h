/*
  ==============================================================================

    VecSerializer.h
    Created: 14 May 2024 8:00:21pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

template <typename T>
class VecSerializer
{
    EA::Vector<T>& tempVec;
    String name;

public:

    VecSerializer(EA::Vector<T>& vecToUse, String nameToUse)
        : tempVec(vecToUse)
        , name(nameToUse)
    {
    }

    void serialize(EA::Reflector& ref)
    {
        if (name == "velocityVec")
            ref.addContainer("velocity", tempVec);
        else if (name == "lengthVec")
            ref.addContainer("length", tempVec);
        else if (name == "gateVec")
            ref.addContainer("gate", tempVec);
        else if (name == "tieVec")
            ref.addContainer("tie", tempVec);
        else if (name == "transposeVec")
            ref.addContainer("transpose", tempVec);
        else if (name == "delayVec")
            ref.addContainer("delay", tempVec);
        else if (name == "stepSettings")
            ref.addContainer("stepSettings", tempVec);
        else if (name == "multiSampleSoundFiles")
            ref.addContainer("sample", tempVec);
        else if (name == "noteTriggerVec")
            ref.addContainer("noteTrigger", tempVec);
        else if (name == "tempoNulti")
            ref.addContainer("tempo", tempVec);
        else if (name == "assignedTriggerNotes")
            ref.addContainer("notes", tempVec);
        else if (name == "multiSampleCategory")
            ref.addContainer("categ", tempVec);
        else if (name == "assignedName")
            ref.addContainer("name", tempVec);
        else if (name == "randomPicker")
            ref.addContainer("random", tempVec);
        else if (name == "drops")
            ref.addContainer("drop", tempVec);
        else if (name == "scaleQuantizedIntervals")
            ref.addContainer("interval", tempVec);
        else if (name == "scaleQuantizedIntervalsLive")
            ref.addContainer("liveInterval", tempVec);
        else if (name == "volumeIndB")
            ref.addContainer("vol", tempVec);
        else if (name == "panVec")
            ref.addContainer("pan", tempVec);
        else if (name == "muteSound")
            ref.addContainer("mute", tempVec);
        else if (name == "reverbToggle")
            ref.addContainer("rev", tempVec);
        else if (name == "reverbSend")
            ref.addContainer("revSend", tempVec);
        else if (name == "triggers")
            ref.addContainer("trigger", tempVec);
        else if (name == "bubbleMessages")
            ref.addContainer("message", tempVec);
        else if (name == "InnerPresets")
            ref.addContainer("InnerPreset", tempVec);
        else if (name == "noteInputs")
            ref.addContainer("noteInput", tempVec);
        else if (name == "noteInputSet")
            ref.addContainer("noteInputSetElement", tempVec);
        else if (name == "PresetMakerSets")
            ref.addContainer("PresetMakerSet", tempVec);
        else if (name == "OuterFavs")
            ref.addContainer("OuterFav", tempVec);
        else if (name == "multiNoteInputs")
            ref.addContainer("multiNoteInput", tempVec);
        else if (name == "multiInputPresets")
            ref.addContainer("multiInputPreset", tempVec);
        else if (name == "presetMidiControls")
            ref.addContainer("presetMidiControl", tempVec);
    }
};
