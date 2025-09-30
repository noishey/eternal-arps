#pragma once

#include <ea_common/Serializing/Specializations.h>
#include <ea_data_structures/ea_data_structures.h>
#include <ea_plugin_utils/ea_plugin_utils.h>
#include "ForwardingParameter.h"

struct ParamSerializer
{
    explicit ParamSerializer(EA::Audio::ParamHolderBase& paramToUse);
    void serialize(EA::Reflector& ref);

    EA::Audio::ParamHolderBase& param;
};

// VST3 mandatory bypass parameter
struct BypassParameter : public juce::RangedAudioParameter
{
    explicit BypassParameter()
    : juce::RangedAudioParameter({"byps", 1},
                                 "Dummy Bypass", ""), value(0.f), range(0.f, 1.f, 0.01f)
    {
        setValueNotifyingHost(getValue());
    }

    juce::String getName(int) const override { return "Dummy Bypass"; }
    float value{0.f};
    float getValue() const override { return value; }
    float getValueForText(const juce::String &text) const override
    {
        auto tf = std::atof(text.toRawUTF8());
        return static_cast<float> (std::max(std::min(tf, 1.0), 0.0));
    }
    float getDefaultValue() const override { return 0.0; }
    void setValue(float f) override { value = f; }
    juce::String getText(float, int ) const override
    {
        return (value > 0.5 ? "Bypassed" : "Active");
    }
    bool isAutomatable() const override { return false; }

    const juce::NormalisableRange<float> &getNormalisableRange() const override { return range; }
    juce::NormalisableRange<float> range;
};

//Derives from `EA::Audio::ParamList` which makes it easier to create, `add`, save/retrieve parameters.
struct Parameters : EA::Audio::ParamList
{
    Parameters();
    
    // Sequencer Bypass Parameter
    EA::Audio::BoolParam sequencerBypass;
    
    //Qunatization Offset
    EA::Audio::IntParam notesCount;

    //Free Offset
    EA::Audio::FloatParam fOffset;

    //Even Offset
    EA::Audio::FloatParam evenOffset;

    //Global Offset
    EA::Audio::FloatParam globalOffset;

    //Gate Length
    EA::Audio::FloatParam gate;

    //Arp Note's GUI Velocity
    EA::Audio::IntParam velocity;
    
    // VST3 mandatory bypass Parameter
    EA::Audio::ParamHolder<BypassParameter> bypass;

    // Dummy parameter to let know the DAW that it should save the plugin because the internal plugin has changed its state
    EA::Audio::BoolParam saveStateChange;

#if !JucePlugin_IsMidiEffect

    // Adds 32 parameters to link with 32 parameters of the hosted synth
    void addForwardParameters(AudioProcessor& processor);

    // Adds 32 parameters to link with 32 parameters of the hosted synth
    ForwardingParameters forwardingParameters;

#endif
    
    //////////////////  Processor GUI Communication Part 2  ////////////////// Part 1 is via chordNoteList pushes

    void serialize(EA::Reflector& ar) override;
};
