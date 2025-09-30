/*
  ==============================================================================

    Trigger.h
    Created: 26 Aug 2024 11:51:13am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "JuceHeader.h"

struct Trigger
{
    Trigger(int idxToSet)
        : idx(idxToSet)
    {
    }

    Trigger() {}

    int idx = 0;

    bool enabled = true;
    double tickPos = 0.f;

    void serialize(EA::Reflector& ref)
    {
        ref.add("idx", idx);
        ref.add("state", enabled);
    }
};