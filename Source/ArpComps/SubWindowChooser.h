/*
  ==============================================================================

    SubWindowChooser.h
    Created: 19 Sep 2024 6:31:28am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class SubWindowChooser : public juce::Component
{
public:
    SubWindowChooser(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto rescaled = [&](Rectangle<float>& area)
            {
                Rectangle<float> rect{ area.getX() / figmaWidth * cW, area.getY() / figmaHeight * cH, area.getWidth() / figmaWidth * cW, area.getHeight() / figmaHeight * cH };
                return rect;
            };

        auto corner = 2.f / figmaHeight * cH;
        auto thickness = 1.f / figmaHeight * cH;


        //VISULAIZER BUTTON
        auto visualizerBounds = rescaled(visualizerSelector);
        g.setColour((cgs.state.subWindow == 0) ? Colours::white : Colours::grey);
        g.drawRoundedRectangle(visualizerBounds.reduced(thickness), corner, thickness);
        g.drawFittedText("V", visualizerBounds.toNearestInt(), Justification::centred, 1);

        //XY PAD BUTTON
        auto xyPadSelectorBounds = rescaled(xyPadSelector);
        g.setColour((cgs.state.subWindow == 1) ? Colours::white : Colours::grey);
        g.drawRoundedRectangle(xyPadSelectorBounds.reduced(thickness), corner, thickness);
        g.drawFittedText("XY", xyPadSelectorBounds.toNearestInt(), Justification::centred, 1);
    }

    void mouseDown(const MouseEvent& me) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();
        auto mousePosition = me.getPosition();

        auto IsMouseInsideBounds = [&](Rectangle<float>& boundsToCheck) {
            auto x = boundsToCheck.getX() / figmaWidth * cW;
            auto y = boundsToCheck.getY() / figmaHeight * cH;
            auto w = boundsToCheck.getWidth() / figmaWidth * cW;
            auto h = boundsToCheck.getHeight() / figmaHeight * cH;

            if (Rectangle<int>{ (int)x, (int)y, (int)w, (int)h }.contains(mousePosition))
                return true;
            return false;
            };

        if (IsMouseInsideBounds(visualizerSelector))
            cgs.state.subWindow.store(0);
        else if (IsMouseInsideBounds(xyPadSelector))
            cgs.state.subWindow.store(1);
        
        getParentComponent()->repaint();
    }

    constexpr static float figmaWidth = 50.f;
    constexpr static float figmaHeight = 20.f;
private:
    CommonGUIState& cgs;

    Rectangle<float> visualizerSelector = { 0.f, 0.f, 20.f, 20.f };
    Rectangle<float> xyPadSelector = { 30.f, 0.f, 20.f, 20.f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SubWindowChooser)
};
