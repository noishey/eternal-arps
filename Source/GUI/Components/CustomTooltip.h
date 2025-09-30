/*
  ==============================================================================

    CustomTooltip.h
    Created: 24 Oct 2024 11:24:48am
    Author:  Ananthakrishnan

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class CustomTooltip : public Component
{
public:
    CustomTooltip()
    : textEditor(true, 0.8f, Custom::Fonts::satoshiRegular())
    {
        setInterceptsMouseClicks(false, false);
        
        textEditor.setMultiLine(false);
        textEditor.setReturnKeyStartsNewLine(false);
        textEditor.setColour(TextEditor::textColourId, Colour(255, 224, 101));
        textEditor.setText(valueText);
        textEditor.setJustification(Justification::centred);
        textEditor.setInputRestrictions(5, "0123456789.");
        
        textEditor.onReturnKey = [this] { updateValueFromEditor(); };

        addAndMakeVisible(textEditor);
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        
        float corner = 3.f / figmaWidth * cW;
        g.setColour(Colour(255, 255, 255).withAlpha(0.1f));
        g.fillRoundedRectangle(bounds, corner);
    }
    
    void mouseDown(const MouseEvent&) override
    {
        grabKeyboardFocus();
    }

    void resized() override
    {
        textEditor.setBounds(getLocalBounds());
    }

    void setValue(double newValue)
    {
        valueText = juce::String(newValue);
        textEditor.setText(valueText, dontSendNotification);
        repaint();
    }
    
    double getValue() const
    {
        return valueText.getDoubleValue();
    }

    constexpr static float figmaWidth = 30.f;
    constexpr static float figmaHeight = 13.f;

private:
    void updateValueFromEditor()
    {
        valueText = textEditor.getText();
        repaint();
        giveAwayKeyboardFocus();
    }

    PI::CustomTextEditor textEditor;
    juce::String valueText { "0" };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CustomTooltip)
};
