/*
  ==============================================================================

    ADSREnvelope.h
    Created: 14 Oct 2024 3:52:44pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
class ADSREnvelope : public juce::Component
{
public:
    ADSREnvelope(CommonGUIState& cgsToUse, int idxToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
        , ADSRChangesListener(cgs.updateADSREnvelope, [&]{ repaint(); }, false)
    {
        (idx == 0) ? sampler = &cgs.state.sampler1 : sampler = &cgs.state.sampler2;
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float width = bounds.getWidth();
        float height = bounds.getHeight();
        float thickness = 1.f / figmaWidth * width;
        float startX = 2.f / figmaWidth * width;
        float incHeight = 1.f / figmaHeight * height;
        width = width - startX;
        
        float attackTime = sampler->getAttack();
        float decayTime = sampler->getDecay();
        float sustainLevel = sampler->getSustain();
        float releaseTime = sampler->getRelease();
        
        (idx == 0) ? g.setColour(Colour(241, 207, 82)) : g.setColour(Colour(243, 82, 82));
        
        juce::Point<float> start(startX, height);
        juce::Point<float> attackEnd(attackTime / totalDuration * width + startX, height - (1.0f * height) + incHeight);
        juce::Point<float> decayEnd(attackEnd.x + decayTime / totalDuration * width, height - (sustainLevel * height) + incHeight);
        if (sustainLevel < 0.05f) incHeight = 0.f;
        juce::Point<float> sustainEnd(decayEnd.x, height - (sustainLevel * height) + incHeight);
        juce::Point<float> releaseStart(sustainEnd.x, sustainEnd.y);
        juce::Point<float> releaseEnd(releaseStart.x + releaseTime / totalDuration * width, height);
        
        g.drawLine(start.x, start.y, attackEnd.x, attackEnd.y, thickness);
        g.drawLine(attackEnd.x, attackEnd.y, decayEnd.x, decayEnd.y, thickness);
        g.drawLine(decayEnd.x, decayEnd.y, sustainEnd.x, sustainEnd.y, thickness);
        g.drawLine(sustainEnd.x, sustainEnd.y, releaseStart.x, releaseStart.y, thickness);
        g.drawLine(releaseStart.x, releaseStart.y, releaseEnd.x, releaseEnd.y, thickness);
    }
    
    constexpr static float figmaWidth = 160.f;
    constexpr static float figmaHeight = 42.f;

private:
    CommonGUIState& cgs;
    int idx;
    PI::dsp::Sampler* sampler;
    float totalDuration = 6.f;
    EA::ValueListener<int> ADSRChangesListener;
    
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ADSREnvelope)
};
