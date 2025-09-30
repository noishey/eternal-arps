/*
  ==============================================================================

    CommonProcessorState.h
    Created: 8 May 2023 8:35:52am
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include "State.h"

struct CurrentlyPlayingSeqNotes : EA::Vector<MidiMessage>
{
    CurrentlyPlayingSeqNotes(std::atomic<int>& sizeToUpdate)
                            : vecSize(sizeToUpdate)
    {
    }
    
    void push_back(const MidiMessage& msg)
    {
        EA::Vector<MidiMessage>::push_back(msg);
        updateVecSize();
    }
    
    void removeAt(int index)
    {
        EA::Vector<MidiMessage>::removeAt(index);
        updateVecSize();
    }
    
    void clear()
    {
        EA::Vector<MidiMessage>::clear();
        updateVecSize();
    }
    
    void copyFrom(Vector& other)
    {
        container = other.getVector();
    }
    
private:
    
    void updateVecSize() { vecSize = size(); }
    std::atomic<int>& vecSize;
};

struct CommonProcessorState
{
    CommonProcessorState(State& stateToUse) 
        : state(stateToUse)
        , fromGUI(state.fromGUIWrapper.getForReader())
    {        
    }
    
    State& state;
    FromGUIToProcessor* fromGUI;

    // Called by ProcessBlock in its block start
	bool shouldRTupdateForGUIdata()					            { return state.fromGUIWrapper.shouldReaderPull.load(); }
	void pullGUIdataForRT()					                    { fromGUI = state.fromGUIWrapper.pullForReader(); }
    
    void serialize(EA::Reflector&)
    {
    }
};
