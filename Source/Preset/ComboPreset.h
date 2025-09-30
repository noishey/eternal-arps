/*
  ==============================================================================

    ComboPreset.h
    Created: 25 Sep 2024 12:48:20pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include <ea_presets/ea_presets.h>
#include <ea_common/Serializing/Specializations.h>
#include "../Shared/VecSerializer.h"
#include "../Shared/FromGUIToProcessor.h"
#include "SoundPresetBackendManager.h"

using namespace juce;
using namespace EA::Presets;

struct ComboPreset : public Base
{
    ComboPreset(SoundPresetBackendManager& spbmToUse, PI::dsp::Sampler& s1ToUse, PI::dsp::Sampler& s2ToUse, EA::Vector<float>& volVecToUse, EA::Vector<float>& panVecToUse, EA::Vector<float>& revSendVecToUse, EA::Vector<int>& muteVecToUse, EA::Vector<int>& revToggleVecToUse, FromGUIToProcessor &fromGUIToUse)
        : refresher(spbmToUse)
        , sampler1(s1ToUse)
        , sampler2(s2ToUse)
        , volumeIndB(volVecToUse)
        , pan(panVecToUse)
        , muteSound(muteVecToUse)
        , reverbToggle(revToggleVecToUse)
        , reverbSend(revSendVecToUse)
        , fromGUI(fromGUIToUse)
    {
        getInfo().init(getPresetsDirs(), getPresetExtension());
    }
    
    String getPresetExtension() override
    {
        return EASY_OBFUS("comboPreset");
    }

    void serializePreset(EA::Reflector& ref, bool) override
    {
        ref.add("velCurve", fromGUI.velCurve);
        ref.add("velLimitUp", fromGUI.velLimitUp);
        ref.add("velLimitLow", fromGUI.velLimitLow);
        ref.add("soundOctaveTranspose1", fromGUI.soundOctaveTranspose1);
        ref.add("soundOctaveTranspose2", fromGUI.soundOctaveTranspose2);
        
        for (size_t i = 0; i < refresher.soundPresets.size(); ++i)
        {
            auto& sp = refresher.soundPresets[i];
            ref.addChild("SoundPreset" + String(i), sp);
        }
        
        if (ref.isLoading())
            refresher.startPresetRefresh();
        
        ref.addChild(EASY_OBFUS("sampler1"), sampler1);
        ref.addChild(EASY_OBFUS("sampler2"), sampler2);
        
        auto helper1 = VecSerializer<float> { volumeIndB, "volumeIndB" };
        auto helper2 = VecSerializer<float> { pan, "panVec" };
        auto helper3 = VecSerializer<int>   { muteSound, "muteSound"};
        auto helper4 = VecSerializer<int>   { reverbToggle, "reverbToggle"};
        auto helper5 = VecSerializer<float> { reverbSend, "reverbSend"};
        ref.addChild("volumeIndB", helper1);
        ref.addChild("panVec", helper2);
        ref.addChild("muteSound", helper3);
        ref.addChild("reverbToggle", helper4);
        ref.addChild("reverbSend", helper5);
    }
    
    void serialize(EA::Reflector& ref)
    {
        Base::serialize(ref, false);
    }
    
    PresetDirs getPresetsDirs() override
    {
        PresetDirs dirs;

        dirs[(EASY_OBFUS("Combo"))] = EA::Files::getAppsSharedDocumentsDir() / EASY_OBFUS("Factory") / EASY_OBFUS("Combo");
        
        return dirs;
    }
    
    SoundPresetBackendManager& refresher;
    PI::dsp::Sampler& sampler1;
    PI::dsp::Sampler& sampler2;
    EA::Vector<float>& volumeIndB;
    EA::Vector<float>& pan;
    EA::Vector<int>& muteSound;
    EA::Vector<int>& reverbToggle;
    EA::Vector<float>& reverbSend;
    FromGUIToProcessor& fromGUI;
};
