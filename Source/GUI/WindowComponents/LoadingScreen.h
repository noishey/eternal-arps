/*
  ==============================================================================

    LoadingScreen.h
    Created: 5 Nov 2024 2:23:48am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
class LoadingScreen : public juce::Component, public Timer
{
public:
    LoadingScreen(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
        enterModalState(false);
        startTimer(50);
    }
    
    ~LoadingScreen() override
    {
        stopTimer();
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float width = bounds.getWidth();
        float height = bounds.getHeight();
        float thickness = 1.f / figmaWidth * width;
        float outReduceFactor = 1.f / figmaWidth * width;
        float inReduceFactor = 2.f / figmaWidth * width;
        float corner = 7.f / figmaWidth * width;

        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        g.drawRoundedRectangle(bounds.reduced(outReduceFactor), corner, thickness);
        
        g.setColour(Colours::black);
        g.fillRoundedRectangle(bounds.reduced(inReduceFactor), corner);
        
        float x = 1.f / figmaWidth * width;
        float y = 30.f / figmaHeight * height;
        float w = 400.f / figmaWidth * width;
        float h = 14.f / figmaHeight * height;
        float fontSize = 20.f / figmaWidth * width;
        g.setColour(Colour(243, 209, 82));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontSize).withExtraKerningFactor(0.1f));
        g.drawFittedText("Loading Plugins", int(x), int(y), int(w), int(h), Justification::centred, 1);
        
        y = 70.f / figmaHeight * height;
        fontSize = 16.f / figmaWidth * width;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontSize).withExtraKerningFactor(0.1f));
        g.drawFittedText("This should only take a few seconds...", int(x), int(y), int(w), int(h), Justification::centred, 1);
        
        float rotationAngle = rotationSpeed * timeElapsed;

        // Set up the graphics context for drawing the spinner
        g.setColour(juce::Colours::white);

        // Define the bounds and the size of the spinner
        float centerX = bounds.getCentreX();
        y = 100.f / figmaHeight * height;
        float radius = 10.f;

        // Draw the spinner using a rotating arc
        g.setColour(Colour(243, 209, 82));

        // Create a path for the arc
        juce::Path spinnerPath;
        spinnerPath.addArc(centerX - radius, y, radius * 2.f, radius * 2.f, rotationAngle, rotationAngle + juce::MathConstants<float>::pi, true);

        // Stroke the path
        g.strokePath(spinnerPath, juce::PathStrokeType(3.0f));
    }
    
    void timerCallback() override
    {
        timeElapsed += 2.f;
        repaint();
    }
    
    constexpr static float figmaWidth = 400.f;
    constexpr static float figmaHeight = 200.f;

private:
    CommonGUIState& cgs;
    float rotationSpeed = 0.1f;
    float timeElapsed = 0.0f;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LoadingScreen)
};
