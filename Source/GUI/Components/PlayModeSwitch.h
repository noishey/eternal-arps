/*
  ==============================================================================

    PlayModeSwitch.h
    Created: 16 Oct 2024 4:53:49pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class PlayModeSwitch  : public juce::Component
{
public:
    PlayModeSwitch(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    {
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        //Split mode toggle
        float x = 0.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 210.f / figmaWidth * cW;
        float h = 42.f / figmaHeight * cH;
        float corner = 24.f / figmaWidth * cW;
        float line = 1.f / figmaWidth * cW;
        g.setColour(Colour(255, 224, 101).withAlpha(0.06f));
        g.fillRoundedRectangle(x, y, w, h, corner);  //bg rectangle
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRoundedRectangle(x, y, w, h, corner, line);  //bg rectangle
        
        //toggle switch
        if(cgs.state.splitPoint.first == false)
            x = 6.f / figmaWidth * cW;
        else if(cgs.state.splitPoint.first == true)
            x = 108.f / figmaWidth * cW;
        
        y = 6.f / figmaHeight * cH;
        w = 96.f / figmaWidth * cW;
        h = 30.f / figmaHeight * cH;
        corner = 15.f / figmaWidth * cW;
        g.setColour(Colour(255, 224, 101).withAlpha(0.18f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        //button texts & icons
        x = 49.5f / figmaWidth * cW;
        y = 14.5f / figmaHeight * cH;
        w = 34.f / figmaWidth * cW;
        h = 15.f / figmaHeight * cH;
        g.setFont(Custom::Fonts::jetBrainsLight().withHeight(h).withExtraKerningFactor(0.1f));
        if(cgs.state.splitPoint.first == false)
            g.setColour(Colour(255, 224, 101));
        else if(cgs.state.splitPoint.first == true)
            g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.drawFittedText("arp", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
        x = 28.f / figmaWidth * cW;
        y = 14.25f / figmaHeight * cH;
        w = 10.5f / figmaWidth * cW;
        h = 13.5f / figmaHeight * cH;
        auto affineTransformPath = arpsModeIcon.getTransformToScaleToFit({ x, y, w, h }, false, Justification::centred);
        g.fillPath(arpsModeIcon, affineTransformPath);
        
        x = 147.f / figmaWidth * cW;
        y = 14.5f / figmaHeight * cH;
        w = 42.f / figmaWidth * cW;
        h = 15.f / figmaHeight * cH;
        g.setFont(Custom::Fonts::jetBrainsLight().withHeight(h).withExtraKerningFactor(0.1f));
        if(cgs.state.splitPoint.first == false)
            g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        else if(cgs.state.splitPoint.first == true)
            g.setColour(Colour(255, 224, 101));
        g.drawFittedText("split", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
        x = 125.25f / figmaWidth * cW;
        y = 14.25f / figmaHeight * cH;
        w = 13.5f / figmaWidth * cW;
        h = 13.5f / figmaHeight * cH;
        affineTransformPath = splitModeIcon.getTransformToScaleToFit(x, y, w, h, false);
        g.fillPath(splitModeIcon, affineTransformPath);
    }
    
    void mouseDown(const MouseEvent &m) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x1 = 6.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 105.f / figmaWidth * cW;
        float h = 42.f / figmaHeight * cH;
        float x2 = 108.f / figmaWidth * cW;
        
        if (m.x > x1 && m.x < (x1 + w) && m.y > y && m.y < (y + h)) {
            //stop playback
            cgs.state.playheadPlaying.store(false);
            cgs.state.playheadPaused.store(false);
            cgs.state.playHeadPos.store(0.f);

            cgs.state.splitPoint.first = false;
        }
        else if (m.x > x2 && m.x < (x2 + w) && m.y > y && m.y < (y + h)) {
            //stop playback
            cgs.state.playheadPlaying.store(false);
            cgs.state.playheadPaused.store(false);
            cgs.state.playHeadPos.store(0.f);

            cgs.state.splitPoint.first = true;
        }
        
        repaint();
    }
    
    constexpr static float figmaWidth = 210.f;
    constexpr static float figmaHeight = 42.f;
private:
    CommonGUIState& cgs;

    Path arpsModeIcon = Drawable::parseSVGPath("M4.24264 0L8.48528 4.24264L4.24264 8.48528L0 4.24264L4.24264 0Z M4.24264 11L7.07107 13.8284L4.24264 16.6569L1.41421 13.8284L4.24264 11Z M12.2427 13L15.7782 16.5355L12.2427 20.0711L8.70714 16.5355L12.2427 13Z M12.2427 5L15.0711 7.82843L12.2427 10.6569L9.41425 7.82843L12.2427 5Z");
    
    Path splitModeIcon = Drawable::parseSVGPath("M16 0H2C0.9 0 0 0.9 0 2V16C0 17.1 0.9 18 2 18H16C17.1 18 18 17.1 18 16V2C18 0.9 17.1 0 16 0ZM11 11.5H11.25V16H6.75V11.5H7C7.55 11.5 8 11.05 8 10.5V2H10V10.5C10 11.05 10.45 11.5 11 11.5ZM2 2H4V10.5C4 11.05 4.45 11.5 5 11.5H5.25V16H2V2ZM16 16H12.75V11.5H13C13.55 11.5 14 11.05 14 10.5V2H16V16Z");

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PlayModeSwitch)
};
