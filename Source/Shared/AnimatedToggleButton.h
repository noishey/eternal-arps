/*
  ==============================================================================

    AnimatedToggleButton.h
    Created: 25 Jul 2023 7:07:30pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "CommonGUIState.h"

class AnimatedToggleButton : public juce::Button
{
public:
    enum ColourIds
    {
        switchOnColour = 0x1B06000,
        switchOffColour = 0x1B06003,
        switchOnBackgroundColour = 0x1B06001,
        switchOffBackgroundColour = 0x1B06002,
        borderColour = 0x1B06006
    };

    AnimatedToggleButton (CommonGUIState&, bool isInverted, bool& value);

    void setMillisecondsToSpendMoving (int newValue);

    void paintButton (juce::Graphics& g,
                      bool shouldDrawButtonAsHighlighted,
                      bool shouldDrawButtonAsDown) override;

    void resized() override;
    
    constexpr static float figmaWidth = 30.f;
    constexpr static float figmaHeight = 16.f;
    
    CommonGUIState& cgs;

private:
    int millisecondsToSpendMoving { 50 };

    bool getSwitchState() const;
    bool isInverted = false;
    bool& value;

    juce::Rectangle<float> getSwitchBounds();
    
    class SwitchRect : public Component
    {
    public:
        SwitchRect (bool& valueToUse) : value(valueToUse){}
        
        void paint (juce::Graphics& g) override
        {
            auto currWidth = getLocalBounds().toFloat().getWidth();
            auto currHeight = getLocalBounds().toFloat().getHeight();
            auto corner = 3.f / figmaWidth * getWidth();
            auto factor = 1.f / figmaWidth * getWidth();
            
            auto x = 0.f / figmaWidth * currWidth;
            auto y = 0.f / figmaHeight * currHeight;
            auto w = 11.f / figmaWidth * currWidth;
            auto h = 11.f / figmaHeight * currHeight;
            
            DropShadow buttonShadow;
            Path roundedShadow;
            buttonShadow.radius = int(2.f / figmaWidth * currWidth);
            if (buttonShadow.radius < 1) buttonShadow.radius = 1;
            buttonShadow.colour = Colour(0, 0, 0).withAlpha(0.29f);
            roundedShadow.addRoundedRectangle(x, y, w, h, corner, corner);
            AffineTransform transform = roundedShadow.getTransformToScaleToFit({x, y, w, h}, false);
            roundedShadow.applyTransform(transform);
            buttonShadow.drawForPath(g, roundedShadow);
            
            if(value == true)
                g.setColour (findColour(switchOnColour));
            else if(value == false)
                g.setColour (findColour(switchOffColour));
            
            g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(factor), corner);

            factor = 1.f / figmaWidth * getWidth();
            g.setColour (findColour(borderColour));
            g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(factor), corner - factor, factor);
        }
        
        bool& value;
        constexpr static float figmaWidth = 12.f;
        constexpr static float figmaHeight = 12.f;
    } switchRect;
    
    juce::ComponentAnimator animator;
};
