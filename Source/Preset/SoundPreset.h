/*
  ==============================================================================

    SoundPreset.h
    Created: 4 Mar 2022 9:30:28am
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include <ea_presets/ea_presets.h>
#include <juce_core/juce_core.h>
#include <ea_common/Serializing/Specializations.h>
#include "../Hosting/CustomKnownPluginList.h"
#include "../Processor/SubProcessors/HostManager.h"

using namespace juce;
using namespace EA::Presets;

struct SoundPreset : public Base
{
    SoundPreset(HostManager& hostManagerToUse, int i);
    String getPresetExtension() override;

    virtual void serializePreset(EA::Reflector& ref, bool doesInvolvePresetFile) override;
    void serialize(EA::Reflector& ref);

    void initPreset();

    HostManager& hostManager;
    CustomKnownPluginList& synthList;

    // Used to determine whether the sound preset loaded/saved is a init preset
    std::atomic<bool> isInitPreset;
    const int idx;
    
    int currentSelectedIdx { -4 };
};
