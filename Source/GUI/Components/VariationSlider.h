/*
  ==============================================================================

    VariationSlider.h
    Created: 17 Oct 2024 5:35:25pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "CustomTooltip.h"

//==============================================================================
/*
*/
class VariationSlider : public juce::Slider, public Timer
{
public:
    VariationSlider(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , evenOffsetListner(*cgs.state.params.evenOffset, [&] { setValue(cgs.state.params.evenOffset.get(), dontSendNotification); updateThumbPos(); updateToolTip(); cgs.repaintOasis++; }, false)
    {
        //1. slider setup
        setSliderStyle(Slider::SliderStyle::RotaryHorizontalVerticalDrag);
        setRange({ 0.f, 1.f }, 0.001f);
        setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        setSliderSnapsToMousePosition(false);
        setDoubleClickReturnValue(true, 0.f);

        onValueChange = [&] 
            {
                cgs.state.params.evenOffset->beginChangeGesture();
                cgs.state.params.evenOffset.set(getValue());
                cgs.state.params.evenOffset->endChangeGesture();
                
                updateSelOasis();
                startTimer(300);
            };

        setValue(cgs.state.params.evenOffset.get(), dontSendNotification);
        updateThumbPos();

        //2. tooltip setup
        tooltip.setColour(juce::TextEditor::ColourIds::backgroundColourId, Colours::white.withAlpha(0.f));
        tooltip.setColour(juce::TextEditor::ColourIds::focusedOutlineColourId, Colours::white.withAlpha(0.f));
        tooltip.setColour(juce::TextEditor::ColourIds::outlineColourId, Colours::white.withAlpha(0.f));
        tooltip.setColour(juce::TextEditor::ColourIds::textColourId, Colours::white.withAlpha(0.3f));
        tooltip.setJustification(Justification::centred);
        addAndMakeVisible(tooltip);

        tooltip.onEscapeKey = [&] { tooltip.giveAwayKeyboardFocus(); };

        tooltip.onReturnKey = [&]
            {
                auto tooltipTxt = tooltip.getText();

                if (!tooltipTxt.containsOnly("1234567890."))
                {
                    tooltip.giveAwayKeyboardFocus();
                    return;
                }

                float tooltipValue = tooltipTxt.getIntValue() * 0.001f;

                cgs.state.params.evenOffset->beginChangeGesture();
                cgs.state.params.evenOffset.set(tooltipValue);
                cgs.state.params.evenOffset->endChangeGesture();

                updateSelOasis();
                tooltip.giveAwayKeyboardFocus();
            };

        tooltip.onFocusLost = [&]
            {
                tooltip.setText(String(cgs.state.params.evenOffset.get() * 1000.f), dontSendNotification);
            };

        PI::callAsyncIfCompExists(this, [&] { updateToolTip();  });
    }

    void timerCallback() override
    {
        cgs.state.eaPreset.setDirty(true);
        cgs.updateHistory++;
        stopTimer();
    }
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();

        Path arc;

        //BG FILL ARC
        float dia = 495.5f / figmaWidth * currWidth;
        float thickness = 4.5f / figmaWidth * currWidth;
        float startAngle = 2.25f;
        float endAngle = startAngle - 0.75f;

        float x = -421.f / figmaWidth * currWidth;
        float y = -209.f / figmaHeight * currHeight;

        g.setColour(Colour(243, 209, 82).withAlpha(0.3f));
        arc.addArc(x, y, dia, dia, startAngle, endAngle, true);
        g.strokePath(arc, PathStrokeType(thickness, PathStrokeType::JointStyle::beveled, PathStrokeType::EndCapStyle::rounded));
        arc.clear();

        //VALUE FILL ARC
        float filledAreaEndAngle = startAngle + (float)(valueInPercentage / 100.f) * (endAngle - startAngle);

        g.setColour(Colour(245, 214, 124));
        arc.addArc(x, y, dia, dia, startAngle, filledAreaEndAngle, true);
        g.strokePath(arc, PathStrokeType(thickness, PathStrokeType::JointStyle::beveled, PathStrokeType::EndCapStyle::rounded));
        arc.clear();

        //THUMB
        float rad = 17.f / figmaWidth * currWidth;
        float innerRad = 13.f / figmaWidth * currWidth;
        float innerX = 2.f / figmaWidth * currWidth;
        float innerY = 2.f / figmaHeight * currHeight;
        float pivotX = -192.f / figmaWidth * currWidth;
        float pivotY = 35.f / figmaHeight * currHeight;
        x = 64.f / figmaWidth * currWidth;
        y = 0.f / figmaHeight * currHeight;

        arc.clear();
        arc.addEllipse(0.f, 0.f, rad, rad);
        auto transform = arc.getTransformToScaleToFit(x, y, rad, rad, true);
        transform = transform.rotated(filledAreaEndAngle + 4.81f, pivotX, pivotY);

        ColourGradient grad;
        grad = ColourGradient::horizontal(Colour(255, 210, 52), x, Colour(212, 160, 65), x + rad);
        grad.addColour(0.5, Colour(247, 209, 78));
        g.setGradientFill(grad);
        g.fillPath(arc, transform);

        g.setColour(Colour(248, 178, 22));
        g.strokePath(arc, PathStrokeType(1.f / figmaWidth * currWidth), transform);

        arc.clear();
        arc.addEllipse(innerX, innerY, innerRad, innerRad);
        g.setColour(Colour(0, 0, 0).withAlpha(0.16f));
        g.fillPath(arc, transform);
    }

    void updateSelOasis()
    {
        if (cgs.selRing > -1 && cgs.selRing < cgs.state.oasis.size())
        {
            auto evenOffAsStr = String(State::round_to<float>(cgs.state.params.evenOffset));

            auto& presetToUpdate = cgs.state.oasis[cgs.selRing];
            
            if (presetToUpdate.uniqueId < 1)
            {
                presetToUpdate.uniqueId = cgs.fromGUI.randomBetween(10000, 999999);
                presetToUpdate.fOffset = String(State::round_to<float>(cgs.state.params.fOffset));
            }
            
            presetToUpdate.evenOffset = evenOffAsStr;
            presetToUpdate.updatePpq();
        }
    }
    void resized() override
    {
        using namespace EA::GUI::Scaling;

        tooltip.setFont(Custom::Fonts::satoshiRegular().withHeight(12.f / figmaHeight * getHeight()));

        figmaAutoScale(this, tooltip, 52.f, 195.f, 30.f, 13.f);
    }

    void mouseUp(const MouseEvent& me) override
    {
        if (isInsideDesiredBounds(me))
            Slider::mouseUp(me);
    }

    void mouseDown(const MouseEvent& me) override
    {
        tooltip.giveAwayKeyboardFocus();

        if (isInsideDesiredBounds(me))
            Slider::mouseDown(me);
    }

    void mouseMove(const MouseEvent& me) override
    {
        if (isInsideDesiredBounds(me))
            Slider::mouseMove(me);
    }

    void mouseWheelMove(const MouseEvent& me, const MouseWheelDetails& wheel) override
    {
        if (isInsideDesiredBounds(me))
            Slider::mouseWheelMove(me, wheel);
    }

    void mouseDoubleClick(const MouseEvent& me) override
    {
        if (isInsideDesiredBounds(me))
            Slider::mouseDoubleClick(me);
    }

    bool isInsideDesiredBounds(const MouseEvent& me)
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();

        float xOff = -28.f / figmaWidth * currWidth;
        float yOff = -20.f / figmaHeight * currHeight;

        Path area = Drawable::parseSVGPath("M76.3307 0.00753169C83.2838 -0.16803 89.0958 5.32906 88.9211 12.2822C88.1623 42.4687 81.9397 72.3045 70.5196 100.333C59.0995 128.361 42.6987 154.05 22.1447 176.171C17.4104 181.266 9.41153 181.136 4.56109 176.151V176.151C-0.289352 171.166 -0.151427 163.216 4.55409 158.094C22.6346 138.413 37.0846 115.64 47.1942 90.8287C57.3037 66.017 62.8839 39.63 63.7062 12.9176C63.9202 5.96563 69.3776 0.183093 76.3307 0.00753169V0.00753169Z");

        AffineTransform transform = area.getTransformToScaleToFit(0.f, 0.f, currWidth, currHeight, true, Justification::centred);
        area.applyTransform(transform.scaled(1.26f).translated(xOff, yOff).rotated(-0.05f));

        if (area.contains(me.position))
            return true;

        return false;
    }

    void valueChanged() override
    {
        updateThumbPos();
        updateToolTip();
    }

    void updateThumbPos()
    {
        valueInPercentage = getValue() * 100.f;
    }

    void updateToolTip()
    {
        String txt = String(cgs.state.params.evenOffset.get() * 1000.f);
        tooltip.setText(txt, dontSendNotification);
        tooltip.giveAwayKeyboardFocus();
    }

    constexpr static float figmaWidth = 102.f;
    constexpr static float figmaHeight = 212.f;

private:
    CommonGUIState& cgs;
    double valueInPercentage = 50.f;

    EA::Audio::ParamListener evenOffsetListner;
    
    TextEditor tooltip;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VariationSlider)
};
