/*
  ==============================================================================

    SoundLock.h
    Created: 25 Sep 2024 2:02:32pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class SoundLock : public juce::Component
{
public:
    SoundLock(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , lockListener(cgs.state.arpSoundLock, [&] { repaint(); }, false)
        , hostTypeListener(cgs.hostChanged, [&] { setState(); }, false)
    {
        setRepaintsOnMouseActivity(true);
        PI::callAsyncIfCompExists(this, [&] { setState(); });
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();
        float thickness = 1.5f / figmaWidth * currWidth;

        AffineTransform affineTransformPath;

        float x = 2.f / figmaWidth * currWidth;
        float y = 2.f / figmaHeight * currHeight;
        float w = 14.f / figmaWidth * currWidth;
        float h = 14.f / figmaHeight * currHeight;
        
        if (cgs.state.arpSoundLock)
        {
            g.setColour(Colour(255, 224, 101));
            affineTransformPath = lockIcon.getTransformToScaleToFit(x, y, w, h, true);
            g.strokePath(lockIcon, PathStrokeType(thickness), affineTransformPath);
        }
        else
        {
            (isHovered) ? g.setColour(Colour(255, 224, 101).withAlpha(0.54f)) : g.setColour(Colours::white.withAlpha(0.48f));
            affineTransformPath = unlockIcon.getTransformToScaleToFit(x, y, w, h, true);
            g.strokePath(unlockIcon, PathStrokeType(thickness), affineTransformPath);
        }
        
        if (!isHovered) return;
        
        x = 22.f / figmaWidth * currWidth;
        y = 10.f / figmaHeight * currHeight;
        w = 96.f / figmaWidth * currWidth;
        h = 34.f / figmaHeight * currHeight;
        g.setColour(Colours::white.withAlpha(0.12f));
        float corner = 5.f / figmaWidth * currWidth;
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        x = 26.f / figmaWidth * currWidth;
        y = 12.f / figmaHeight * currHeight;
        w = 90.f / figmaWidth * currWidth;
        h = 30.f / figmaHeight * currHeight;
        float fontSize = 30.f / figmaHeight * currHeight;
        g.setColour(Colours::white.withAlpha(0.7f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontSize));
        g.drawFittedText("Lock Sound when changing presets", (int)x, (int)y, (int)w, (int)h, Justification::left, 2);
    }

    void mouseDown(const MouseEvent& m) override
    {
        if (cgs.state.hostManager.getHostType(0) == HostType::ExternalSynth) return;
        
        if (Rectangle<float>{0.f, 0.f, 17.f / figmaWidth * getWidth(), 20.f / figmaHeight * getHeight()}.contains(m.position))
        {
            cgs.state.arpSoundLock = !cgs.state.arpSoundLock;

            if (cgs.state.arpSoundLock)
                isHovered = false;
            else
                isHovered = true;
        }
    }
    
    void mouseEnter(const MouseEvent&) override
    {
        if (cgs.state.arpSoundLock) return;
        isHovered = true;
    }
    
    void mouseExit(const MouseEvent&) override
    {
        isHovered = false;
    }

    void setState()
    {
        if (cgs.state.hostManager.getHostType(0) == HostType::ExternalSynth)
        {
            setVisible(false);
            setEnabled(false);
        }
        else
        {
            setVisible(true);
            setEnabled(true);
        }
    }
    
    constexpr static float figmaWidth = 120.f;
    constexpr static float figmaHeight = 50.f;

private:
    CommonGUIState& cgs;
    bool isHovered = false;
    Path lockIcon = Drawable::parseSVGPath(EASY_OBFUS("M2 5V3C2 2.46957 2.21071 1.96086 2.58579 1.58579C2.96086 1.21071 3.46957 1 4 1C4.53043 1 5.03914 1.21071 5.41421 1.58579C5.78929 1.96086 6 2.46957 6 3V5M0.5 6C0.5 5.73478 0.605357 5.48043 0.792893 5.29289C0.98043 5.10536 1.23478 5 1.5 5H6.5C6.76522 5 7.01957 5.10536 7.20711 5.29289C7.39464 5.48043 7.5 5.73478 7.5 6V9C7.5 9.26522 7.39464 9.51957 7.20711 9.70711C7.01957 9.89464 6.76522 10 6.5 10H1.5C1.23478 10 0.98043 9.89464 0.792893 9.70711C0.605357 9.51957 0.5 9.26522 0.5 9V6ZM3.5 7.5C3.5 7.63261 3.55268 7.75979 3.64645 7.85355C3.74021 7.94732 3.86739 8 4 8C4.13261 8 4.25979 7.94732 4.35355 7.85355C4.44732 7.75979 4.5 7.63261 4.5 7.5C4.5 7.36739 4.44732 7.24021 4.35355 7.14645C4.25979 7.05268 4.13261 7 4 7C3.86739 7 3.74021 7.05268 3.64645 7.14645C3.55268 7.24021 3.5 7.36739 3.5 7.5Z"));
    Path unlockIcon = Drawable::parseSVGPath(EASY_OBFUS("M2 5V2.5C2 1.96957 2.21071 1.46086 2.58579 1.08579C2.96086 0.710714 3.46957 0.5 4 0.5C4.53043 0.5 5.03914 0.710714 5.41421 1.08579C5.78929 1.46086 6 1.96957 6 2.5M0.5 6C0.5 5.73478 0.605357 5.48043 0.792893 5.29289C0.98043 5.10536 1.23478 5 1.5 5H6.5C6.76522 5 7.01957 5.10536 7.20711 5.29289C7.39464 5.48043 7.5 5.73478 7.5 6V9C7.5 9.26522 7.39464 9.51957 7.20711 9.70711C7.01957 9.89464 6.76522 10 6.5 10H1.5C1.23478 10 0.98043 9.89464 0.792893 9.70711C0.605357 9.51957 0.5 9.26522 0.5 9V6ZM3.5 7.5C3.5 7.63261 3.55268 7.75979 3.64645 7.85355C3.74021 7.94732 3.86739 8 4 8C4.13261 8 4.25979 7.94732 4.35355 7.85355C4.44732 7.75979 4.5 7.63261 4.5 7.5C4.5 7.36739 4.44732 7.24021 4.35355 7.14645C4.25979 7.05268 4.13261 7 4 7C3.86739 7 3.74021 7.05268 3.64645 7.14645C3.55268 7.24021 3.5 7.36739 3.5 7.5Z"));

    EA::ValueListener<bool> lockListener;
    EA::ValueListener<int> hostTypeListener;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SoundLock)
};
