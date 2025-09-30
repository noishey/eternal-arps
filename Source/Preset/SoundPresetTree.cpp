/*
  ==============================================================================

    SoundPresetTree.cpp
    Created: Apr 2023
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "SoundPresetTree.h"
#include <ea_presets/Preset/PresetManager.h>

SoundPresetTree::SoundPresetTree(CustomKnownPluginList& pluginListToUse)
    : pluginList(pluginListToUse)
    , initPresetsBaseIdx(_initPresetsBaseID_)
{
}

void SoundPresetTree::refreshAllPresetDirs(std::function<bool()> scanShouldStop)
{
    menu.clear();
    menu.subMenu.clear();
    initPresetsBaseIdx = _initPresetsBaseID_; // Just a number that will be larger than usual total presets size

    auto cpdArray = pluginList.getTypes();

    auto isVST = [](const String& string) { return string == EASY_OBFUS("VST3") || string == EASY_OBFUS("VST"); };
    auto isAU = [](const String& string) { return string == EASY_OBFUS("AudioUnit"); };

    for (auto& cpd : cpdArray)
    {
        if (scanShouldStop())
            break;

        tempMenu.clear();
        tempMenu.subMenu.clear();
        
        if (isVST(cpd.pluginFormatName)) // if the plugin file does not exist, do not add it to the preset menu
        {
            if (!File(cpd.fileOrIdentifier).exists())
                continue;
        }

#if !JucePlugin_IsMidiEffect && JUCE_MAC
        else if (isAU(cpd.pluginFormatName)) // if the plugin file does not exist, do not add it to the preset menu
        {
            if (!aupluginformat.doesPluginStillExist(cpd.getPluginDescription()))
                continue;
        }
#endif

        int idx = initPresetsBaseIdx++;
        tempMenu[idx] = {cpd.name, cpd.fileOrIdentifier};
        menu.subMenu.insert({cpd.manufacturerName, tempMenu});
    }
    
    // Company wise sorting
    bkpMenu = menu;
    menu.clear();
    menu.subMenu.clear();
    bool exists = false;
    
    for (auto& item : bkpMenu.subMenu)
    {
        auto& currCompany = item.first;
        exists = false;
        for (auto& comp : menu.subMenu)
        {
            if (comp.first == currCompany)
            {
                exists = true;
                break;
            }
        }
        
        if (!exists)
        {
            for (auto& item2 : bkpMenu.subMenu)
            {
                if (item2.first == currCompany)
                {
                    for(auto& [idx, val] : item2.second)
                        companyMenu[idx] = val;
                }
            }
            menu.subMenu.insert({currCompany, companyMenu});
            companyMenu.clear();
        }
    }
}
