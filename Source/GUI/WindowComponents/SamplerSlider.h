/*
  ==============================================================================

    SamplerSlider.h
    Created: 24 Sep 2023 10:48:44pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

class SamplerSlider : public juce::Slider
{
public:
    SamplerSlider(String name, PI::dsp::Sampler& samplerToUse, int idxToUse, double startToUse, double endToUse, double incrementToUse, double resetValToUse)
        : sampler(samplerToUse)
        , idx(idxToUse)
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
        
        setValueFromSampler();
    }
    
    void setValueFromSampler()
    {
        if (param == EASY_OBFUS("attack"))
            setValue(sampler.getAttack());
        else if (param == EASY_OBFUS("decay"))
            setValue(sampler.getDecay());
        else if (param == EASY_OBFUS("sustain"))
            setValue(sampler.getSustain());
        else if (param == EASY_OBFUS("release"))
            setValue(sampler.getRelease());
        else if (param == EASY_OBFUS("transpose"))
            setValue(sampler.getTranspose());
        valueChanged();
    }
    
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();
        float thickness = 1.f / figmaWidth * currWidth;
        
        // Inner circle
        float x = 5.f / figmaWidth * currWidth;
        float y = 5.f / figmaHeight * currHeight;
        float w = 26.f / figmaWidth * currWidth;
        float h = 26.f / figmaHeight * currHeight;
        (idx == 0)
            ? ((beingChanged) ? g.setColour(Colour(243, 209, 82).withAlpha(1.f)) : g.setColour(Colour(243, 209, 82).withAlpha(0.72f)))
            : ((beingChanged) ? g.setColour(Colour(243, 82, 82).withAlpha(1.f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.72f)));
        g.drawEllipse(x, y, w, h, thickness);
        
        // Outer arc
        float dia = 36.f / figmaWidth * currWidth;
        float thick = 0.9f;
        float startAngle;
        if (param == "transpose")
            startAngle = 6.283185f;
        else
            startAngle = 3.92699f;
            
        float endAngle = 8.63938f;
        Path arc;
        (idx == 0) ? g.setColour(Colour(243, 209, 82).withAlpha(0.3f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.3f));
        arc.addPieSegment(0.f, 0.f, dia, dia, 3.92699f, endAngle, thick);
        g.fillPath(arc);
        
        // Fill outer arc
        float angle = startAngle + (float)(valueInPercentage / 100.f) * (endAngle - startAngle);
        arc.clear();
        (idx == 0)
            ? ((beingChanged) ? g.setColour(Colour(243, 209, 82).withAlpha(1.f)) : g.setColour(Colour(243, 209, 82).withAlpha(0.72f)))
            : ((beingChanged) ? g.setColour(Colour(243, 82, 82).withAlpha(1.f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.72f)));
        arc.addPieSegment(0.f, 0.f, dia, dia, startAngle, angle, thick);
        g.fillPath(arc);
        
        // Slider thumb
        float rad = 3.f / figmaWidth * currWidth;
        float pivotX = 18.f / figmaWidth * currWidth;
        float pivotY = 18.f / figmaHeight * currHeight;
        x = 16.5f / figmaWidth * currWidth;
        y = 8.f / figmaHeight * currHeight;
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
    
    void valueChanged() override
    {
        double val = getValue();

        if (param == "transpose")
            valueInPercentage = 2 * (val * 100.f)/ (end - start);
        else
            valueInPercentage = (val * 100.f)/ (end - start);
    }
    
    String getValueString()
    {
        String valString = "";
        if (param == "attack")
            valString = String(getValue()) + " s";
        else if (param == "decay")
            valString = String(getValue()) + " s";
        else if (param == "sustain")
            valString = String(getValue());
        else if (param == "release")
            valString = String(getValue()) + " s";
        else if (param == "transpose")
            valString = String(getValue()) + " st";
            
        return valString;
    }
    
    void mouseDown(const MouseEvent& me) override
    {
        if (!isEnabled())
            return;
        beingChanged = true;
        Slider::mouseDown(me);
    }

    void mouseUp(const MouseEvent& me) override
    {
        if (!isEnabled())
            return;
        beingChanged = false;
        Slider::mouseUp(me);
    }

    void mouseWheelMove (const MouseEvent& e, const MouseWheelDetails& wheel) override
    {
        if (!isEnabled())
            return;
        beingChanged = true;
        Slider::mouseWheelMove(e, wheel);
    }

    void mouseExit(const MouseEvent& me) override
    {
        if (!isEnabled())
            return;
        beingChanged = false;
        Slider::mouseExit(me);
    }
    
    constexpr static float figmaWidth = 36.f;
    constexpr static float figmaHeight = 49.f;
private:
    PI::dsp::Sampler& sampler;
    int idx;
    String param;
    double start, end, increment, resetVal, valueInPercentage;
    bool beingChanged = false;
};
