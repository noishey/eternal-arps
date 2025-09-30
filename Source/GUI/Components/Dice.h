/*
  ==============================================================================

    Dice.h
    Created: 9 Oct 2024 5:48:24pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class Dice : public juce::Component, public Timer
{
public:
    Dice(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , diceClickListener(cgs.diceClicked,[&]{ animateDice(); }, false)
    {
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto thickness = 1.5f / figmaWidth * cW;

        //border
        (cgs.diceClicked)
            ? g.setColour(Colour(88, 60, 16).brighter(0.1f))
            : g.setColour(Colour(88, 60, 16));
        g.drawEllipse(bounds.reduced(thickness), 3.f / figmaWidth * cW);

        //icon
        auto x = 20.f / figmaWidth * cW;
        auto y = 20.f / figmaHeight * cH;
        auto w = 46.f / figmaWidth * cW;
        auto h = 46.f / figmaHeight * cH;
        thickness = 3.f / figmaWidth * cW;
        
        if (cgs.diceClicked)
        {
            angle += 0.1f;
            (count % 2 == 0) ? factor = 2.f : factor = -2.f;
            count++;
        }
        else
        {
            factor = 0.f;
            count = 0;
        }
        
        auto transform = icon.getTransformToScaleToFit({ x, y, w, h }, false, Justification::centred).rotated(angle, cW / 2, cH / 2).translated(factor, 0.f);
        g.strokePath(icon, PathStrokeType(thickness, PathStrokeType::beveled, PathStrokeType::EndCapStyle::rounded), transform);
    }
    
    void mouseUp(const MouseEvent&) override
    {
        if (cgs.diceClicked || !isTimerRunning())
        {
            cgs.loadTimeSignBasedOasis();
            cgs.state.eaPreset.setDirty(true);
            cgs.updateHistory++;
        }

    }
    
    void mouseDown(const MouseEvent& me) override
    {
        Path ellipse;
        ellipse.addEllipse(getLocalBounds().toFloat());

        if (ellipse.contains(me.getPosition().toFloat()))
        {
            cgs.diceClicked = true;
            animateDice();
        }
    }
    
    void timerCallback() override
    {
        repaint();
    }
    
    void animateDice()
    {
        repaint();
        startTimer(30);
        callAfterDelay(300, [&](){ cgs.diceClicked = false; stopTimer(); repaint(); });
    }

    constexpr static float figmaWidth = 86.f;
    constexpr static float figmaHeight = 86.f;
private:
    CommonGUIState& cgs;
    float angle = 0.f, factor = 0.f;
    int count = 0;

    EA::ValueListener<bool> diceClickListener;
    
    Path icon = Drawable::parseSVGPath("M28.2954 10.2999L34.4165 34.3066M28.2954 10.2999L46.3529 17.6235M28.2954 10.2999L30.5623 1.83977M28.2954 10.2999L9.61183 7.7788M28.2954 10.2999L11.1143 28.0628M34.4165 34.3066L46.3529 17.6235M34.4165 34.3066L11.1143 28.0628M34.4165 34.3066L19.0768 44.7043M34.4165 34.3066L40.6941 38.7425M46.3529 17.6235L30.5623 1.83977M46.3529 17.6235L40.6941 38.7425M30.5623 1.83977L9.61183 7.7788M40.6941 38.7425L19.0768 44.7043M19.0768 44.7043L3.95303 28.8977M19.0768 44.7043L11.1143 28.0628M3.95303 28.8977L9.61183 7.7788M3.95303 28.8977L11.1143 28.0628M9.61183 7.7788L11.1143 28.0628");
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Dice)
};
