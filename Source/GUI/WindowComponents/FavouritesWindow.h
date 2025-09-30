/*
  ==============================================================================

    FavouritesWindow.h
    Created: 8 Oct 2024 4:16:56pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "../../Preset/PluginPresetSelComp.h"
#include "../../ArpComps/Visualizer.h"
#include "../Components/PlayModeSwitch.h"
#include "../Components/PresetMaker.h"
#include "../Components/FavTab.h"

#if !JucePlugin_IsMidiEffect
    #include "SoundLock.h"
#endif

//==============================================================================
/*
*/
class FavouritesWindow  : public juce::Component
{
public:
    FavouritesWindow(CommonGUIState& cgsToUse, PluginPresetSelComp& ppscToUse);

    void resized() override;

    constexpr static float figmaWidth = 988.f;
    constexpr static float figmaHeight = 579.f;

private:
    CommonGUIState& cgs;
    PluginPresetSelComp& pluginPresetSelComp;

    PresetMakerTab presetMaker;
    FavTab favTab;
    Visualizer visualizer;
    
#if !JucePlugin_IsMidiEffect
    SoundLock soundLock;
#endif


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FavouritesWindow)
};
