/*
  ==============================================================================

    SoundPreset.cpp
    Created: 4 Mar 2022 9:30:28am
    Author:  Suganthan

  ==============================================================================
*/

#include "SoundPreset.h"

SoundPreset::SoundPreset(HostManager& hostManagerToUse, int i)
    : hostManager(hostManagerToUse)
    , synthList(hostManager.synthList)
    , isInitPreset(false)
    , idx(i)
{
    getInfo().name = EASY_OBFUS("No Sound");
}

String SoundPreset::getPresetExtension()
{
    return "";
}

void SoundPreset::serializePreset(EA::Reflector& ref, bool doesInvolvePresetFile)
{
    hostManager.doesInvolvePresetFile = doesInvolvePresetFile;
    hostManager.idxToSerialize = idx;
    ref.addChild(EASY_OBFUS("hostManager"), hostManager);
}

void SoundPreset::serialize(EA::Reflector& ref)
{
    bool value = isInitPreset.load();

    ref.add(EASY_OBFUS("isInitPreset"), value);

    if(ref.isLoading())
        isInitPreset.store(value);

    // This below function will tell the base that we are saving it as a DAW state save and will serialize preset file path and dirtyness additionally
    Base::serialize(ref, false);
}

void SoundPreset::initPreset()
{
    getInfo().setLastSelectedFile(File());
    getInfo().name = String(EASY_OBFUS("Init"));
    getInfo().setDirty(false);
}
