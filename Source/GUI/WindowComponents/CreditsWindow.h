/*
  ==============================================================================

    CreditsWindow.h
    Created: 20 Jul 2023 7:57:52pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "../../Shared/PluginFonts.h"
#include "../../UserManagement/Security/Registration.h"

class CredCloseButton : public Component
{
public:
    CredCloseButton(CommonGUIState& cgsToUse, std::function<void()> funcToUse)
        : cgs(cgsToUse)
        , createPluginWindow(funcToUse)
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
    void mouseDown(const MouseEvent&) override { createPluginWindow(); }

    CommonGUIState& cgs;

    constexpr static float figmaWidth = 70.f;
    constexpr static float figmaHeight = 20.f;
private:
    Path closeIcon = juce::Drawable::parseSVGPath(EASY_OBFUS("M10.5 3.5L3.5 10.5M3.5 3.5L10.5 10.5"));
    bool hovering = false;

    EA::CallbackFunc createPluginWindow { [] {} };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CredCloseButton)
};

class CreditsWindow : public Component
{
public:
    explicit CreditsWindow(CommonGUIState& cgsToUse, Registration& regToUse, std::function<void()> logOutFunc, std::function<void()> createPluginWindowCb);
    void resized() override;
    void paintOverChildren(Graphics& g)override;
    void mouseDown(const MouseEvent&) override;
    void openManual();
    void contactSupport();

    constexpr static float figmaWidth = 1000.f;
    constexpr static float figmaHeight = 756.f;

private:
    CommonGUIState& cgs;
    Registration& reg;

    PI::InstantImage bgImg, creditsImg;
    
    PI::InstantImage piLogo;

    PI::LockedLabel version;
    CredCloseButton closeButton;

    PI::LambdaLinkLabel logOut;

    PI::LambdaLinkLabel manual;
    PI::LockedLabel slash1;
    PI::HyperlinkLabel learn;
    PI::LockedLabel slash2;
    PI::LambdaLinkLabel support;
    
    EA::CallbackFunc createPluginWindow { [] {} };
};

