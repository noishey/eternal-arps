/*
  ==============================================================================

    LiveInputsCard.h
    Created: 15 Oct 2024 5:12:06pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class LiveInputsCard  : public juce::Component
{
public:
    LiveInputsCard(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
        
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto rescaled = [&](Rectangle<float> bound)
            {
                Rectangle<float> rect{ bound.getX() / figmaWidth * cW, bound.getY() / figmaHeight * cH, bound.getWidth() / figmaWidth * cW, bound.getHeight() / figmaHeight * cH };
                return rect;
            };

        float corner = 18.f / figmaWidth * cW;
        float thickness = 1.f / figmaWidth * cW;

        //background fill
        float alpha = 1.f;
        if(cgs.state.params.sequencerBypass)
            alpha = 0.5f;
        g.setColour(Colour(255, 224, 101).withAlpha(0.03f * alpha));
        g.fillRoundedRectangle(bounds, corner);
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f * alpha));
        g.drawRoundedRectangle(bounds, corner, thickness);

        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(15.f / figmaHeight * cH));
        

        g.setColour(Colour(255, 224, 101).withAlpha(0.6f * alpha));
        AffineTransform transform = keyIcon.getTransformToScaleToFit(rescaled({ 85.25f, 16.25f, 13.5f, 13.5f }), true, Justification::centred);

        g.fillPath(keyIcon, transform);
        g.drawFittedText("LIVE MIDI INPUT", rescaled({ 110.f, 15.f, 110.f, 16.f }).toNearestInt(), Justification::centredLeft, 1);

        g.setColour(Colours::white.withAlpha(0.36f * alpha));
        g.drawFittedText("your MIDI input instantly\nturned into eternal arpeggios", rescaled({39.f, 38.f, 217.f, 32.f}).toNearestInt(), Justification::centred, 1);
        
        float x = 24.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 1.f / figmaWidth * cW;
        float h = 84.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRect(x, y, w, h);
        
        x = -12.f / figmaWidth * cW;
        y = 33.f / figmaHeight * cH;
        w = 50.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        
        DropShadow glowShadow;
        glowShadow.colour = Colour(255, 224, 101).withAlpha(0.1f);
        glowShadow.radius = int(12 / figmaWidth * cW);
        glowShadow.offset = {0, 0};
        g.saveState();
        juce::AffineTransform rotation = juce::AffineTransform::rotation(-juce::MathConstants<float>::pi * 0.5f, x + w * 0.5f, y + h * 0.5f);
        g.addTransform(rotation);
        glowShadow.drawForRectangle(g, Rectangle<int>((int)x, (int)y, (int)w, (int)h).reduced(int(3.f / figmaWidth * cW)));
        g.setColour(Colour(255, 224, 101).withAlpha(0.72f * alpha));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText("INPUT", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
        g.restoreState(); // restore defaults
    }

    constexpr static float figmaWidth = 281.f;
    constexpr static float figmaHeight = 84.f;
private:
    CommonGUIState& cgs;

    Path keyIcon = Drawable::parseSVGPath("M1.75 13.75C1.3375 13.75 0.9845 13.6033 0.691 13.3098C0.3975 13.0163 0.2505 12.663 0.25 12.25V1.75C0.25 1.3375 0.397 0.9845 0.691 0.691C0.985 0.3975 1.338 0.2505 1.75 0.25H12.25C12.6625 0.25 13.0158 0.397 13.3098 0.691C13.6038 0.985 13.7505 1.338 13.75 1.75V12.25C13.75 12.6625 13.6033 13.0158 13.3098 13.3098C13.0163 13.6038 12.663 13.7505 12.25 13.75H1.75ZM1.75 12.25H4.1875V8.875H4C3.7875 8.875 3.6095 8.803 3.466 8.659C3.3225 8.515 3.2505 8.337 3.25 8.125V1.75H1.75V12.25ZM9.8125 12.25H12.25V1.75H10.75V8.125C10.75 8.3375 10.678 8.51575 10.534 8.65975C10.39 8.80375 10.212 8.8755 10 8.875H9.8125V12.25ZM5.3125 12.25H8.6875V8.875H8.5C8.2875 8.875 8.1095 8.803 7.966 8.659C7.8225 8.515 7.7505 8.337 7.75 8.125V1.75H6.25V8.125C6.25 8.3375 6.178 8.51575 6.034 8.65975C5.89 8.80375 5.712 8.8755 5.5 8.875H5.3125V12.25Z");

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LiveInputsCard)
};
