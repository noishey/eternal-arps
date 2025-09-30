/*
  ==============================================================================

    CustomButton.h
    Created: 14 Aug 2023 10:56:40am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/PluginFonts.h"

//==============================================================================
/*
*/
class CustomButton  : public juce::Component
{
public:
    CustomButton(String name, EA::CallbackFunc callback
        , float figmaHeightToUse
        , float heightPercentToUse = 0.6f
        , Colour textColourToUse = juce::Colours::black
        , Colour fillColourToUse = juce::Colours::white
        , float cornerSizeToUse = 0.06f
    );

    void paint (juce::Graphics&) override;
    void resized() override;

    void mouseEnter(const MouseEvent&) override;
    void mouseExit(const MouseEvent&) override;
    void mouseUp(const MouseEvent&) override;
    
    void setText(const String& newName);
    void setEnabled(bool);
    float figmaHeight = 0.f;
private:
    PI::LockedLabel label;
    float cornerSize;
    Colour textColour,fillColour;
    
    bool hovered = false;
    bool enabled = true;
    EA::CallbackFunc mouseTriggerCallback;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CustomButton)
};
