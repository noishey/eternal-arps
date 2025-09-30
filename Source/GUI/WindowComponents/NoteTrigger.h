/*
  ==============================================================================

    NoteTrigger.h
    Created: 18 Jun 2024 4:04:45pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "../../Shared/RadioButton.h"

class NoteTrigger : public juce::Component
{
public:
    enum RadioButtonIds
    {
        noteTrigger = 1001,
    };
    
    NoteTrigger(CommonGUIState& cgsToUse, int idxToUse, int pageNoToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
        , pageNo(pageNoToUse)
        , selectedStep(cgs.fromGUI.seq[cgs.state.selPair.first][cgs.state.selPair.second])
        , playedNote(0, selectedStep.noteTriggerVec[idx], true)
        , nTrig1(((pageNo * 4) + 1), selectedStep.noteTriggerVec[idx])
        , nTrig2(((pageNo * 4) + 2), selectedStep.noteTriggerVec[idx])
        , nTrig3(((pageNo * 4) + 3), selectedStep.noteTriggerVec[idx])
        , nTrig4(((pageNo * 4) + 4), selectedStep.noteTriggerVec[idx])
    {
        EA::GUI::Utils::addAndMakeVisible(this, playedNote, nTrig1, nTrig2, nTrig3, nTrig4);
        playedNote.setRadioGroupId(noteTrigger);
        nTrig1.setRadioGroupId(noteTrigger);
        nTrig2.setRadioGroupId(noteTrigger);
        nTrig3.setRadioGroupId(noteTrigger);
        nTrig4.setRadioGroupId(noteTrigger);

        playedNote.onClick = [&] { selectedStep.noteTriggerVec[idx] = 0; cgs.pushFromGUItoProcessor(); cgs.updateHistory++; };
        nTrig1.onClick = [&] { selectedStep.noteTriggerVec[idx] = ((pageNo * 4) + 1); cgs.pushFromGUItoProcessor(); cgs.updateHistory++; };
        nTrig2.onClick = [&] { selectedStep.noteTriggerVec[idx] = ((pageNo * 4) + 2); cgs.pushFromGUItoProcessor(); cgs.updateHistory++; };
        nTrig3.onClick = [&] { selectedStep.noteTriggerVec[idx] = ((pageNo * 4) + 3); cgs.pushFromGUItoProcessor(); cgs.updateHistory++; };
        nTrig4.onClick = [&] { selectedStep.noteTriggerVec[idx] = ((pageNo * 4) + 4); cgs.pushFromGUItoProcessor(); cgs.updateHistory++; };
    }
    
    void resized() override
    {
        using namespace EA::GUI::Scaling;
        figmaAutoScale(this, playedNote, 0.f, 0.f, 15.f, 15.f);
        figmaAutoScale(this, nTrig1, 0.f, 25.f, 15.f, 15.f);
        figmaAutoScale(this, nTrig2, 0.f, 50.f, 15.f, 15.f);
        figmaAutoScale(this, nTrig3, 0.f, 75.f, 15.f, 15.f);
        figmaAutoScale(this, nTrig4, 0.f, 100.f, 15.f, 15.f);
    }
    
    constexpr static float figmaWidth = 15.f;
    constexpr static float figmaHeight = 115.f;
    
private:
    CommonGUIState& cgs;
    int idx;
    int pageNo;
    StepSettings& selectedStep;
    RadioTriggerButton playedNote, nTrig1, nTrig2, nTrig3, nTrig4;
};
