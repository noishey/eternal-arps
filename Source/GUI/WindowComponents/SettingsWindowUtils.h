/*
  ==============================================================================

    SettingsWindowUtils.h
    Created: 5 Nov 2024 2:25:41pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================

class TransportControlMenu : public juce::ComboBox
{
public:
    TransportControlMenu()
    {
    }
    
    void paint(Graphics& g)
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f;
        float y = 0.f;
        float w = 99.f / figmaWidth * cW;
        float h = 16.f / figmaHeight * cH;
        float corner = 6.f / figmaWidth * cW;
        
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h));
        x = 18.f;
        y = 3.f;
        w = 60.f / figmaWidth * cW;
        h = 10.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255));
        g.drawFittedText(getText(), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }
    
    constexpr static float figmaWidth = 99.f;
    constexpr static float figmaHeight = 18.f;
private:
};

//=====================================================================================================//

class CCControlSel : public juce::ComboBox
{
public:
    CCControlSel(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
        comboDef();
        onChange = [&]{ cgs.state.modCCAssign = getSelectedItemIndex(); };
    }
    
    void comboDef()
    {
        clear();
        addItemList({"OFF", "VARIATIONS", "NOTE COUNT", "START"}, 1);
        setSelectedItemIndex(cgs.state.modCCAssign);
    }

    void paint (juce::Graphics& g) override
    {
        auto currWidth = getLocalBounds().toFloat().getWidth();
        auto currHeight = getLocalBounds().toFloat().getHeight();
        auto corner = 6.f / figmaWidth * currWidth;

        g.setColour(Colours::white.withAlpha(0.06f));
        g.fillRoundedRectangle(getLocalBounds().toFloat(), corner);
        
        g.setColour(Colours::white);
        float x = 10.f / figmaWidth * currWidth;
        float y = 2.f / figmaHeight * currHeight;
        float w = 80.f / figmaWidth * currWidth;
        float h = 14.f / figmaHeight * currHeight;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h));
        g.drawFittedText(getText(), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }

    constexpr static float figmaWidth = 99.f;
    constexpr static float figmaHeight = 18.f;
    
    CommonGUIState& cgs;
private:
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CCControlSel)
};

//=====================================================================================================//

class DefaultVelocitySlider : public juce::Slider
{
public:
    DefaultVelocitySlider()
    {
        setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        setLookAndFeel(nullptr);
    }
    
    void paint(Graphics& g) override
    {
        auto cW = getLocalBounds().toFloat().getWidth();
        auto cH = getLocalBounds().toFloat().getHeight();
        
        float corner = 6.f / figmaWidth * cW;
        g.setColour(Colours::white.withAlpha(0.06f));
        g.fillRoundedRectangle(getLocalBounds().toFloat(), corner);
        float x = 30.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 34.f / figmaWidth * cW;
        float h = 16.f / figmaHeight * cH;
        String sliderValue = String(static_cast<int>(getValue()));
        g.setColour(Colour(255, 255, 255));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h));
        g.drawFittedText(sliderValue, (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }

    void mouseDown(const MouseEvent& me) override
    {
        setMouseCursor(MouseCursor::UpDownResizeCursor);
        Slider::mouseDown(me);
    }

    void mouseUp(const MouseEvent& me) override
    {
        setMouseCursor(MouseCursor::NormalCursor);
        Slider::mouseUp(me);
    }

    constexpr static float figmaWidth = 99.f;
    constexpr static float figmaHeight = 18.f;
private:
    
};

//=====================================================================================================//

class SettingsCloseButton : public Component
{
public:
    SettingsCloseButton(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
        setRepaintsOnMouseActivity(true);
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();

        //bg fill
        (hovering)
            ? g.setColour(Colours::white.withAlpha(0.12f))
            : g.setColour(Colours::white.withAlpha(0.09f));

        g.fillRoundedRectangle(bounds, (cH / 2.f));

        //close text
        float x = 4.f / figmaWidth * cW;
        float y = 0.f;
        float w = 43.f / figmaWidth * cW;
        float h = cH;

        (hovering)
            ? g.setColour(Colours::white)
            : g.setColour(Colours::white.withAlpha(0.6f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(13.f / figmaHeight * cH));
        g.drawFittedText("CLOSE", int(x), int(y), int(w), int(h), Justification::centred, 1);

        //close icon
        (hovering)
            ? g.setColour(Colour(243, 82, 82))
            : g.setColour(Colour(243, 82, 82).withAlpha(0.6f));

        x = 52.f / figmaWidth * cW;
        y = 5.5f / figmaHeight * cH;
        w = 9.5f / figmaWidth * cW;
        h = 9.5f / figmaHeight * cH;
        auto affineTransformPath = closeIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.strokePath(closeIcon, PathStrokeType(1.5f), affineTransformPath);
    }

    void mouseEnter(const MouseEvent&) override { hovering = true; }
    void mouseExit(const MouseEvent&) override { hovering = false; }
    void mouseDown(const MouseEvent&) override { cgs.window = 0; }

    CommonGUIState& cgs;

    constexpr static float figmaWidth = 70.f;
    constexpr static float figmaHeight = 20.f;
private:
    Path closeIcon = juce::Drawable::parseSVGPath(EASY_OBFUS("M10.5 3.5L3.5 10.5M3.5 3.5L10.5 10.5"));
    bool hovering = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SettingsCloseButton)
};
