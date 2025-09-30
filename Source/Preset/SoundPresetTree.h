/*
  ==============================================================================

    SoundPresetTree.h
    Created: Apr 2023
    Author:  Pitch Innovations

  ==============================================================================
*/

/*


                                PluginPresetTree
                                         |
                                   |          |
                                 |                |
                              |                     |
                            |                         |
                        SoundPreset           SoundPreset

*/

#pragma once
#include <ea_presets/Base/PresetBase.h>
#include <ea_presets/Preset/PresetDescription.h>
#include <ea_presets/Preset/PresetTree.h>
#include <ea_data_structures/ea_data_structures.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "../Hosting/CustomKnownPluginList.h"
#include "SoundPreset.h"
#define _initPresetsBaseID_ 2000000000

using namespace EA::Presets;
using namespace juce;

struct MenuMap : std::map<int, std::pair<juce::String, juce::String>>
{
    std::multimap<juce::String, MenuMap> subMenu;
};

// A tree with multiple plugins' preset folder trees
struct SoundPresetTree
{
    SoundPresetTree(CustomKnownPluginList& pluginListToUse);

    void refreshAllPresetDirs(std::function<bool()> scanShouldStop);
    
    MenuMap menu, bkpMenu, companyMenu, tempMenu;

    CustomKnownPluginList& pluginList;

#if !JucePlugin_IsMidiEffect && JUCE_MAC
    AudioUnitPluginFormat aupluginformat;
#endif

private:
    int initPresetsBaseIdx;
};
