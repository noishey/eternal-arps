/*
  ==============================================================================

    RadioButton.cpp
    Created: 26 Jul 2023 12:40:57pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "RadioButton.h"

RadioButton::RadioButton (int idxToUse, int& valueToUse)
    : Button ("")
    , idx(idxToUse)
    , value(valueToUse)
{
    setClickingTogglesState (true);
    
    if (value == idx)
        setToggleState(true, dontSendNotification);
}

void RadioButton::paintButton (juce::Graphics& g,
                  bool ,//shouldDrawButtonAsHighlighted,
                  bool )//shouldDrawButtonAsDown)
{
    auto alpha = 1.f;
    if (!getClickingTogglesState())
        alpha = 0.5f;
    
    auto currWidth = getWidth();
    auto w = 18.f / figmaWidth * currWidth;
    auto h = 18.f / figmaWidth * currWidth;
    auto thickness = 2.f / figmaWidth * currWidth;
    auto reduceFactor = 1.f / figmaWidth * currWidth;
    auto inReduceFactor = 4.f / figmaWidth * currWidth;
    Rectangle<float> rect {0.f, 0.f, w, h};
    
    g.setColour(getToggleState() ? findColour(radioOnColour).withAlpha(alpha) : findColour(radioOffColour).withAlpha(alpha));
    g.drawEllipse(rect.reduced(reduceFactor, reduceFactor), thickness);
    
    if (getToggleState())
        g.fillEllipse(rect.reduced(inReduceFactor, inReduceFactor));
}

//=====================================================================
//=====================================================================
//=====================================================================

RadioTriggerButton::RadioTriggerButton(int idxToUse, int& valueToUse, bool sourceIsDefaultTrigger)
    : RadioButton(idxToUse, valueToUse)
    , trigIdx(idxToUse)
    , trigValue(valueToUse)
{
    isDefaultTrigger = sourceIsDefaultTrigger;
}

void RadioTriggerButton::paintButton(juce::Graphics& g,
    bool,//shouldDrawButtonAsHighlighted,
    bool)//shouldDrawButtonAsDown)
{
    auto alpha = 1.f;
    if (!getClickingTogglesState())
        alpha = 0.5f;

    auto currWidth = getLocalBounds().getWidth();
    auto currHeight = getLocalBounds().getHeight();

    auto w = 15.f / figmaWidth * currWidth;
    auto h = 15.f / figmaHeight * currHeight;

    auto thickness = 1.f / figmaWidth * currWidth;
    auto corner = 2.f / figmaWidth * currWidth;
    
    Rectangle<float> rect{ 0.f, 0.f, w, h };

    g.setColour(isDefaultTrigger ? Colour(218, 123, 93).withAlpha(alpha)  : Colour(188, 189, 197).withAlpha(alpha));
    g.drawRoundedRectangle(rect.reduced(1.f / figmaWidth * currWidth, 1.f / figmaHeight * currHeight), corner, thickness);

    g.setColour(Colour(218, 123, 93));
    corner = 1.f / figmaWidth * currWidth;
    if (getToggleState())
        g.fillRoundedRectangle(rect.reduced(3.f / figmaWidth * currWidth, 3.f / figmaHeight * currHeight), corner);
}
