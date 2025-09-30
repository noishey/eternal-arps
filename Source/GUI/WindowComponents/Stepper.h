/*
  ==============================================================================

    Stepper.h
    Created: 22 Aug 2023 5:10:31pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "../../Shared/PluginFonts.h"

//******************** Tempo Stepper **********************************************

class TempoStepper : public Component
{
public:
    enum ColourIds
    {
        switchOnBackgroundColour = 0x1B06001,
        borderColour = 0x1B06006
    };

    TempoStepper(CommonGUIState&);

    constexpr static float figmaWidth = 58.f;
    constexpr static float figmaHeight = 20.f;

    void manuallyTweakTempo();

    CommonGUIState& cgs;
    PI::CustomTextEditor numDisplay;
private:

    void resized() override;
    void paint(Graphics&) override;
    
    void tweakTempo(int num);
    void refreshText();
    void updateTextInput();

    PI::CallbackSwitch buttonDec;
    PI::CallbackSwitch buttonInc;

    Path plusIcon = Drawable::parseSVGPath(EASY_OBFUS("M5.34 2.33V3.03H3.27V5.1H2.57V3.03H0.5L0.5 2.33H2.57V0.26H3.27V2.33H5.34Z"));
    Path minusIcon = Drawable::parseSVGPath(EASY_OBFUS("M2.84 0.88V1.6H0.46V0.88H2.84Z"));

    EA::ValueListener<double> bpmChangesListener;
    EA::ValueListener<int> tmpSrcChangesListener;

};
