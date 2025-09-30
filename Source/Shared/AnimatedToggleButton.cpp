/*
  ==============================================================================

    AnimatedToggleButton.cpp
    Created: 25 Jul 2023 7:07:30pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "AnimatedToggleButton.h"

AnimatedToggleButton::AnimatedToggleButton (CommonGUIState& cgsToUse, bool isInvertedToUse, bool& valueToUse)
    : Button("")
    , cgs(cgsToUse)
    , isInverted(isInvertedToUse)
    , value(valueToUse)
    , switchRect(value)
{
    setClickingTogglesState(true);
    addAndMakeVisible(switchRect);
    switchRect.setWantsKeyboardFocus(false);
    switchRect.setInterceptsMouseClicks(false, false);
    setToggleState(value, dontSendNotification);
    
    onClick = [&]
    {
        value = getToggleState();
        cgs.pushFromGUItoProcessor();
        cgs.saveGlobalSettings();
    };
}

void AnimatedToggleButton::setMillisecondsToSpendMoving (int newValue)
{
    millisecondsToSpendMoving = newValue;
}

void AnimatedToggleButton::paintButton (juce::Graphics& g,
                  bool ,//shouldDrawButtonAsHighlighted,
                  bool )//shouldDrawButtonAsDown)
{
    auto b = getSwitchBounds();
    auto currWidth = b.getWidth();
    auto inCornerSize = 5.f / figmaWidth * currWidth;
    auto inReduceFactor = 1.f / figmaWidth * currWidth;
    auto lineThickness = 1.f / figmaWidth * currWidth;
    
    g.setColour (findColour (getSwitchState() ? switchOnBackgroundColour : switchOffBackgroundColour));
    g.fillRoundedRectangle (getLocalBounds().toFloat().reduced(inReduceFactor), inCornerSize - lineThickness);

    g.setColour (findColour(borderColour));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.f), inCornerSize, lineThickness);
    
    inReduceFactor = 2.f / figmaWidth * currWidth;
    juce::Rectangle<float> switchRectBounds = { getSwitchState() ? b.getRight() - b.getHeight() : b.getX(), b.getY(), b.getHeight(), b.getHeight() };
    animator.animateComponent (&switchRect, switchRectBounds.reduced(inReduceFactor).toNearestInt(), 1.0, millisecondsToSpendMoving, false, 0.5, 0.5);
}

void AnimatedToggleButton::resized()
{
    Button::resized();
    auto b = getSwitchBounds();
    auto inReduceFactor = 2.f / figmaWidth * b.getWidth();
    juce::Rectangle<float> switchRectBounds = { getSwitchState() ? b.getRight() - b.getHeight() : b.getX(), b.getY(), b.getHeight(), b.getHeight() };
    switchRect.setBounds (switchRectBounds.reduced (inReduceFactor).toNearestInt());
}

bool AnimatedToggleButton::getSwitchState() const
{
    return isInverted ? ! getToggleState() : getToggleState();
}

juce::Rectangle<float> AnimatedToggleButton::getSwitchBounds()
{
    auto b = getLocalBounds().toFloat();
    return b;
}
