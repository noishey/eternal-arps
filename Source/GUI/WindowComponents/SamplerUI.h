/*
  ==============================================================================

    SamplerUI.h
    Created: 7 Aug 2024 4:52:06pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "SamplerSlider.h"

class SamplerUI : public Component, public PI::dsp::Sampler::Listener, public juce::Slider::Listener
{
public:
    SamplerUI(CommonGUIState& cgsToUse, Sampler& samplerToUse, int idxToUse)
        : cgs(cgsToUse)
        , sampler(samplerToUse)
        , idx(idxToUse)
        , attackSlider(EASY_OBFUS("attack"), sampler, idx, 0.0, 2.0, 0.01, 0.01)
        , decaySlider(EASY_OBFUS("decay"), sampler, idx, 0.0, 2.0, 0.01, 0.09)
        , sustainSlider(EASY_OBFUS("sustain"), sampler, idx, 0.0, 1.0, 0.01, 1.0)
        , releaseSlider(EASY_OBFUS("release"), sampler, idx, 0.0, 2.0, 0.01, 0.09)
    {
        EA::GUI::Utils::addAndMakeVisible(this, attackSlider, decaySlider, sustainSlider, releaseSlider);
        
        sampler.addListener(this);
        attackSlider.addListener(this);
        decaySlider.addListener(this);
        sustainSlider.addListener(this);
        releaseSlider.addListener(this);
    }
    
    ~SamplerUI() override
    {
        sampler.removeListener(this);
    }
 
    void resized() override
    {
        using namespace EA::GUI::Scaling;
        
        figmaAutoScale(this, attackSlider, 0, 0, 36, 49);
        figmaAutoScale(this, decaySlider, 48, 0, 36, 49);
        figmaAutoScale(this, sustainSlider, 96, 0, 36, 49);
        figmaAutoScale(this, releaseSlider, 144, 0, 36, 49);
    }
    
    void sliderValueChanged(juce::Slider* slider) override
    {
        if (slider == &attackSlider)
            sampler.setAttack(static_cast<float>(attackSlider.getValue()));
        else if (slider == &decaySlider)
            sampler.setDecay(static_cast<float>(decaySlider.getValue()));
        else if (slider == &sustainSlider)
            sampler.setSustain(static_cast<float>(sustainSlider.getValue()));
        else if (slider == &releaseSlider)
            sampler.setRelease(static_cast<float>(releaseSlider.getValue()));
    }
    
    void fileLoadChanged(PI::dsp::Sampler& /*from*/, const juce::File& /*newFileName*/) override {}
    void clearThumbnailChanged(PI::dsp::Sampler& /*from*/) override {}
    void transposeChanged(PI::dsp::Sampler& /*from*/, const int /*newTranpose*/) override {}
    void sampleVolumeChanged(PI::dsp::Sampler& /*from*/, const float /*newVolume*/) override {}
    void envelopeChanged(PI::dsp::Sampler& from) override
    {
        if (&sampler != &from) return;
        
        attackSlider.setValue(from.getAttack(), juce::sendNotificationAsync);
        decaySlider.setValue(from.getDecay(), juce::sendNotificationAsync);
        sustainSlider.setValue(from.getSustain(), juce::sendNotificationAsync);
        releaseSlider.setValue(from.getRelease(), juce::sendNotificationAsync);
        cgs.updateADSREnvelope++;
    }
    
    CommonGUIState& cgs;
    Sampler& sampler;
    int idx;
    SamplerSlider attackSlider, decaySlider, sustainSlider, releaseSlider;
    
    constexpr static float figmaWidth = 180.f;
    constexpr static float figmaHeight = 49.f;
};
