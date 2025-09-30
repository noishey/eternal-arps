/*
  =============================================================================

    MultiMidiBuffer.h
    Created: 8 Mar 2024 5:19:26p
    Author:  Pitch Innovation

  =============================================================================
*/

#pragma once
#include <JuceHeader.h>

struct MultiMidiBuffer : std::array<MidiBuffer, 2>
{
    MidiBuffer& operator[](int __n) noexcept
    {
#if JUCE_WINDOWS
        return (__n <(int) size() && __n > -1) ? _Elems[(size_t)__n] : _Elems[0];
#else
        return (__n <(int) size() && __n > -1) ? __elems_[(size_t)__n] : __elems_[0];
#endif
    }

    const MidiBuffer& operator[](int __n) const noexcept
    {
#if JUCE_WINDOWS
        return (__n <(int)size() && __n > -1) ? _Elems[(size_t)__n] : _Elems[0];
#else
        return (__n <(int)size() && __n > -1) ? __elems_[(size_t)__n] : __elems_[0];
#endif

    }
    
    void addMessageToAll(const juce::MidiMessage& message, int samplePos)
    {
        for(auto& buff : *this)
            buff.addEvent(message, samplePos);
    }
    
    void clearAll()
    {
        for(auto& item : *this)
            item.clear();
    }
    
    bool isNotEmpty()
    {
        for(auto& item : *this)
        {
            if(!item.isEmpty())
                return true;
        }
        
        return false;
    }
};
