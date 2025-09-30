/*
  ==============================================================================

    CustomButton.cpp
    Created: 14 Aug 2023 10:56:40am
    Author:  Pitch Innovations

  ==============================================================================
*/
#include "CustomButton.h"

//==============================================================================
CustomButton::CustomButton(String name, EA::CallbackFunc callback,float figmaHeightToUse, float heightPercentToUse, Colour textColourToUse, Colour fillColourToUse, float cornerSizeToUse)
    : figmaHeight(figmaHeightToUse)
    , label(name, heightPercentToUse, Justification::centred, textColourToUse, Custom::Fonts::jetBrainsBold())
    , cornerSize(cornerSizeToUse)
    , textColour(textColourToUse)
    , fillColour(fillColourToUse)
    , mouseTriggerCallback(std::move(callback))
{
    addAndMakeVisible(label);
}

void CustomButton::paint (juce::Graphics& g)
{
    float currentHeight = getLocalBounds().toFloat().getHeight();
    float lineThickness = 1.f / figmaHeight * currentHeight;
    float reduceFactor = 0.5f / figmaHeight * currentHeight;
    auto bounds = getLocalBounds().toFloat().reduced(reduceFactor);
    
    //border
    g.setColour(Colour(38,33,33));
    g.drawRoundedRectangle(bounds, cornerSize, lineThickness);

    if (!enabled)
    {
        g.setColour(fillColour.darker(0.5f));
        g.setColour(Colour(255, 255, 255));

    }
    else if (hovered)
    {
        g.setColour(fillColour.withAlpha(0.72f));
    }
    else
    {
        label.setTextColour(textColour);
        g.setColour(fillColour);
    }
    //fill background
    g.fillRoundedRectangle(bounds.reduced(reduceFactor), (cornerSize - lineThickness));
}

void CustomButton::resized()
{
    label.setBounds(getLocalBounds());
}

void CustomButton::mouseEnter(const MouseEvent&) 
{
    hovered = true;
    setMouseCursor(MouseCursor::PointingHandCursor);
    repaint(); 
}

void CustomButton::mouseExit(const MouseEvent&) 
{
    hovered = false;
    setMouseCursor(MouseCursor::NormalCursor);
    repaint(); 
}

void CustomButton::mouseUp(const MouseEvent&)
{
    if (!enabled) return;

    mouseTriggerCallback();
    repaint();
}
void CustomButton::setText(const String& newName) 
{
    label.setText(newName);
    repaint();
}

void CustomButton::setEnabled(bool isEnabled)
{
    enabled = isEnabled;
    repaint();
}
