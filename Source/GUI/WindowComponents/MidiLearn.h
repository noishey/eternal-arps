/*
  ==============================================================================

    MidiLearn.h
    Created: 12 Nov 2024 11:34:59am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
class MidiLearn : public juce::Component, juce::Timer
{
public:
    MidiLearn(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , learnText("MIDI LEARN", 0.9f, Justification::left, Colour(255, 255, 255), Custom::Fonts::satoshiRegular())
        , midiLearnListener(cgs.state.midiLearning, [&](){ if (!cgs.state.midiLearning && cgs.state.midiLearnFor == -1) stopTimer(); }, false)
    {
        addAndMakeVisible(learnText);
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto currWidth = bounds.getWidth();
        auto currHeight = bounds.getHeight();
        auto reduceFactor = 1.f / figmaWidth * currWidth;
        auto inReduceFactor = 1.4f / figmaWidth * currWidth;
        auto corner = 4.f / figmaWidth * currWidth;
        auto inCorner = 3.f / figmaWidth * currWidth;
        auto thickness = 1.f / figmaWidth * currWidth;
        
        g.setColour(Colours::white.withAlpha(0.3f));
        g.drawRoundedRectangle(bounds.reduced(reduceFactor), corner, thickness);
        
        if (cgs.skinIdx == 1)
            g.setColour(Colour(0, 0, 0));
        else
            g.setColour(Colour(38, 40, 48));
        g.fillRoundedRectangle(bounds.reduced(inReduceFactor), inCorner);
        
        auto x = 4.5f / figmaWidth * currWidth;
        auto y = 5.5f / figmaHeight * currHeight;
        auto w = 10.f / figmaWidth * currWidth;
        auto h = 10.f / figmaHeight * currHeight;
        Rectangle<float> rect {x, y, w, h};
        
        auto affineTransformPath = midiIcon.getTransformToScaleToFit(rect, false, Justification::centred);
        if (cgs.skinIdx == 1)
        {
            if (red && cgs.state.midiLearning)
                g.setColour(Colour(234, 41, 41));
            else
                g.setColour(Colour(255, 255, 255));
        }
        else
        {
            if (red && cgs.state.midiLearning)
                g.setColour(Colour(234, 41, 41));
            else
                g.setColour(Colour(156, 164, 194));
        }
        g.fillPath(midiIcon, affineTransformPath);
        
        if (cgs.skinIdx == 1)
            g.setColour(Colour(255, 255, 255));
        else
            g.setColour(Colour(156, 164, 194));
            
        x = 19.f / figmaWidth * currWidth;
        y = 4.5f / figmaHeight * currHeight;
        w = 65.f / figmaWidth * currWidth;
        h = 12.f / figmaHeight * currHeight;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h * 1.f));
        g.drawFittedText(learnText.text, (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }
    
    void mouseDown(const MouseEvent&) override
    {
        cgs.state.midiLearning.store(!cgs.state.midiLearning);
        
        if (cgs.state.midiLearning)
        {
            startTimer(800);
            red = true;
            repaint();
        }
        else
        {
            stopTimer();
            red = false;
            repaint();
        }
    }
    
    void timerCallback() override
    {
        red = !red;
        repaint();
    }

    constexpr static float figmaWidth = 91.f;
    constexpr static float figmaHeight = 21.f;
    
    CommonGUIState& cgs;
private:
    PI::LockedLabel learnText;
    bool red = false;
    Path midiIcon = Drawable::parseSVGPath(EASY_OBFUS("M5.5 0.5C6.15661 0.5 6.80679 0.629329 7.41342 0.880602C8.02005 1.13188 8.57124 1.50017 9.03553 1.96447C9.49983 2.42876 9.86812 2.97995 10.1194 3.58658C10.3707 4.19321 10.5 4.84339 10.5 5.5C10.5 6.82608 9.97322 8.09785 9.03553 9.03553C8.09785 9.97322 6.82608 10.5 5.5 10.5C4.84339 10.5 4.19321 10.3707 3.58658 10.1194C2.97995 9.86812 2.42876 9.49983 1.96447 9.03553C1.02678 8.09785 0.5 6.82608 0.5 5.5C0.5 4.17392 1.02678 2.90215 1.96447 1.96447C2.90215 1.02678 4.17392 0.5 5.5 0.5ZM9.59 5.5C9.59 3.59 8.275 1.98 6.5 1.535V2.5H4.5V1.535C3.61728 1.75803 2.83414 2.26903 2.27449 2.98716C1.71483 3.7053 1.41063 4.58955 1.41 5.5C1.41 6.58474 1.84091 7.62504 2.60793 8.39207C3.37496 9.15909 4.41526 9.59 5.5 9.59C6.58474 9.59 7.62504 9.15909 8.39207 8.39207C9.15909 7.62504 9.59 6.58474 9.59 5.5ZM3 4.82C3.18035 4.82 3.35331 4.89164 3.48083 5.01917C3.60836 5.14669 3.68 5.31965 3.68 5.5C3.68 5.68035 3.60836 5.85331 3.48083 5.98083C3.35331 6.10836 3.18035 6.18 3 6.18C2.625 6.18 2.32 5.875 2.32 5.5C2.32 5.125 2.625 4.82 3 4.82ZM8 4.82C8.18035 4.82 8.35331 4.89164 8.48083 5.01917C8.60836 5.14669 8.68 5.31965 8.68 5.5C8.68 5.68035 8.60836 5.85331 8.48083 5.98083C8.35331 6.10836 8.18035 6.18 8 6.18C7.81965 6.18 7.64669 6.10836 7.51917 5.98083C7.39164 5.85331 7.32 5.68035 7.32 5.5C7.32 5.31965 7.39164 5.14669 7.51917 5.01917C7.64669 4.89164 7.81965 4.82 8 4.82ZM3.68 6.635C3.76996 6.635 3.85903 6.65272 3.94214 6.68714C4.02525 6.72157 4.10076 6.77202 4.16437 6.83563C4.22798 6.89924 4.27843 6.97475 4.31286 7.05786C4.34728 7.14097 4.365 7.23004 4.365 7.32C4.365 7.695 4.06 8 3.68 8C3.49965 8 3.32669 7.92836 3.19917 7.80083C3.07164 7.67331 3 7.50035 3 7.32C3 6.94 3.305 6.635 3.68 6.635ZM7.32 6.635C7.695 6.635 8 6.94 8 7.32C8 7.50035 7.92836 7.67331 7.80083 7.80083C7.67331 7.92836 7.50035 8 7.32 8C6.94 8 6.635 7.695 6.635 7.32C6.635 7.23004 6.65272 7.14097 6.68714 7.05786C6.72157 6.97475 6.77202 6.89924 6.83563 6.83563C6.89924 6.77202 6.97475 6.72157 7.05786 6.68714C7.14097 6.65272 7.23004 6.635 7.32 6.635ZM5.5 7.32C5.68035 7.32 5.85331 7.39164 5.98083 7.51917C6.10836 7.64669 6.18 7.81965 6.18 8C6.18 8.18035 6.10836 8.35331 5.98083 8.48083C5.85331 8.60836 5.68035 8.68 5.5 8.68C5.31965 8.68 5.14669 8.60836 5.01917 8.48083C4.89164 8.35331 4.82 8.18035 4.82 8C4.82 7.81965 4.89164 7.64669 5.01917 7.51917C5.14669 7.39164 5.31965 7.32 5.5 7.32Z"));
    EA::AtomicListener<bool> midiLearnListener;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiLearn)
};
