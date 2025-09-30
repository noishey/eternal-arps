/*
  ==============================================================================

    SoundWindow.h
    Created: 8 Oct 2024 4:49:12pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../WindowComponents/SoundPresetSelComp.h"
#include "../WindowComponents/SoundWindowUtils.h"
#include "ReverbToggle.h"
#include "ReverbUI.h"
#include "SamplerUI.h"
#include "ComboPresetSel.h"
#include "VelCurveSelection.h"
#include "../../ArpComps/Utilities/SoundOctaveStepper.h"
#include "ADSREnvelope.h"

//==============================================================================
class SoundWindow : public juce::Component, public juce::Slider::Listener
{
public:
    SoundWindow(CommonGUIState& cgsToUse, ComboPresetSel& comboPresetSel, SoundPresetSelComp& comp1, SoundPresetSelComp& comp2);
    ~SoundWindow() override;
    
    void paint (juce::Graphics&) override;
    void resized() override;
    
    void repaintComps();
    void setAlphaforDisabled();
    
    void sliderValueChanged(juce::Slider* slider) override;
    void showHideHostSwitch();
    void setAlphaBasedOnHost();
    
    constexpr static float figmaWidth = 988.f;
    constexpr static float figmaHeight = 579.f;
    
private:
    CommonGUIState& cgs;
    ComboPresetSel& comboPresetSel;
    SoundPresetSelComp& soundPresetSelComp1;
    SoundPresetSelComp& soundPresetSelComp2;
    OpenHostWindowSwitch openHost1, openHost2;
    
    MuteButton mute1, mute2;
    VolumeSlider vol1, vol2;
    SamplerSlider tune1, tune2;
    EngineKnobs pan1, pan2;
    EngineKnobs reverbSend1, reverbSend2;
    ReverbToggle revTog1, revTog2;
    SamplerUI arpSamplerUI, instSamplerUI;
    VelCurveSelection velCurve;
    SoundOctaveStepper octaveStepper1, octaveStepper2;
    ADSREnvelope adsr1, adsr2;
    CloseButton closeButton;
    ReverbMainToggle revMainToggle;
    ReverbUI reverbUi;
    VelLimit velLimit;
    InstIconComp icon1, icon2;
    ModeSwitch playModeSwitch;
    PowerButton powerButton;

    Path arpIcon = Drawable::parseSVGPath("M4.24264 0L8.48528 4.24264L4.24264 8.48528L0 4.24264L4.24264 0Z M4.24264 11L7.07107 13.8284L4.24264 16.6569L1.41421 13.8284L4.24264 11Z M12.2427 13L15.7782 16.5355L12.2427 20.0711L8.70714 16.5355L12.2427 13Z M12.2427 5L15.0711 7.82843L12.2427 10.6569L9.41425 7.82843L12.2427 5Z");
    Path instIcon = Drawable::parseSVGPath("M16 0H2C0.9 0 0 0.9 0 2V16C0 17.1 0.9 18 2 18H16C17.1 18 18 17.1 18 16V2C18 0.9 17.1 0 16 0ZM11 11.5H11.25V16H6.75V11.5H7C7.55 11.5 8 11.05 8 10.5V2H10V10.5C10 11.05 10.45 11.5 11 11.5ZM2 2H4V10.5C4 11.05 4.45 11.5 5 11.5H5.25V16H2V2ZM16 16H12.75V11.5H13C13.55 11.5 14 11.05 14 10.5V2H16V16Z");
    
    EA::ValueListener<int> repaintListener;
    EA::ValueListener<int> reverbToggleListener;
    EA::ValueListener<bool> modeSwitchListener;
    EA::ValueListener<int> hostChangeListener;
    
    EA::ValueListener<bool> velCurveHoverListener;
    EA::ValueListener<bool> velLimitHoverListener;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SoundWindow)
};
