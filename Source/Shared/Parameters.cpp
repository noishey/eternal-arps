#include "Parameters.h"

ParamSerializer::ParamSerializer(EA::Audio::ParamHolderBase& paramToUse) : param(paramToUse) {}

void ParamSerializer::serialize(EA::Reflector& ref)
{
    ref.add("Name", param.getParam()->paramID);
    ref.add("Value", *param.getParam());
}

Parameters::Parameters()
        : sequencerBypass       (juce::ParameterID("SequencerBypass", 1), "Sequencer Bypass", false)
        
        , notesCount            (juce::ParameterID{"notesCount", 1}, "No.of Notes", 1, 48, 7)
        , fOffset               (juce::ParameterID{"fOffset", 1}, "Scatter", Range<float>(0.f, 1.f), 0.f)
        , evenOffset            (juce::ParameterID{"evenOffset", 1}, "Variation", Range<float>(0.f, 1.f), 0.f)
        , globalOffset          (juce::ParameterID{"globalOffset", 1}, "Start", Range<float>(0.f, 1.f), 0.f)

#if !JucePlugin_IsMidiEffect
        , gate                  (juce::ParameterID{"gate", 1}, "Gate", Range<float>(0.001f, 1.f), 0.1f)
#else
        , gate                  (juce::ParameterID{"gate", 1}, "Gate", Range<float>(0.001f, 1.f), 0.25f)
#endif
        , velocity              (juce::ParameterID{"velocity", 1}, "Velocity", 1, 127, 64)

        , bypass                ()
        , saveStateChange       (juce::ParameterID{"dummy", 1}, "Save State Change", false)
{
    add(sequencerBypass, notesCount, fOffset, evenOffset, globalOffset, gate, velocity, bypass, saveStateChange);
}

#if !JucePlugin_IsMidiEffect
void Parameters::addForwardParameters(AudioProcessor& processor)
{
    for (int i = 0; i < forwardingParameters.size(); i++)
    {
        //After the the params are added to the processor, it will take care of the deletion
        forwardingParameters[i] = new ForwardingParameter(i);
        processor.addParameter(forwardingParameters[i]);
    }
}
#endif

void Parameters::serialize(EA::Reflector& ar)
{
    if (ar.isSaving())
    {
        for (auto& param : params)
        {
            ParamSerializer serialized(*param.second.param);
            ar.addChild("Param", serialized);
        }
    }
    else
    {
        auto& treeLoader = dynamic_cast<EA::Serializing::TreeLoader&>(ar);

        auto& tree = treeLoader.tree;

        for (int index = 0; index < tree.getNumChildren(); ++index)
        {
            auto childTree = tree.getChild(index);
            String name = childTree["Name"];

            if (auto* param = params.getValue(name))
            {
                EA::Serializing::TreeLoader childSerializer(childTree);
                serializeObject(*param->param, childSerializer);
            }
        }
    }
}
