/*
  ==============================================================================

    ScatterSlider.h
    Created: 17 Oct 2024 1:07:35pm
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
class ScatterSlider  : public juce::Slider, public juce::Timer
{
public:
    ScatterSlider(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , freeOffsetListner(*cgs.state.params.fOffset, [&] { setValue(cgs.state.params.fOffset.get(), dontSendNotification); updateThumbPos(); updateToolTip(); cgs.repaintOasis++; }, false)
    {
        //1. slider setup
        setWantsKeyboardFocus(true);
        setSliderStyle(Slider::SliderStyle::RotaryHorizontalVerticalDrag);
        setRange({ 0.f, 1.f }, 0.001f);
        setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        setSliderSnapsToMousePosition(false);
        setDoubleClickReturnValue(true, 0.f);

        onValueChange = [&] 
            {
                cgs.state.params.fOffset->beginChangeGesture();
                cgs.state.params.fOffset.set(getValue());
                cgs.state.params.fOffset->endChangeGesture();

                updateSelOasis();
                startTimer(300);
            };

        setValue(cgs.state.params.fOffset.get(), dontSendNotification);
        updateThumbPos();

        //2. tooltip setup
        tooltip.setColour(juce::TextEditor::ColourIds::backgroundColourId, Colours::white.withAlpha(0.f));
        tooltip.setColour(juce::TextEditor::ColourIds::focusedOutlineColourId, Colours::white.withAlpha(0.f));
        tooltip.setColour(juce::TextEditor::ColourIds::outlineColourId, Colours::white.withAlpha(0.f));
        tooltip.setColour(juce::TextEditor::ColourIds::textColourId, Colours::white.withAlpha(0.3f));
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

                cgs.state.params.fOffset->beginChangeGesture();
                cgs.state.params.fOffset.set(tooltipValue);
                cgs.state.params.fOffset->endChangeGesture();

                updateSelOasis();
                tooltip.giveAwayKeyboardFocus();
            };

        tooltip.onFocusLost = [&]
            {
                tooltip.setText(String(cgs.state.params.fOffset.get() * 1000.f), dontSendNotification);
            };

        PI::callAsyncIfCompExists(this, [&] { updateToolTip(); });
    }

    void updateSelOasis()
    {
        if (cgs.selRing > -1 && cgs.selRing < cgs.state.oasis.size())
        {
            auto fOffAsStr = String(State::round_to<float>(cgs.state.params.fOffset));

            auto& presetToUpdate = cgs.state.oasis[cgs.selRing];

            if (presetToUpdate.uniqueId < 1)
            {
                presetToUpdate.uniqueId = cgs.fromGUI.randomBetween(10000, 999999);
                presetToUpdate.evenOffset = String(State::round_to<float>(cgs.state.params.evenOffset));
            }

            presetToUpdate.fOffset = fOffAsStr;
            presetToUpdate.updatePpq();
        }
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();

        Path arc;
        
        //BG FILL ARC
        float dia = 495.5f / figmaWidth * currWidth;
        float thickness = 4.5f / figmaWidth * currWidth;
        float startAngle = 4.69f;
        float endAngle = startAngle + 0.75f;
        
        float x = 23.f / figmaWidth * currWidth;
        float y = -70.f / figmaHeight * currHeight;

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
        float pivotX = 280.f / figmaWidth * currWidth;
        float pivotY = 180.f / figmaHeight * currHeight;
        x = 51.f / figmaWidth * currWidth;
        y = 40.f / figmaHeight * currHeight;
        
        arc.clear();
        arc.addEllipse(0.f, 0.f, rad, rad);
        auto transform = arc.getTransformToScaleToFit(x, y, rad, rad, true);
        transform = transform.rotated(filledAreaEndAngle + 1.03f, pivotX, pivotY);
        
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
    
    void timerCallback() override
    {
        cgs.state.eaPreset.setDirty(true);
        cgs.updateHistory++;
        stopTimer();
    }


    void resized() override
    {
        using namespace EA::GUI::Scaling;

        tooltip.setFont(Custom::Fonts::satoshiRegular().withHeight(12.f / figmaHeight * getHeight()));

        figmaAutoScale(this, tooltip, 0.f, 35.f, 30.f, 13.f);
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

        float xOff = -15.f / figmaWidth * currWidth;
        float yOff = -15.f / figmaHeight * currHeight;

        Path area = Drawable::parseSVGPath("M12.6683 179.992C5.71526 180.168 -0.0968165 174.671 0.0779512 167.718C0.836696 137.531 7.05931 107.695 18.4794 79.6673C29.8995 51.6391 46.3004 25.9504 66.8543 3.82943C71.5887 -1.26587 79.5875 -1.13569 84.4379 3.84921V3.84921C89.2884 8.83412 89.1505 16.7841 84.4449 21.906C66.3645 41.5865 51.9144 64.3595 41.8049 89.1713C31.6953 113.983 26.1151 140.37 25.2928 167.082C25.0788 174.034 19.6214 179.817 12.6683 179.992V179.992Z");
        
        AffineTransform transform = area.getTransformToScaleToFit(0.f, 0.f, currWidth, currHeight, true, Justification::centred);
        area.applyTransform(transform.scaled(1.25f).translated(xOff, yOff).rotated(-0.05f));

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
        String txt = String(cgs.state.params.fOffset.get() * 1000.f);
        tooltip.setText(txt, dontSendNotification);
        tooltip.giveAwayKeyboardFocus();
    }

    constexpr static float figmaWidth = 102.f;
    constexpr static float figmaHeight = 200.f;

private:
    CommonGUIState& cgs;
    double valueInPercentage = 50.f;
    
    EA::Audio::ParamListener freeOffsetListner;

    TextEditor tooltip;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ScatterSlider)
};
