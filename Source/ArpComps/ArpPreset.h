/*
  ==============================================================================

    ArpPreset.h
    Created: 23 Sep 2024 4:12:08pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "JuceHeader.h"

struct ArpPreset
{
    int uniqueId = 0;

    /* Group Id - colouring based on Time singnatures
    
    1 - 4/4,2/4
    2 - 3/4,6/8
    3 - 5/8,5/4
    4 - 7/8
    5 - 9/8
    6 - 11/8
    7 - 13/8

    */
    int groupId = 0;

    String loopLength = "4", notesCount = "7";
    String fOffset = "0", evenOffset = "0", globalOffset = "0";

    String xName, yName; // Name of x,y axis's set params in XYPad during saving the preset

    String triggers, intervals, mutes;

    void serialize(EA::Reflector& ref)
    {
        ref.add("id", uniqueId);
        ref.add("groupId", groupId);

        ref.add("loopLength", loopLength);
        ref.add("notesCount", notesCount);

        ref.add("fOffset", fOffset);
        ref.add("evenOffset", evenOffset);
        ref.add("globalOffset", globalOffset);

        ref.add("xName", xName);
        ref.add("yName", yName);

        ref.add("triggers", triggers);
        ref.add("mutes", mutes);

        ref.add("intervals", intervals);

        if (ref.isLoading())
            updatePpq();
    }
    void updatePpq()
    {
        ppqPos.clear();

        if (uniqueId < 1) return;
        
        float fOff = fOffset.getFloatValue();
        float evenOff = evenOffset.getFloatValue();
        float globalOff = globalOffset.getFloatValue();
        
        for (int i = 0; i < notesCount.getIntValue(); i++)
        {
            float dropFVal = 1.f - (fOff * i);
            float dropEVal = (i % 2 == 0) ? 0.f : evenOff;
            
            auto finalPpqPos = dropFVal + dropEVal - globalOff;

            while (true) {
                if (finalPpqPos < 0.f)
                    finalPpqPos += 1.f;

                if (finalPpqPos >= 1.f)
                    finalPpqPos -= 1.f;

                if (finalPpqPos >= 0.f && finalPpqPos < 1.f)
                    break;
            }
            
            ppqPos.push_back(finalPpqPos);
        }
    }

    inline float getPpq(int idx) 
    { 
        if (idx < ppqPos.size())
            return ppqPos[idx];

        return -1.f; 
    }

private:
    EA::Vector<float> ppqPos;
};
