/*
  ==============================================================================

    ModWheel.h
    Created: 13 Nov 2024 12:33:30pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
class ModWheel : public juce::Component
{
public:
    ModWheel(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , bg("ModWheelBg.png", false)
        , modWheelListener(cgs.state.modWheelVal, [&] { repaint(); }, false)
    {
        addAndMakeVisible(bg);
    }

    void paintOverChildren (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();
        float modVal = cgs.state.modWheelVal / 127.f;
        
        float x = 0.f / figmaWidth * currWidth;
        float y = 49.f / figmaHeight * currHeight;
        float w = 31.f / figmaWidth * currWidth;
        float h = 10.f / figmaHeight * currHeight;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.1f));
        g.setColour(Colours::white);
        g.drawFittedText(String(int(modVal * 100.f)) + "%", int(x), int(y), int(w), int(h), Justification::centred, 1);
        
        x = 9.5f / figmaWidth * currWidth;
        y = jmap(modVal, 39.f, 0.f) / figmaHeight * currHeight;
        w = 12.f / figmaWidth * currWidth;
        h = 3.f / figmaHeight * currHeight;
        g.setColour(Colour(153, 135, 61));
        g.fillRect(x, y, w, h);
    }
    
    void resized() override
    {
        using namespace EA::GUI::Scaling;
        figmaAutoScale(this, bg, 0.f, 0.f, 31.f, 74.f);
    }
    
    constexpr static float figmaWidth = 31.f;
    constexpr static float figmaHeight = 74.f;

private:
    CommonGUIState& cgs;
    PI::InstantImage bg;
    EA::AtomicListener<int> modWheelListener;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ModWheel)
};
