/*
  ==============================================================================

    VirtualMIDIPortManager.cpp
    Created: 22 Jan 2023 6:31:10pm
    Author:  Suganthan

  ==============================================================================
*/

#include <JuceHeader.h>
#include "VirtualMIDIPortManager.h"

VirtualMIDIPortManager::VirtualMIDIPortManager()
{
    if (juce::String str = ProjectInfo::projectName; str.isNotEmpty())
        name = str + EASY_OBFUS_JS(" STANDALONE");
    else
    {
        jassertfalse;
        name = EASY_OBFUS("Pitch Innovations MIDI Out");
    }

    init();
}
