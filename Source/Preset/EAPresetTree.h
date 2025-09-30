/*
  ==============================================================================

    RepeaterPresetTree.h
    Created: 19 May 2023 5:01:56pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <ea_presets/Base/PresetBase.h>
#include <ea_presets/Preset/PresetDescription.h>
#include <ea_presets/Preset/PresetTree.h>
#include <ea_data_structures/ea_data_structures.h>
#include <juce_gui_basics/juce_gui_basics.h>

using namespace EA::Presets;
using namespace juce;

struct EAPresetTree
{
    EAPresetTree(Base& baseToUse);

    // Refreshes the presetDirs preset; ONLY CALL THIS FROM THE PresetSelectionComp This also sets PresetSelectionComp::currentSelectedID depending upon the preset file used
    void refreshAllPresetDirs(std::function<bool()> scanShouldStop);
    Descriptions getDescriptions();

    // Gets Description from the stored tree
    Description getPreset(int index);
    
    // Gets Description from given file if it is compatible
    std::unique_ptr<Description> getPresetIfCompatible(File file);
    void loadIndex(int index);
    int treeSize;
    juce::PopupMenu menu;

    Base& base;
    int currentSelectedId = -4; //-4::uid for not finding any selectable among the menu items

    PresetDirs dirs;

    std::function<std::unique_ptr<Description>(File)> getPresetDesc;
    EA::Vector<Tree> children;
};
