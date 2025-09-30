/*
  ==============================================================================

    NoteInput.h
    Created: 1 Oct 2024 8:23:45am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "JuceHeader.h"
#include "../Shared/VecSerializer.h"

struct Input
{
    int interval;
    bool mute;

    void serialize(EA::Reflector& ref)
    {
        ref.add("interval", interval);
        ref.add("mute", mute);
    }
    
    void operator << (Input inp)
    {
        interval = inp.interval;
        mute = inp.mute;
    }
};

struct NoteInputSet : EA::Vector<Input>
{
    NoteInputSet() {}

    NoteInputSet(bool autoFill)
    {
        if (autoFill)
            container = { {0,true},{4, true},{7, true},{17, true} }; // Add 11
    }
    void serialize(EA::Reflector& ref)
    {
        auto inputsVecSerializer = VecSerializer<Input>(*this, "noteInputSet");
        ref.addChild("noteInputSet", inputsVecSerializer);
    }
};