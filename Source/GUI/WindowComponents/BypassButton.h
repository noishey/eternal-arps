/*
  ==============================================================================

    BypassButton.h
    Created: 7 Jun 2024 6:08:40pm
    Author:  Ananthakrishnan

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class BypassButton  : public juce::Component
{
public:
    BypassButton(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        
        float x = 1.5f / figmaWidth * currWidth;
        auto affineTransformPath = powerIcon.getTransformToScaleToFit(bounds.reduced(x), true);
        
        (cgs.state.params.sequencerBypass)
            ? g.setColour(Colour(180, 76, 76))
            : g.setColour(Colour(180, 159, 76));
        
        g.fillPath(powerIcon, affineTransformPath);
    }

    void mouseDown(const MouseEvent&) override
    {
        cgs.state.params.sequencerBypass->beginChangeGesture();
        cgs.state.params.sequencerBypass.set(!cgs.state.params.sequencerBypass.get());
        cgs.state.params.sequencerBypass->endChangeGesture();
        repaint();
    }
    
    constexpr static float figmaWidth = 18.f;
    constexpr static float figmaHeight = 18.f;

private:
    CommonGUIState& cgs;
    Path powerIcon = Drawable::parseSVGPath("M5.594 3.29791C5.66206 3.26915 5.72378 3.22727 5.77566 3.17466C5.82753 3.12204 5.86853 3.05973 5.89631 2.99127C5.9241 2.92281 5.93813 2.84954 5.93761 2.77566C5.93708 2.70178 5.92201 2.62872 5.89325 2.56066C5.86449 2.49261 5.82261 2.43088 5.76999 2.37901C5.71738 2.32714 5.65506 2.28614 5.5866 2.25835C5.51814 2.23056 5.44488 2.21653 5.371 2.21706C5.29711 2.21758 5.22406 2.23265 5.156 2.26141C3.83104 2.82076 2.70044 3.75839 1.90563 4.957C1.11083 6.15561 0.687115 7.56198 0.6875 9.00016C0.6875 13.0389 3.96125 16.3127 8 16.3127C12.0388 16.3127 15.3125 13.0389 15.3125 9.00016C15.3129 7.56198 14.8892 6.15561 14.0944 4.957C13.2996 3.75839 12.169 2.82076 10.844 2.26141C10.7759 2.23265 10.7029 2.21758 10.629 2.21706C10.5551 2.21653 10.4819 2.23056 10.4134 2.25835C10.3449 2.28614 10.2826 2.32714 10.23 2.37901C10.1774 2.43088 10.1355 2.49261 10.1068 2.56066C10.078 2.62872 10.0629 2.70178 10.0624 2.77566C10.0619 2.84954 10.0759 2.92281 10.1037 2.99127C10.1315 3.05973 10.1725 3.12204 10.2243 3.17466C10.2762 3.22727 10.3379 3.26915 10.406 3.29791C11.7204 3.85435 12.802 4.84792 13.4679 6.11039C14.1337 7.37286 14.3428 8.82665 14.0597 10.2256C13.7766 11.6245 13.0188 12.8826 11.9145 13.7869C10.8102 14.6912 9.42729 15.186 8 15.1877C6.57132 15.1886 5.18633 14.6951 4.08015 13.7909C2.97397 12.8868 2.21476 11.6277 1.9314 10.2274C1.64804 8.82709 1.85798 7.37188 2.5256 6.10878C3.19322 4.84568 4.27736 3.85252 5.594 3.29791Z M7.3 1.2C7.3 0.8134 7.6134 0.5 8 0.5C8.3866 0.5 8.7 0.813401 8.7 1.2V8.8C8.7 9.1866 8.3866 9.5 8 9.5C7.6134 9.5 7.3 9.1866 7.3 8.8V1.2Z");

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BypassButton)
};
