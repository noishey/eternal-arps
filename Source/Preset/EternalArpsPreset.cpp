/*
  ==============================================================================

    RepeaterPreset.cpp
    Created: 13 Apr 2023
    Author: Pitch Innovations

  ==============================================================================
*/

#include "EternalArpsPreset.h"
#include "../Shared/VecSerializer.h"

#if !JucePlugin_IsMidiEffect
EternalArpsPreset::EternalArpsPreset(EA::Vector<ArpPreset>& oasisToUse, SoundPresetBackendManager& refresherToUse, PI::dsp::Sampler& s1ToUse, bool& soundLockToUse)
    : oasis(oasisToUse)
    , refresher(refresherToUse)
    , sampler1(s1ToUse)
    , soundLock(soundLockToUse)
#else
EternalArpsPreset::EternalArpsPreset(EA::Vector<ArpPreset>& oasisToUse)
    : oasis(oasisToUse)
#endif
{
    getInfo().init(getPresetsDirs(), getPresetExtension());
}

String EternalArpsPreset::getPresetExtension()
{
    return EASY_OBFUS("ArpPreset");
}

void EternalArpsPreset::serializePreset(EA::Reflector& ref, bool)
{
    auto helper1 = VecSerializer<ArpPreset>(oasis, "InnerPresets");
    ref.addChild("InnerPresets", helper1);
    
#if !JucePlugin_IsMidiEffect
    if (ref.isSaving() || (ref.isLoading() && !soundLock))
    {
        ref.addChild("SoundPreset0", refresher.soundPresets[0]);
        
        if (ref.isLoading())
            refresher.startPresetRefresh();
        
        ref.addChild(EASY_OBFUS("sampler1"), sampler1);
    }
#endif
}

PresetDirs EternalArpsPreset::getPresetsDirs()
{
    PresetDirs dirs;

    dirs[(EASY_OBFUS("Factory"))] = EA::Files::getAppsSharedDocumentsDir() / EASY_OBFUS("Factory") / EASY_OBFUS("Presets");
    dirs[(EASY_OBFUS("User"))] = EA::Files::getAppsUserDocumentsDir() / EASY_OBFUS("User Presets");

    return dirs;
}

void EternalArpsPreset::serialize(EA::Reflector &ref)
{
    // This below function will tell the base that we are saving it as a DAW state save and will serialize preset file path and dirtyness additionally
    Base::serialize(ref, false);
}

void EternalArpsPreset::initPreset()
{
    getInfo().name = EASY_OBFUS_JS("Init");
    getInfo().setLastSelectedFile(File());
    getInfo().setDirty(false);
}

void EternalArpsPreset::defaultPreset()
{
    getInfo().name = EASY_OBFUS_JS("Default");
    getInfo().setLastSelectedFile(File());
    getInfo().setDirty(false);
}
