/*
  ==============================================================================

    ReverbSlider.h
    Created: 9 Aug 2024 9:50:42am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

class ReverbSlider : public juce::Slider
{
public:
    ReverbSlider(String name, PI::dsp::RoomReverb& reverbToUse, double startToUse, double endToUse, double incrementToUse, double resetValToUse)
        : reverb(reverbToUse)
        , param(name)
        , start(startToUse)
        , end(endToUse)
        , increment(incrementToUse)
        , resetVal(resetValToUse)
    {
        setSliderStyle(SliderStyle::RotaryVerticalDrag);
        setMouseDragSensitivity(200);
        setSliderSnapsToMousePosition(false);
        setVelocityModeParameters(10.0, 1);
        setRange(start, end, increment);
        setDoubleClickReturnValue(true, resetVal);
        setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        
        setValueFromReverb();
    }
    
    void setValueFromReverb()
    {
        if (param == EASY_OBFUS("EarlyLevel"))
            setValue(reverb.getEarlyLevel() * 100.f);
        else if (param == EASY_OBFUS("LatePreDelay"))
            setValue(reverb.getLatePredelay());
        else if (param == EASY_OBFUS("LateLevel"))
            setValue(reverb.getLateLevel() * 100.f);
        else if (param == EASY_OBFUS("LateDecay"))
            setValue(reverb.getLateDecay());
        else if (param == EASY_OBFUS("Damping"))
            setValue(reverb.getEarlyDamping());
        else if (param == EASY_OBFUS("RoomSize"))
            setValue(reverb.getEarlyRoomSize());

        valueChanged();
    }
    
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();
        
        // Inner circle
        float x = 5.f / figmaWidth * currWidth;
        float y = 5.f / figmaHeight * currHeight;
        float w = 26.f / figmaWidth * currWidth;
        float h = 26.f / figmaHeight * currHeight;
        (beingChanged) ? g.setColour(Colour(243, 209, 82).withAlpha(1.f)) : g.setColour(Colour(243, 209, 82).withAlpha(0.72f));
        g.fillEllipse(x, y, w, h);
        
        // Outer arc
        float dia = 36.f / figmaWidth * currWidth;
        float thick = 0.9f;
        float startAngle = 3.92699f;
        float endAngle = 8.63938f;
        Path arc;
        g.setColour(Colour(243, 209, 82).withAlpha(0.3f));
        arc.addPieSegment(0.f, 0.f, dia, dia, 3.92699f, endAngle, thick);
        g.fillPath(arc);
        
        // Fill outer arc
        float angle = startAngle + (float)(valueInPercentage / 100.f) * (endAngle - startAngle);
        arc.clear();
        (beingChanged) ? g.setColour(Colour(243, 209, 82).withAlpha(1.f)) : g.setColour(Colour(243, 209, 82).withAlpha(0.72f));
        arc.addPieSegment(0.f, 0.f, dia, dia, startAngle, angle, thick);
        g.fillPath(arc);
        
        // Value ball
        float rad = 3.f / figmaWidth * currWidth;
        float pivotX = 18.f / figmaWidth * currWidth;
        float pivotY = 18.f / figmaHeight * currHeight;
        x = 16.5f / figmaWidth * currWidth;
        y = 8.f / figmaHeight * currHeight;
        g.setColour(Colour(30, 30, 30));
        arc.clear();
        arc.addEllipse(0.f, 0.f, rad, rad);
        auto transform = arc.getTransformToScaleToFit(x, y, rad, rad, true);
        transform = transform.rotated(angle, pivotX, pivotY);
        g.fillPath(arc, transform);
        
        // Value Text
        x = 0.f / figmaWidth * currWidth;
        y = 38.f / figmaHeight * currHeight;
        w = 36.f / figmaWidth * currWidth;
        h = 12.f / figmaHeight * currHeight;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h));
        g.setColour(Colour(255, 255, 255).withAlpha(0.84f));
        g.drawFittedText(String(getValueString()), int(x), int(y), int(w), int(h), Justification::centred, 1);
    }
    
    String getValueString()
    {
        String valString = "";
        if (param == EASY_OBFUS("Damping"))
            valString = String(getValue()) + EASY_OBFUS_JS("Hz");
        else if (param == EASY_OBFUS("LateDecay"))
            valString = String(getValue()) + EASY_OBFUS_JS("s");
        else if (param == EASY_OBFUS("LatePreDelay"))
            valString = String(getValue()) + EASY_OBFUS_JS("ms");
        else
            valString = String(getValue()) + EASY_OBFUS_JS("%");
        return valString;
    }
    
    void valueChanged() override
    {
        double val = getValue();

        if (param == "Damping")
            valueInPercentage = ((val - start) * 100.f)/ (end - start);
        else
            valueInPercentage = (val * 100.f)/ (end - start);
    }
    
    void mouseDown(const MouseEvent& me) override
    {
        beingChanged = true;
        Slider::mouseDown(me);
    }

    void mouseUp(const MouseEvent& me) override
    {
        beingChanged = false;
        Slider::mouseUp(me);
    }

    void mouseWheelMove (const MouseEvent& e, const MouseWheelDetails& wheel) override
    {
        beingChanged = true;
        Slider::mouseWheelMove(e, wheel);
    }

    void mouseExit(const MouseEvent& me) override
    {
        beingChanged = false;
        Slider::mouseExit(me);
    }
    
    constexpr static float figmaWidth = 36.f;
    constexpr static float figmaHeight = 49.f;
private:
    PI::dsp::RoomReverb& reverb;
    String param;
    double start, end, increment, resetVal, valueInPercentage;
    bool beingChanged = false;
};

