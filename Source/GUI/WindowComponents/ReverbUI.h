/*
  ==============================================================================

    ReverbUI.h
    Created: 9 Aug 2024 9:50:29am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "ReverbSlider.h"

class ReverbUI : public Component, public juce::Slider::Listener
{
public:
    ReverbUI(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , roomSize("RoomSize", cgs.state.reverb, 0.0, 100.0, 1.0, 25.0)
        , earlyLevel("EarlyLevel", cgs.state.reverb, 0.0, 100.0, 1.0, 10.0)
        , latePredelay("LatePreDelay", cgs.state.reverb, 0.0, 200.0, 0.10, 50.0)
        , lateLevel("LateLevel", cgs.state.reverb, 0.0, 100.0, 1.0, 20.0)
        , lateDecay("LateDecay", cgs.state.reverb, 0.10, 30.0, 0.10, 0.5)
        , damping("Damping", cgs.state.reverb, 100.0, 16000.0, 1.0, 5500.0)
    {
        EA::GUI::Utils::addAndMakeVisible(this, roomSize, earlyLevel, latePredelay, lateLevel, lateDecay, damping);
        
        roomSize.addListener(this);
        earlyLevel.addListener(this);
        latePredelay.addListener(this);
        lateLevel.addListener(this);
        lateDecay.addListener(this);
        damping.addListener(this);
    }
 
    void resized() override
    {
        using namespace EA::GUI::Scaling;
        
        figmaAutoScale(this, roomSize, 8.f, 2.f, 36, 49);
        figmaAutoScale(this, earlyLevel, 54.f, 2.f, 36, 49);
        figmaAutoScale(this, latePredelay, 100.f, 2.f, 36, 49);
        figmaAutoScale(this, lateLevel, 146.f, 2.f, 36, 49);
        figmaAutoScale(this, lateDecay, 192.f, 2.f, 36, 49);
        figmaAutoScale(this, damping, 238.f, 2.f, 36, 49);
    }
    
    void sliderValueChanged(juce::Slider* slider) override
    {
        if (slider == &earlyLevel)
            cgs.state.reverb.setEarlyLevel(float(earlyLevel.getValue()));
        else if (slider == &latePredelay)
            cgs.state.reverb.setLatePredelay(float(latePredelay.getValue()));
        else if (slider == &lateLevel)
            cgs.state.reverb.setLateLevel(float(lateLevel.getValue()));
        else if (slider == &lateDecay)
            cgs.state.reverb.setLateDecay(float(lateDecay.getValue()));
        else if (slider == &damping)
        {
            cgs.state.reverb.setEarlyDamping(float(damping.getValue()));
            cgs.state.reverb.setLateDamping(float(damping.getValue()));
        }
        else if (slider == &roomSize)
        {
            cgs.state.reverb.setEarlyRoomSize(float(roomSize.getValue()));
            cgs.state.reverb.setLateRoomSize(float(roomSize.getValue()));
        }
    }
    
    CommonGUIState& cgs;
    ReverbSlider roomSize, earlyLevel, latePredelay, lateLevel, lateDecay, damping;
    
    constexpr static float figmaWidth = 280.f;
    constexpr static float figmaHeight = 52.f;
};
