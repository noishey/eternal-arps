/*
  ==============================================================================

    RepeaterPreset.h
    Created: 13 Apr 2023
    Author: Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <ea_presets/ea_presets.h>
#include <juce_core/juce_core.h>
#include <ea_common/Serializing/Specializations.h>
#include "../ArpComps/ArpPreset.h"

#if !JucePlugin_IsMidiEffect
    #include "SoundPresetBackendManager.h"
#endif

using namespace juce;
using namespace EA::Presets;

struct EternalArpsPreset : public Base
{
#if !JucePlugin_IsMidiEffect
    EternalArpsPreset(EA::Vector<ArpPreset>&, SoundPresetBackendManager&, PI::dsp::Sampler&, bool&);
#else
    EternalArpsPreset(EA::Vector<ArpPreset>&);
#endif
    String getPresetExtension() override;

    virtual void serializePreset(EA::Reflector& ref, bool doesInvolvePresetFile) override;
    void serialize(EA::Reflector& ref);

    void initPreset(); // on selecting 'Init Preset' from menu, this function is called and plugin is reset to default empty state - without Preset
    void defaultPreset();

    PresetDirs getPresetsDirs() override;
    
    EA::Vector<ArpPreset>& oasis;
    
#if !JucePlugin_IsMidiEffect
    SoundPresetBackendManager& refresher;
    PI::dsp::Sampler& sampler1;
    bool& soundLock;
#endif
};
