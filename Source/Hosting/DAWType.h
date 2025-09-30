/*
  ==============================================================================

    DAWType.h
    Created: 20 Mar 2022 9:45:39am
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

namespace RB
{
    //==============================================================================
    inline const juce::PluginHostType& getDAWType()
    {
        static juce::PluginHostType dawType;
        return dawType;
    }
}