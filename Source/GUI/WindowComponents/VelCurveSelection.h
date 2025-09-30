/*
  ==============================================================================

    VelCurveSelection.h
    Created: 17 Sep 2024 2:19:29pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================

class VelCurveSelection : public juce::ComboBox
{
public:
    VelCurveSelection(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , presetChanged(cgs.state.comboPresetChanged, [&] { comboDefinition(); }, false)
    {
        comboDefinition();
        
        onChange = [&]
        {
            if (getSelectedItemIndex() != cgs.fromGUI.velCurve)
            {
                cgs.fromGUI.velCurve = getSelectedItemIndex();
                cgs.pushFromGUItoProcessor();
            }
        };
    }
    
    void comboDefinition()
    {
        clear();
        addItemList({"Linear", "Soft", "Hard"}, 1);
        setSelectedItemIndex(cgs.fromGUI.velCurve);
    }
    
    void paint (juce::Graphics& g) override
    {
        float currHeight = getLocalBounds().toFloat().getHeight();
        float currWidth = getLocalBounds().toFloat().getWidth();
        
        float cornerSize = 3.5f / figmaWidth * currWidth;
   
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.fillRoundedRectangle(getLocalBounds().toFloat(), cornerSize);

        //text
        float x = 3.f / figmaWidth * currWidth;
        float y = 2.f / figmaHeight * currHeight;
        float w = 32.f / figmaWidth * currWidth;
        float h = 14.f / figmaHeight * currHeight;
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.setFont(Custom::Fonts::satoshiLight().withHeight(h));
        g.drawFittedText(getText(), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }
    
    void mouseMove(const MouseEvent&) override
    {
        cgs.isVelCurveHover = true;
    }
    
    void mouseExit(const MouseEvent&) override
    {
        cgs.isVelCurveHover = false;
    }
    
    constexpr static float figmaWidth = 38.f;
    constexpr static float figmaHeight = 18.f;
    
    CommonGUIState& cgs;
    EA::ValueListener<int> presetChanged;
    
private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VelCurveSelection)
};
