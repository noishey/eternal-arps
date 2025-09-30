/*
  ==============================================================================

    FromGUIToProcessor.cpp
    Created: 8 May 2023 8:38:53am
    Author:  Suganthan

  ==============================================================================
*/

#include "FromGUIToProcessor.h"

FromGUIToProcessor::FromGUIToProcessor()
{
    //Initialise Randomiser
    srand((unsigned) time(nullptr));

    if (JUCEApplicationBase::isStandaloneApp())
        tempoSrc = 2;

    multiNoteInputs.create(true);
    multiInputPresets.push_back(ArpPreset{});
}

void FromGUIToProcessor::serialize(EA::Reflector&)
{   
}

int FromGUIToProcessor::randomBetween(int lowerLimit, int upperLimit)
{
    return (rand() % (upperLimit - lowerLimit + 1)) + lowerLimit;
}

bool FromGUIToProcessor::withChanceOf(int truthChancePercentange)
{
    return randomBetween(0, 100) < truthChancePercentange ? true : false;
}
