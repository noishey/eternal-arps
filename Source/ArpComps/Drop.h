/*
  ==============================================================================

    Drop.h
    Created: 22 Aug 2024 4:16:33pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

struct Drop
{
    Drop(int idxToSet)
        : idx(idxToSet)
    {
    }

    Drop()
    {}

    int getNoteNumOffset()
    {
        return (12 * noteOctaveOffset) + noteIntervalOffset;
    }

    int getNoteNumOffsetOctaveLimitedTo(int octaveLimit)
    {
        return (12 * (noteOctaveOffset % octaveLimit)) + noteIntervalOffset;
    }

    int idx = 0;
    int noteOctaveOffset = 0;
    int noteIntervalOffset = 0;

    bool playing = false; // true, when noteOn message is added;
    int playingNoteNum = 0;
    double passedTicks = 0.f;

    double fOffsetTickPos = 0.f;
    double evenOffsetTickPos = 0.f;

    double ppqPos = 0.f; // accounts all ie,... F.off + Even.Off + Global.Off + Playhead offset

    void serialize(EA::Reflector& ref)
    {
        ref.add("idx", idx);
    }
};

//=========================================================================
//=========================================================================
struct PlayingNote
{
    int noteNum = -1;
    double passedTicks = 0.f;
};
