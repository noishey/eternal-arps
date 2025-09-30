/*
  ==============================================================================

    ReverbToggle.h
    Created: 13 Sep 2024 5:10:52pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
class ReverbMainToggle  : public juce::Component
{
public:
    ReverbMainToggle(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();

        float x = 0.f / figmaWidth * currWidth;
        float y = 0.f / figmaHeight * currHeight;
        float w = 12.f / figmaWidth * currWidth;
        float h = 12.f / figmaHeight * currHeight;
        auto affineTransformPath = powerIcon.getTransformToScaleToFit(x, y, w, h, true);
        
        colour = Colour(255, 255, 255);
        
        if (!cgs.state.revMainToggle)
            colour = colour.withAlpha(0.3f);
        
        g.setColour(colour);
        g.fillPath(powerIcon, affineTransformPath);
    }

    void mouseDown(const MouseEvent&) override
    {
        cgs.state.revMainToggle.store(!cgs.state.revMainToggle);
        repaint();
    }
    
    constexpr static float figmaWidth = 12.f;
    constexpr static float figmaHeight = 12.f;

private:
    CommonGUIState& cgs;
    Colour colour;
    Path powerIcon = Drawable::parseSVGPath("M9.48387 1.78809C11.0081 2.85952 12 4.6119 12 6.59523C12 9.85237 9.31936 12.4928 6.0121 12.5C2.70968 12.5071 0.00484312 9.85713 4.41572e-06 6.60475C-0.00241494 4.62142 0.98952 2.86428 2.51129 1.79047C2.79436 1.59286 3.18871 1.67619 3.35807 1.97381L3.74033 2.64285C3.88307 2.89285 3.81533 3.20952 3.58065 3.38095C2.57662 4.11428 1.93549 5.27618 1.93549 6.59285C1.93307 8.79047 3.73791 10.5952 6 10.5952C8.21613 10.5952 10.079 8.82856 10.0645 6.56904C10.0573 5.33571 9.46694 4.14523 8.41694 3.37857C8.18226 3.20714 8.11694 2.89047 8.25968 2.64285L8.64194 1.97381C8.81129 1.67857 9.20323 1.59047 9.48387 1.78809ZM6.96774 6.78571V1.07143C6.96774 0.754762 6.70887 0.5 6.3871 0.5H5.61291C5.29113 0.5 5.03226 0.754762 5.03226 1.07143V6.78571C5.03226 7.10237 5.29113 7.35713 5.61291 7.35713H6.3871C6.70887 7.35713 6.96774 7.10237 6.96774 6.78571Z");

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ReverbMainToggle)
};

//==============================================================================

class ReverbToggle  : public juce::Component
{
public:
    ReverbToggle(CommonGUIState& cgsToUse, int idxToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
    {
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();

        float x = 0.f / figmaWidth * currWidth;
        float y = 0.f / figmaHeight * currHeight;
        float w = 12.f / figmaWidth * currWidth;
        float h = 12.f / figmaHeight * currHeight;
        auto affineTransformPath = powerIcon.getTransformToScaleToFit(x, y, w, h, true);
        
        if (idx == 0) colour = Colour(243, 209, 82).withAlpha(0.72f);
        else colour = Colour(243, 82, 82).withAlpha(0.72f);
        
        if (!cgs.state.reverbToggle[idx])
            colour = colour.withAlpha(0.3f);
        
        g.setColour(colour);
        g.fillPath(powerIcon, affineTransformPath);
    }

    void mouseDown(const MouseEvent&) override
    {
        if(!isEnabled())
            return;
        cgs.state.reverbToggle[idx] = !cgs.state.reverbToggle[idx];
        cgs.repaintReverbKnob++;
        repaint();
    }
    
    constexpr static float figmaWidth = 12.f;
    constexpr static float figmaHeight = 12.f;

private:
    CommonGUIState& cgs;
    int idx;
    Colour colour;
    Path powerIcon = Drawable::parseSVGPath("M9.48387 1.78809C11.0081 2.85952 12 4.6119 12 6.59523C12 9.85237 9.31936 12.4928 6.0121 12.5C2.70968 12.5071 0.00484312 9.85713 4.41572e-06 6.60475C-0.00241494 4.62142 0.98952 2.86428 2.51129 1.79047C2.79436 1.59286 3.18871 1.67619 3.35807 1.97381L3.74033 2.64285C3.88307 2.89285 3.81533 3.20952 3.58065 3.38095C2.57662 4.11428 1.93549 5.27618 1.93549 6.59285C1.93307 8.79047 3.73791 10.5952 6 10.5952C8.21613 10.5952 10.079 8.82856 10.0645 6.56904C10.0573 5.33571 9.46694 4.14523 8.41694 3.37857C8.18226 3.20714 8.11694 2.89047 8.25968 2.64285L8.64194 1.97381C8.81129 1.67857 9.20323 1.59047 9.48387 1.78809ZM6.96774 6.78571V1.07143C6.96774 0.754762 6.70887 0.5 6.3871 0.5H5.61291C5.29113 0.5 5.03226 0.754762 5.03226 1.07143V6.78571C5.03226 7.10237 5.29113 7.35713 5.61291 7.35713H6.3871C6.70887 7.35713 6.96774 7.10237 6.96774 6.78571Z");

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ReverbToggle)
};
