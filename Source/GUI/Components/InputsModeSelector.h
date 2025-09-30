/*
  ==============================================================================

    InputsModeSelector.h
    Created: 15 Oct 2024 8:22:09am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class InputsModeSelector  : public juce::Component
{
public:
    InputsModeSelector(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();

        auto rescaled = [&](Rectangle<float> bound)
            {
                Rectangle<float> rect{ bound.getX() / figmaWidth * cW, bound.getY() / figmaHeight * cH, bound.getWidth() / figmaWidth * cW, bound.getHeight() / figmaHeight * cH };
                return rect.toNearestInt();
            };

        //Labels
        g.setFont(Custom::Fonts::jetBrainsLight().withHeight(15.f / figmaHeight * cH));

        Colour activeClr = Colour(255, 224, 101);
        Colour inActiveClr = Colours::white.withAlpha(0.36f);

        auto rTriggerBounds = rescaled(triggerBounds);
        g.setColour((cgs.fromGUI.mode == 0) ? activeClr : inActiveClr);
        g.drawFittedText("TRIGGER", rTriggerBounds, Justification::centred, 1);

        auto rSeqBounds = rescaled(seqBounds);
        g.setColour((cgs.fromGUI.mode == 1) ? activeClr : inActiveClr);
        g.drawFittedText("SEQUENCE", rSeqBounds, Justification::centred, 1);

        auto rLiveBounds = rescaled(liveBounds);
        g.setColour((cgs.fromGUI.mode == 2) ? activeClr : inActiveClr);
        g.drawFittedText("LIVE", rLiveBounds, Justification::centred, 1);

        g.setColour(inActiveClr);
        int offset = int(4.f / figmaWidth * cW);
        g.drawFittedText("|", int(rTriggerBounds.getX() + rTriggerBounds.getWidth() - offset), 0, offset * 2, int(cH), Justification::centredLeft, 1);
        g.drawFittedText("|", int(rSeqBounds.getX() + rSeqBounds.getWidth() - offset), 0, offset * 2, int(cH), Justification::centredLeft, 1);
    }

    void mouseDown(const MouseEvent& me) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto mousePosition = me.position;
        auto IsMouseInsideBounds = [&](Rectangle<float> boundsToCheck) {
            auto x = boundsToCheck.getX() / figmaWidth * cW;
            auto y = boundsToCheck.getY() / figmaHeight * cH;
            auto w = boundsToCheck.getWidth() / figmaWidth * cW;
            auto h = boundsToCheck.getHeight() / figmaHeight * cH;

            if (Rectangle<float>{ x, y, w, h }.contains(mousePosition))
                return true;
            return false;
            };

        if (IsMouseInsideBounds(triggerBounds)) {
            //stop playback
            cgs.state.playheadPlaying.store(false);
            cgs.state.playheadPaused.store(false);
            cgs.state.playHeadPos.store(0.f);

            cgs.fromGUI.mode = 0;
            cgs.pushFromGUItoProcessor();
            cgs.repaintDropsVisualizer++;
            cgs.isFilterKeyboardVisible = false;
        }

        else if (IsMouseInsideBounds(seqBounds)) {
            //stop playback
            cgs.state.playheadPlaying.store(false);
            cgs.state.playheadPaused.store(false);
            cgs.state.playHeadPos.store(0.f);

            cgs.fromGUI.mode = 1;
            cgs.pushFromGUItoProcessor();
            cgs.repaintDropsVisualizer++;
            cgs.isFilterKeyboardVisible = false;
        }

        else if (IsMouseInsideBounds(liveBounds)) {
            //stop playback
            cgs.state.playheadPlaying.store(false);
            cgs.state.playheadPaused.store(false);
            cgs.state.playHeadPos.store(0.f);

            //live mode doesn't works with DAW/Self Modes
            cgs.state.transportSource = 1; //make sure transport is only MIDI Input

            cgs.fromGUI.mode = 2;
            cgs.pushFromGUItoProcessor();
            cgs.repaintDropsVisualizer++;
            cgs.isFilterKeyboardVisible = false;
        }
        repaint();
    }

    constexpr static float figmaWidth = 240.f;
    constexpr static float figmaHeight = 20.f;

private:
    CommonGUIState& cgs;

    Rectangle<float> triggerBounds = { 0.f, 0.f, 80.f, 20.f };
    Rectangle<float> seqBounds   = { 80.f, 0.f, 80.f, 20.f };
    Rectangle<float> liveBounds  = { 160.f, 0.f, 60.f, 20.f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InputsModeSelector)
};
