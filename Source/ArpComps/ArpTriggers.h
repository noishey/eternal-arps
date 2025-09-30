/*
  ==============================================================================

    ArpTriggers.h
    Created: 21 Aug 2024 4:06:40pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class ArpTriggers  : public juce::Component
{
public:
    ArpTriggers(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
        
    }


    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto thickness = 1.f / figmaHeight * cH;
        auto w = 8.f / figmaWidth * cW;
        auto h = 8.f / figmaHeight * cH;
        auto corner = 4.f / figmaHeight * cH;

        auto yOffset = h + (cH - (cgs.state.triggers.size() * h)) / (cgs.state.triggers.size() - 1);

        g.setColour(Colour(54, 54, 54));
        for (int i = 0; i < cgs.state.triggers.size(); i++)
        {
            if (cgs.state.triggers[i].enabled)
                g.fillRoundedRectangle(thickness, i * yOffset, w, h, corner);
            else
                g.drawRoundedRectangle(thickness, i * yOffset, w, h, corner, thickness);
        }
    }

    void mouseDown(const MouseEvent& m) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto w = 8.f / figmaWidth * cW;
        auto h = 8.f / figmaHeight * cH;

        auto yOffset = h + (cH - (cgs.state.triggers.size() * h)) / (cgs.state.triggers.size() - 1);

        String triggersAsString = "";
        for (int i = 0; i < 8; i++)
        {
            Rectangle<float> buttonBounds = { 0.f, i * yOffset, w, h };

            if (buttonBounds.contains(m.x, m.y))
                cgs.state.triggers[i].enabled = !cgs.state.triggers[i].enabled;

            triggersAsString += cgs.state.triggers[i].enabled ? '1' : '0';
        }

        if (cgs.selectedPreset.uniqueId > 0)
            cgs.selectedPreset.triggers = triggersAsString;

        getParentComponent()->repaint();
    }

    void resized() override
    {
    
    }

    constexpr static float figmaWidth = 10.f;
    constexpr static float figmaHeight = 208.f;

private:
    CommonGUIState& cgs;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ArpTriggers)
};
