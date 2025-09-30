/*
  ==============================================================================

    RadioButton.h
    Created: 26 Jul 2023 12:40:57pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

class RadioButton : public juce::Button
{
public:
    enum ColourIds
    {
        radioOnColour = 0x1B06004,
        radioOffColour = 0x1B06005,
    };

    RadioButton (int idxToUse, int& valueToUse);

    void paintButton (juce::Graphics& g,
                      bool shouldDrawButtonAsHighlighted,
                      bool shouldDrawButtonAsDown) override;
    
    constexpr static float figmaWidth = 20.f;
    constexpr static float figmaHeight = 20.f;
    
    int idx;
    int& value;
};


class RadioTriggerButton : public RadioButton
{
public:

    RadioTriggerButton(int idxToUse, int& valueToUse, bool sourceIsDefaultTrigger = false);

    void paintButton(juce::Graphics& g,
        bool shouldDrawButtonAsHighlighted,
        bool shouldDrawButtonAsDown) override;

    constexpr static float figmaWidth = 15.f;
    constexpr static float figmaHeight = 15.f;

    int trigIdx;
    int& trigValue;
    bool isDefaultTrigger;
};
