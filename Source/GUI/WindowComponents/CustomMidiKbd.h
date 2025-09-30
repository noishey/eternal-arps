/*
  ==============================================================================

    CustomMidiKbd.h
    Created: 30 Aug 2024 7:26:27pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================

class CustomMidiKbd : public juce::MidiKeyboardComponent, public ComponentListener
{
public:
    CustomMidiKbd(CommonGUIState& cgsToUse)
        : juce::MidiKeyboardComponent(cgsToUse.state.keyState, juce::KeyboardComponentBase::Orientation::horizontalKeyboard)
        , cgs(cgsToUse)
    {
        clearKeyMappings();
        setKeyWidth(27.f);
        setAvailableRange(36, 95);
        setBlackNoteWidthProportion(1.f);
        setBlackNoteLengthProportion(0.5f);
        setScrollButtonsVisible(false);
        addComponentListener(this);
        
        setColour(MidiKeyboardComponent::whiteNoteColourId, Colours::transparentWhite);
        setColour(MidiKeyboardComponent::blackNoteColourId, Colours::transparentWhite);
        setColour(MidiKeyboardComponent::shadowColourId, Colours::transparentWhite);
        setColour(MidiKeyboardComponent::keySeparatorLineColourId, Colours::transparentWhite);
    }
    
    void componentMovedOrResized (Component&, bool, bool wasResized) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto width = bounds.getWidth();
        if (wasResized)
            setKeyWidth(27.f / figmaWidth * width);
    }
    
    Range<float> getKeyPosition (int midiNoteNumber, float) const override
    {
        auto bounds = getLocalBounds().toFloat();
        auto width = bounds.getWidth();
        
        float calcStart = 0.f;
        auto defWidth = 27.f;
        int octave = midiNoteNumber / 12;
        auto start = 567.f + (octave - 3) * 191.f;
        
        int diff = midiNoteNumber - (octave * 12);
        
        if (diff <= 4)
            calcStart = start + defWidth * 0.5f * diff;
        else
            calcStart = start + defWidth * (0.5f * diff + 0.5f);
        
        return { calcStart / figmaWidth * width, (calcStart + 27.f) / figmaWidth * width};
    }
    
    void drawWhiteNote(int midiNoteNumber, Graphics& g, Rectangle<float> area, bool isDown, bool, Colour, Colour textColour) override
    {
        float width = area.getWidth();
        float height = area.getHeight();
        float cH = getLocalBounds().getHeight();
        float x = (2.5f / 27.f * width) + area.getX();
        float y = 19.f / figmaHeight * height;
        float w = 20.f / 27.f * width;
        float h = 20.f / figmaHeight * height;
        float reduceFactor = 2.f / 27.f * width;
        
        Rectangle<float> rect {x, y, w, h};
        
        // Fill gradient
        auto transform = key.getTransformToScaleToFit(rect, true, Justification::centred);
        if (cgs.state.splitPoint.first && midiNoteNumber > cgs.state.splitPoint.second)
        {
            ColourGradient grad;
            grad = ColourGradient::horizontal(Colour(237, 142, 142), x, Colour(169, 90, 90), x + w);
            grad.addColour(0.5, Colour(201, 106, 106));
            g.setGradientFill(grad);
        }
        else
        {
            ColourGradient grad;
            grad = ColourGradient::horizontal(Colour(251, 230, 123), x, Colour(212, 160, 65), x + w);
            grad.addColour(0.5, Colour(247, 209, 78));
            g.setGradientFill(grad);
        }
        g.fillPath(key, transform);
        
        // Inner fill
        if (isDown)
            g.setColour(Colour(0, 0, 0).withAlpha(0.56f));
        else
            g.setColour(Colour(0, 0, 0).withAlpha(0.1f));
        transform = innerKey.getTransformToScaleToFit(rect.reduced(reduceFactor), true, Justification::centred);
        g.fillPath(innerKey, transform);
        
        // Text
        auto text = getWhiteNoteText (midiNoteNumber);

        if (text.isNotEmpty())
        {
            g.setColour (textColour);
            g.setFont(Custom::Fonts::satoshiRegular(10.f / figmaHeight * cH).boldened());
            g.drawText(text, area.withTrimmedTop(17.f / figmaHeight * cH), Justification::centred, false);
        }
    }

    void drawBlackNote(int midiNoteNumber, Graphics& g, Rectangle<float> area, bool isDown, bool, Colour) override
    {
        float width = area.getWidth();
        float height = area.getHeight();
        float x = (3.2f / 27.f * width) + area.getX();
        float y = 1.f / 21.f * height;
        float w = 20.f / 27.f * width;
        float h = 20.f / 21.f * height;
        float reduceFactor = 2.f / 27.f * width;

        Rectangle<float> rect {x, y, w, h};
        
        // Fill gradient
        auto transform = key.getTransformToScaleToFit(rect, true, Justification::centred);
        if (cgs.state.splitPoint.first && midiNoteNumber > cgs.state.splitPoint.second)
        {
            ColourGradient grad;
            grad = ColourGradient::horizontal(Colour(237, 142, 142), x, Colour(169, 90, 90), x + w);
            grad.addColour(0.5, Colour(201, 106, 106));
            g.setGradientFill(grad);
        }
        else
        {
            ColourGradient grad;
            grad = ColourGradient::horizontal(Colour(251, 230, 123), x, Colour(212, 160, 65), x + w);
            grad.addColour(0.5, Colour(247, 209, 78));
            g.setGradientFill(grad);
        }
        g.fillPath(key, transform);
        
        // Inner fill
        if (isDown)
            g.setColour(Colour(0, 0, 0).withAlpha(0.56f));
        else
            g.setColour(Colour(0, 0, 0).withAlpha(0.1f));
        transform = innerKey.getTransformToScaleToFit(rect.reduced(reduceFactor), true, Justification::centred);
        g.fillPath(innerKey, transform);
    }

    constexpr static float figmaWidth = 954.f;
    constexpr static float figmaHeight = 42.f;

    CommonGUIState& cgs;
private:
    Path key = Drawable::parseSVGPath("M2.82165 15.4197C1.24214 13.8402 0.452387 13.0504 0.170569 12.1344C-0.0568562 11.3951 -0.0568563 10.6046 0.170569 9.86531C0.452387 8.94925 1.24214 8.15949 2.82166 6.57998L6.34658 3.05505C7.92609 1.47554 8.71585 0.685786 9.63191 0.403967C10.3712 0.176542 11.1617 0.176542 11.901 0.403967C12.817 0.685785 13.6068 1.47554 15.1863 3.05505L18.7112 6.57998C20.2907 8.15949 21.0805 8.94925 21.3623 9.86531C21.5897 10.6046 21.5897 11.3951 21.3623 12.1344C21.0805 13.0504 20.2907 13.8402 18.7112 15.4197L15.1863 18.9446C13.6068 20.5241 12.817 21.3139 11.901 21.5957C11.1617 21.8231 10.3712 21.8231 9.63191 21.5957C8.71585 21.3139 7.92609 20.5241 6.34658 18.9446L2.82165 15.4197Z M3.22206 13.9463C2.16906 12.8932 1.64255 12.3667 1.45467 11.756C1.30306 11.2632 1.30306 10.7362 1.45467 10.2433C1.64255 9.63261 2.16906 9.10611 3.22207 8.0531L7.82067 3.4545C8.87368 2.40149 9.40018 1.87499 10.0109 1.68711C10.5037 1.53549 11.0308 1.53549 11.5236 1.68711C12.1343 1.87499 12.6608 2.40149 13.7138 3.4545L18.3124 8.0531C19.3654 9.10611 19.8919 9.63261 20.0798 10.2433C20.2314 10.7362 20.2314 11.2632 20.0798 11.756C19.8919 12.3667 19.3654 12.8932 18.3124 13.9463L13.7138 18.5449C12.6608 19.5979 12.1343 20.1244 11.5236 20.3122C11.0308 20.4639 10.5037 20.4639 10.0109 20.3122C9.40018 20.1244 8.87368 19.5979 7.82067 18.5449L3.22206 13.9463Z");
    Path innerKey = Drawable::parseSVGPath("M2.82056 13.3104C1.76755 12.2573 1.24104 11.7308 1.05317 11.1201C0.901549 10.6273 0.901549 10.1003 1.05317 9.60743C1.24104 8.99672 1.76755 8.47021 2.82056 7.41721L7.41916 2.8186C8.47217 1.7656 8.99867 1.23909 9.60938 1.05121C10.1022 0.899596 10.6292 0.899596 11.1221 1.05121C11.7328 1.23909 12.2593 1.7656 13.3123 2.8186L17.9109 7.41721C18.9639 8.47021 19.4904 8.99672 19.6783 9.60743C19.8299 10.1003 19.8299 10.6273 19.6783 11.1201C19.4904 11.7308 18.9639 12.2573 17.9109 13.3104L13.3123 17.909C12.2593 18.962 11.7328 19.4885 11.1221 19.6763C10.6292 19.828 10.1022 19.828 9.60938 19.6763C8.99867 19.4885 8.47217 18.962 7.41916 17.909L2.82056 13.3104Z");
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CustomMidiKbd)
};
