/*
  ==============================================================================

    MelodyInstrumentOctaveStepper.h
    Created: 16 Sep 2024 4:56:47pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

class SoundOctaveStepper : public Component
{
public:
    enum ColourIds
    {
        switchOnBackgroundColour = 0x1B06001,
        borderColour = 0x1B06006
    };

    SoundOctaveStepper(CommonGUIState& cgsToUse, int idxToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
        , buttonDec([&](const MouseEvent&) { tweakValue(-1); })
        , buttonInc([&](const MouseEvent&) { tweakValue(+1); })
        , presetChanged(cgs.state.comboPresetChanged, [&] { repaint(); }, false)
    {
        addAndMakeVisible(buttonDec);
        addAndMakeVisible(buttonInc);
        
        (idx == 0) ? val = &cgs.fromGUI.soundOctaveTranspose1 : val = &cgs.fromGUI.soundOctaveTranspose2;

        setInterceptsMouseClicks(false, true);
    }

    void resized() override
    {
        using namespace EA::GUI::Scaling;

        figmaAutoScale(this, buttonDec, 0, 0, 8, 18);
        figmaAutoScale(this, buttonInc, 26, 0, 10, 18);
    }

    void tweakValue(int num)
    {
        int newValue = *val + num;
        
        if (newValue >= -2 && newValue <= 2) 
        {
            *val = newValue;
            cgs.pushFromGUItoProcessor();
        }
        repaint();
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();

        float reduceFactor = 1.f / figmaWidth * currWidth;
        float corner = 3.f / figmaWidth * currWidth;

        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.fillRoundedRectangle(bounds.reduced(reduceFactor), corner);

        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        float x = 3.f / figmaWidth * currWidth;
        float y = 4.5f / figmaHeight * currHeight;
        float w = 5.f / figmaWidth * currWidth;
        float h = 9.f / figmaHeight * currHeight;
        AffineTransform affineTransformPath = minusIcon.getTransformToScaleToFit({ x, y, w, h }, true, Justification::centred);
        g.fillPath(minusIcon, affineTransformPath);

        x = 26.f / figmaWidth * currWidth;
        y = 5.5f / figmaHeight * currHeight;
        w = 8.f / figmaWidth * currWidth;
        h = 7.f / figmaHeight * currHeight;
        affineTransformPath = plusIcon.getTransformToScaleToFit({ x, y, w, h }, true, Justification::centred);
        g.fillPath(plusIcon, affineTransformPath);

        h = 12.f / figmaHeight * currHeight;
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h));
        g.drawFittedText(String(*val), getLocalBounds(), Justification::centred, 1);
    }

    constexpr static float figmaWidth = 36.f;
    constexpr static float figmaHeight = 18.f;

private:
    CommonGUIState& cgs;
    int idx;
    int* val;

    PI::CallbackSwitch buttonDec;
    PI::CallbackSwitch buttonInc;

    Path plusIcon = Drawable::parseSVGPath("M5.34 2.33V3.03H3.27V5.1H2.57V3.03H0.5L0.5 2.33H2.57V0.26H3.27V2.33H5.34Z");
    Path minusIcon = Drawable::parseSVGPath("M2.84 0.88V1.6H0.46V0.88H2.84Z");
    
    EA::ValueListener<int> presetChanged;
};
