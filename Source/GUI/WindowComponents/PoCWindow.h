/*
  ==============================================================================

    PoCWindow.h
    Created: 19 Aug 2024 3:33:15pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "../../ArpComps/ControlButtons.h"
#include "../../ArpComps/XYPad.h"
#include "../../ArpComps/XYPadHelperButtons.h"

#include "../../ArpComps/Visualizer.h"
#include "BypassButton.h"
#include "../../ArpComps/SubWindowChooser.h"
#include "../../Preset/PluginPresetSelComp.h"
#include "../Components/DropVisualizer.h"


class PoCWindow : public juce::Component
{
public:
    PoCWindow(CommonGUIState& cgsToUse, PluginPresetSelComp& ppscToUse);

    void paint (juce::Graphics&) override;
    void resized() override;

    constexpr static float figmaWidth = 988.f;
    constexpr static float figmaHeight = 579.f;

    void setupComboBoxes();
    void setupSliders();

    void handleTransportControlChange();
    void setSubWindow();
    
private:
    CommonGUIState& cgs;
    LookAndFeel_V3 lnf;

    SubWindowChooser subWindowChooser;

    ComboBox transportSourceMenu;
    ControlButtons controlButtons;

    //XY Pad
    ComboBox xParameter;
    ComboBox yParameter;
    XYPad xyPad;
    XYPadHelperButtons xyPadHelperButtons;

    //Visualizer
    Visualizer visualizer;
    PluginPresetSelComp& pluginPresetSelComp;
    
    //Listeners
    EA::AtomicListener<int> subWindowChangesListener;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PoCWindow)
};
