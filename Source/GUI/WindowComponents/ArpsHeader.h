/*
  ==============================================================================

    ArpsHeader.h
    Created: 9 Oct 2024 7:59:56am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================

#if !JucePlugin_IsMidiEffect
class MasterVolMeter : public Component, public Timer
{
public:
    MasterVolMeter(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
        startTimerHz(12);
    }
    
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();
        
        auto transform = meter.getTransformToScaleToFit(bounds, false);
        g.setColour(Colour(194, 194, 194).withAlpha(0.6f));
        g.fillPath(meter, transform);
        
        auto xLeft = jmap(cgs.state.rmsLeft.getCurrentValue(), -60.f, 6.f, 0.f, cW);
        auto xRight = jmap(cgs.state.rmsRight.getCurrentValue(), -60.f, 6.f, 0.f, cW);
        
        ColourGradient gradient;
        gradient = ColourGradient::horizontal(Colours::green, 0.f, Colours::red, cW);
        gradient.addColour(0.5, Colours::yellow);
        g.setGradientFill(gradient);
        
        g.saveState();
        Rectangle<int> rectExclude {0, 0, int(xLeft), int(cH / 2)};
        g.reduceClipRegion(rectExclude);
        g.fillPath(meter, transform);
        
        g.restoreState();
        rectExclude = {0, int(cH / 2), int(xRight), int(cH)};
        g.reduceClipRegion(rectExclude);
        g.fillPath(meter, transform);
    }
    
    void timerCallback() override
    {
        repaint();
    }
    
    constexpr static float figmaWidth = 97.f;
    constexpr static float figmaHeight = 7.f;
    
    CommonGUIState& cgs;
    Path meter = Drawable::parseSVGPath("M3 1.5C3 2.32843 2.32843 3 1.5 3C0.671573 3 0 2.32843 0 1.5C0 0.671573 0.671573 0 1.5 0C2.32843 0 3 0.671573 3 1.5Z M3 5.5C3 6.32843 2.32843 7 1.5 7C0.671573 7 0 6.32843 0 5.5C0 4.67157 0.671573 4 1.5 4C2.32843 4 3 4.67157 3 5.5Z M7 1.5C7 2.32843 6.32843 3 5.5 3C4.67157 3 4 2.32843 4 1.5C4 0.671573 4.67157 0 5.5 0C6.32843 0 7 0.671573 7 1.5Z M7 5.5C7 6.32843 6.32843 7 5.5 7C4.67157 7 4 6.32843 4 5.5C4 4.67157 4.67157 4 5.5 4C6.32843 4 7 4.67157 7 5.5Z M11 1.5C11 2.32843 10.3284 3 9.5 3C8.67157 3 8 2.32843 8 1.5C8 0.671573 8.67157 0 9.5 0C10.3284 0 11 0.671573 11 1.5Z M11 5.5C11 6.32843 10.3284 7 9.5 7C8.67157 7 8 6.32843 8 5.5C8 4.67157 8.67157 4 9.5 4C10.3284 4 11 4.67157 11 5.5Z M15 1.5C15 2.32843 14.3284 3 13.5 3C12.6716 3 12 2.32843 12 1.5C12 0.671573 12.6716 0 13.5 0C14.3284 0 15 0.671573 15 1.5Z M15 5.5C15 6.32843 14.3284 7 13.5 7C12.6716 7 12 6.32843 12 5.5C12 4.67157 12.6716 4 13.5 4C14.3284 4 15 4.67157 15 5.5Z M19 1.5C19 2.32843 18.3284 3 17.5 3C16.6716 3 16 2.32843 16 1.5C16 0.671573 16.6716 0 17.5 0C18.3284 0 19 0.671573 19 1.5Z M19 5.5C19 6.32843 18.3284 7 17.5 7C16.6716 7 16 6.32843 16 5.5C16 4.67157 16.6716 4 17.5 4C18.3284 4 19 4.67157 19 5.5Z M23 1.5C23 2.32843 22.3284 3 21.5 3C20.6716 3 20 2.32843 20 1.5C20 0.671573 20.6716 0 21.5 0C22.3284 0 23 0.671573 23 1.5Z M23 5.5C23 6.32843 22.3284 7 21.5 7C20.6716 7 20 6.32843 20 5.5C20 4.67157 20.6716 4 21.5 4C22.3284 4 23 4.67157 23 5.5Z M27 1.5C27 2.32843 26.3284 3 25.5 3C24.6716 3 24 2.32843 24 1.5C24 0.671573 24.6716 0 25.5 0C26.3284 0 27 0.671573 27 1.5Z M27 5.5C27 6.32843 26.3284 7 25.5 7C24.6716 7 24 6.32843 24 5.5C24 4.67157 24.6716 4 25.5 4C26.3284 4 27 4.67157 27 5.5Z M31 1.5C31 2.32843 30.3284 3 29.5 3C28.6716 3 28 2.32843 28 1.5C28 0.671573 28.6716 0 29.5 0C30.3284 0 31 0.671573 31 1.5Z M31 5.5C31 6.32843 30.3284 7 29.5 7C28.6716 7 28 6.32843 28 5.5C28 4.67157 28.6716 4 29.5 4C30.3284 4 31 4.67157 31 5.5Z M35 1.5C35 2.32843 34.3284 3 33.5 3C32.6716 3 32 2.32843 32 1.5C32 0.671573 32.6716 0 33.5 0C34.3284 0 35 0.671573 35 1.5Z M35 5.5C35 6.32843 34.3284 7 33.5 7C32.6716 7 32 6.32843 32 5.5C32 4.67157 32.6716 4 33.5 4C34.3284 4 35 4.67157 35 5.5Z M39 1.5C39 2.32843 38.3284 3 37.5 3C36.6716 3 36 2.32843 36 1.5C36 0.671573 36.6716 0 37.5 0C38.3284 0 39 0.671573 39 1.5Z M39 5.5C39 6.32843 38.3284 7 37.5 7C36.6716 7 36 6.32843 36 5.5C36 4.67157 36.6716 4 37.5 4C38.3284 4 39 4.67157 39 5.5Z M43 1.5C43 2.32843 42.3284 3 41.5 3C40.6716 3 40 2.32843 40 1.5C40 0.671573 40.6716 0 41.5 0C42.3284 0 43 0.671573 43 1.5Z M43 5.5C43 6.32843 42.3284 7 41.5 7C40.6716 7 40 6.32843 40 5.5C40 4.67157 40.6716 4 41.5 4C42.3284 4 43 4.67157 43 5.5Z M47 1.5C47 2.32843 46.3284 3 45.5 3C44.6716 3 44 2.32843 44 1.5C44 0.671573 44.6716 0 45.5 0C46.3284 0 47 0.671573 47 1.5Z M47 5.5C47 6.32843 46.3284 7 45.5 7C44.6716 7 44 6.32843 44 5.5C44 4.67157 44.6716 4 45.5 4C46.3284 4 47 4.67157 47 5.5Z M51 1.5C51 2.32843 50.3284 3 49.5 3C48.6716 3 48 2.32843 48 1.5C48 0.671573 48.6716 0 49.5 0C50.3284 0 51 0.671573 51 1.5Z M51 5.5C51 6.32843 50.3284 7 49.5 7C48.6716 7 48 6.32843 48 5.5C48 4.67157 48.6716 4 49.5 4C50.3284 4 51 4.67157 51 5.5Z M55 1.5C55 2.32843 54.3284 3 53.5 3C52.6716 3 52 2.32843 52 1.5C52 0.671573 52.6716 0 53.5 0C54.3284 0 55 0.671573 55 1.5Z M55 5.5C55 6.32843 54.3284 7 53.5 7C52.6716 7 52 6.32843 52 5.5C52 4.67157 52.6716 4 53.5 4C54.3284 4 55 4.67157 55 5.5Z M59 1.5C59 2.32843 58.3284 3 57.5 3C56.6716 3 56 2.32843 56 1.5C56 0.671573 56.6716 0 57.5 0C58.3284 0 59 0.671573 59 1.5Z M59 5.5C59 6.32843 58.3284 7 57.5 7C56.6716 7 56 6.32843 56 5.5C56 4.67157 56.6716 4 57.5 4C58.3284 4 59 4.67157 59 5.5Z M63 1.5C63 2.32843 62.3284 3 61.5 3C60.6716 3 60 2.32843 60 1.5C60 0.671573 60.6716 0 61.5 0C62.3284 0 63 0.671573 63 1.5Z M63 5.5C63 6.32843 62.3284 7 61.5 7C60.6716 7 60 6.32843 60 5.5C60 4.67157 60.6716 4 61.5 4C62.3284 4 63 4.67157 63 5.5Z M67 1.5C67 2.32843 66.3284 3 65.5 3C64.6716 3 64 2.32843 64 1.5C64 0.671573 64.6716 0 65.5 0C66.3284 0 67 0.671573 67 1.5Z M67 5.5C67 6.32843 66.3284 7 65.5 7C64.6716 7 64 6.32843 64 5.5C64 4.67157 64.6716 4 65.5 4C66.3284 4 67 4.67157 67 5.5Z M71 1.5C71 2.32843 70.3284 3 69.5 3C68.6716 3 68 2.32843 68 1.5C68 0.671573 68.6716 0 69.5 0C70.3284 0 71 0.671573 71 1.5Z M71 5.5C71 6.32843 70.3284 7 69.5 7C68.6716 7 68 6.32843 68 5.5C68 4.67157 68.6716 4 69.5 4C70.3284 4 71 4.67157 71 5.5Z M75 1.5C75 2.32843 74.3284 3 73.5 3C72.6716 3 72 2.32843 72 1.5C72 0.671573 72.6716 0 73.5 0C74.3284 0 75 0.671573 75 1.5Z M75 5.5C75 6.32843 74.3284 7 73.5 7C72.6716 7 72 6.32843 72 5.5C72 4.67157 72.6716 4 73.5 4C74.3284 4 75 4.67157 75 5.5Z M79 1.5C79 2.32843 78.3284 3 77.5 3C76.6716 3 76 2.32843 76 1.5C76 0.671573 76.6716 0 77.5 0C78.3284 0 79 0.671573 79 1.5Z M79 5.5C79 6.32843 78.3284 7 77.5 7C76.6716 7 76 6.32843 76 5.5C76 4.67157 76.6716 4 77.5 4C78.3284 4 79 4.67157 79 5.5Z M83 1.5C83 2.32843 82.3284 3 81.5 3C80.6716 3 80 2.32843 80 1.5C80 0.671573 80.6716 0 81.5 0C82.3284 0 83 0.671573 83 1.5Z M83 5.5C83 6.32843 82.3284 7 81.5 7C80.6716 7 80 6.32843 80 5.5C80 4.67157 80.6716 4 81.5 4C82.3284 4 83 4.67157 83 5.5Z M87 1.5C87 2.32843 86.3284 3 85.5 3C84.6716 3 84 2.32843 84 1.5C84 0.671573 84.6716 0 85.5 0C86.3284 0 87 0.671573 87 1.5Z M87 5.5C87 6.32843 86.3284 7 85.5 7C84.6716 7 84 6.32843 84 5.5C84 4.67157 84.6716 4 85.5 4C86.3284 4 87 4.67157 87 5.5Z M91 1.5C91 2.32843 90.3284 3 89.5 3C88.6716 3 88 2.32843 88 1.5C88 0.671573 88.6716 0 89.5 0C90.3284 0 91 0.671573 91 1.5Z M91 5.5C91 6.32843 90.3284 7 89.5 7C88.6716 7 88 6.32843 88 5.5C88 4.67157 88.6716 4 89.5 4C90.3284 4 91 4.67157 91 5.5Z M95 1.5C95 2.32843 94.3284 3 93.5 3C92.6716 3 92 2.32843 92 1.5C92 0.671573 92.6716 0 93.5 0C94.3284 0 95 0.671573 95 1.5Z M95 5.5C95 6.32843 94.3284 7 93.5 7C92.6716 7 92 6.32843 92 5.5C92 4.67157 92.6716 4 93.5 4C94.3284 4 95 4.67157 95 5.5Z");
};

//==============================================================================

class MasterVolume : public Slider
{
public:
    MasterVolume(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , meter(cgs)
    {
        addAndMakeVisible(meter);
        meter.setInterceptsMouseClicks(false, false);
        
        // Slider props
        setSliderStyle(Slider::SliderStyle::LinearHorizontal);
        setRange(-64, 6, 0.1);
        setSliderSnapsToMousePosition(false);
        setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        setDoubleClickReturnValue(true, 0);
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();
        float offset = 4.5f / figmaWidth * cW;
        
        auto sliderPos = jmap(float(getValue()), -64.f, 6.f, 0.f, cW - 2 * offset);

        Path slider = Drawable::parseSVGPath("M2.63398 0.499999C3.01888 -0.166668 3.98113 -0.166667 4.36603 0.5L6.53109 4.25C6.91599 4.91667 6.43486 5.75 5.66506 5.75L1.33493 5.75C0.565135 5.75 0.084011 4.91667 0.468911 4.25L2.63398 0.499999Z");
        
        float y = 9.f / figmaHeight * cH;
        float w = 9.f / figmaWidth * cW;
        float h = 9.f / figmaHeight * cH;
        Rectangle<float> rect{ sliderPos, y, w, h };
        auto transform = slider.getTransformToScaleToFit(rect, false);

        g.setColour(Colour(255, 224, 101));
        g.fillPath(slider, transform);
        
        // Slider Text Value
        if (showVal)
        {
            float x = 38.f / figmaWidth * cW;
            y = 17.f / figmaHeight * cH;
            w = 33.f / figmaWidth * cW;
            h = 13.f / figmaHeight * cH;
            float corner = 3.f / figmaWidth * cW;
            float fontHeight = 12.f / figmaHeight * cH;
            rect = {x, y, w, h};
            g.setColour(Colours::white.withAlpha(0.1f));
            g.fillRoundedRectangle(rect, corner);
            g.setColour(Colour(255, 224, 101));
            g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontHeight));
            g.drawFittedText(String(float(getValue()), 1, false) + " dB", int(x), int(y), int(w), int(h), Justification::centred, 1);
        }
    }
    
    void mouseEnter(const MouseEvent&) override
    {
        showVal = true;
        repaint();
    }
    
    void mouseExit(const MouseEvent&) override
    {
        showVal = false;
        repaint();
    }
    
    void resized() override
    {
        using namespace EA::GUI::Scaling;
        figmaAutoScale(this, meter, 4.5f, 0.f, 97.f, 7.f);
    }
    
    static constexpr float figmaWidth = 106.0f;
    static constexpr float figmaHeight = 30.0f;
private:
    CommonGUIState& cgs;
    MasterVolMeter meter;
    bool showVal = false;
};
#endif

//==============================================================================

class ArpsHeader : public Component
{
public:
    ArpsHeader(CommonGUIState& cgsToUse, std::function<void()> creditsCallbackToUse)
        : cgs(cgsToUse)
        , creditsCallback(std::move(creditsCallbackToUse))
#if !JucePlugin_IsMidiEffect
        , masterVol(cgs)
#endif
    {
#if !JucePlugin_IsMidiEffect
        addAndMakeVisible(masterVol);
        masterVol.setValue(cgs.state.masterVol);
        masterVol.onValueChange = [&] { cgs.state.masterVol = float(masterVol.getValue()); };
#else
        favWindowBounds = { 79.f - 36.f, 0.f, 45.f, 49.f };
        pocBounds = { 125.f - 36.f, 0.f, 40.f, 49.f };
#endif
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto getColorForWindow = [&](int windowIndex) {
            return (cgs.window == windowIndex) ? Colour(255, 224, 101) : Colour(255, 255, 255).withAlpha(0.7f);
            };

        //1. Arps Window Icon
        auto x = 16.f / figmaWidth * cW;
        auto y = 14.f / figmaHeight * cH;
        auto w = 15.7f / figmaWidth * cW;
        auto h = 20.f / figmaHeight * cH;
        auto affineTransformPath = arpsWindowIcon.getTransformToScaleToFit({ x, y, w, h }, true, Justification::centred);
        g.setColour(getColorForWindow(0));
        g.fillPath(arpsWindowIcon, affineTransformPath);

#if !JucePlugin_IsMidiEffect
        //2. Sound Window Icon
        x = 52.f / figmaWidth * cW;
        y = 15.f / figmaHeight * cH;
        w = 18.f / figmaWidth * cW;
        h = 18.f / figmaHeight * cH;
        affineTransformPath = soundsWindowIcon.getTransformToScaleToFit(x, y, w, h, true);
        auto soundsWindowClr = getColorForWindow(1);
        g.setColour(soundsWindowClr);
        g.fillPath(soundsWindowIcon, affineTransformPath);
#endif

        //3. Fav Window Icon
#if JucePlugin_IsMidiEffect
        x = 54.f / figmaWidth * cW;
#else
        x = 91.4f / figmaWidth * cW;
#endif
        y = 14.65f / figmaHeight * cH;
        w = 19.2f / figmaWidth * cW;
        h = 19.2f / figmaHeight * cH;
        affineTransformPath = favsWindowIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.setColour(getColorForWindow(2));
        g.fillPath(favsWindowIcon, affineTransformPath);

        /*
        //4. Poc Window Icon
#if JucePlugin_IsMidiEffect
        x = 89.f / figmaWidth * cW;
#else
        x = 125.f / figmaWidth * cW;
#endif
        y = 14.65f / figmaHeight * cH;
        w = 40.f / figmaWidth * cW;
        h = 19.2f / figmaHeight * cH;
        g.setColour(getColorForWindow(3));
        g.drawFittedText("Poc", int(x), int(y), int(w), int(h), Justification::centred, 1);
        */
        
        
        //5. Settings Window Icon
        x = 956.f / figmaWidth * cW;
        y = 15.f / figmaHeight * cH;
        w = 16.f / figmaWidth * cW;
        h = 18.f / figmaHeight * cH;
        affineTransformPath = settingsIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.setColour(getColorForWindow(4));
        g.fillPath(settingsIcon, affineTransformPath);

        //Separators
        g.setColour(Colour(255, 255, 255).withAlpha(0.11f));

        x = 42.f / figmaWidth * cW;
        y = 12.f / figmaHeight * cH;
        w = 1.2f / figmaWidth * cW;
        h = 24.f / figmaHeight * cH;
        g.fillRect(x, y, w, h);

#if !JucePlugin_IsMidiEffect
        x = 79.f / figmaWidth * cW;
#else
        x = 88.f / figmaWidth * cW;
#endif
        g.fillRect(x, y, w, h);

#if !JucePlugin_IsMidiEffect
        x = 124.f / figmaWidth * cW;
//        g.fillRect(x, y, w, h);
#endif

        //Horizontal bottom line
        x = 0.f / figmaWidth * cW;
        y = 48.f / figmaHeight * cH;
        w = 988.f / figmaWidth * cW;
        h = 1.f / figmaWidth * cW;
        g.fillRect(x, y, w, h);
        
#if !JucePlugin_IsMidiEffect
        //Volume text
        x = 810.f / figmaWidth * cW;
        y = 17.f / figmaHeight * cH;
        w = 23.f / figmaWidth * cW;
        h = 12.f / figmaWidth * cW;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.2f));
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        g.drawFittedText("VOL", int(x), int(y), int(w), int(h), Justification::centredLeft, 1);
#endif
    }

    void resized() override
    {
        using namespace EA::GUI::Scaling;
#if !JucePlugin_IsMidiEffect
        figmaAutoScale(this, masterVol, 837.f, 19.f, 106.f, 30.f);
#endif
    }
    
    void mouseDown(const MouseEvent& m) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        
        auto mousePosition = m.getPosition().toFloat();
        auto IsMouseInsideBounds = [&](Rectangle<float> boundsToCheck) {
            auto x = boundsToCheck.getX() / figmaWidth * cW;
            auto y = boundsToCheck.getY() / figmaHeight * cH;
            auto w = boundsToCheck.getWidth() / figmaWidth * cW;
            auto h = boundsToCheck.getHeight() / figmaHeight * cH;

            if (Rectangle<float>{x, y, w, h}.contains(mousePosition))
                return true;
            return false;
            };

        if (IsMouseInsideBounds(creditsWindowBounds))
            creditsCallback();

        else if (IsMouseInsideBounds(arpWindowBounds))
            cgs.window = 0;

#if !JucePlugin_IsMidiEffect
        else if (IsMouseInsideBounds(soundWindowBounds))
            cgs.window = 1;
#endif

        else if (IsMouseInsideBounds(favWindowBounds))
            cgs.window = 2;

        /*else if (IsMouseInsideBounds(pocBounds))
            cgs.window = 3;*/

        else if (IsMouseInsideBounds(settingsWindowBounds))
            cgs.window = (cgs.window != 4) ? 4 : 0;
        
        repaint();
    }
    
    constexpr static float figmaWidth = 988.f;
    constexpr static float figmaHeight = 49.f;
private:
    CommonGUIState& cgs;
    std::function<void()> creditsCallback;

#if !JucePlugin_IsMidiEffect
    MasterVolume masterVol;
#endif

    Path arpsWindowIcon = Drawable::parseSVGPath("M4.24264 0L8.48528 4.24264L4.24264 8.48528L0 4.24264L4.24264 0Z M4.24264 11L7.07107 13.8284L4.24264 16.6569L1.41421 13.8284L4.24264 11Z M12.2427 13L15.7782 16.5355L12.2427 20.0711L8.70714 16.5355L12.2427 13Z M12.2427 5L15.0711 7.82843L12.2427 10.6569L9.41425 7.82843L12.2427 5Z");
    Path soundsWindowIcon = Drawable::parseSVGPath("M16 0H2C0.9 0 0 0.9 0 2V16C0 17.1 0.9 18 2 18H16C17.1 18 18 17.1 18 16V2C18 0.9 17.1 0 16 0ZM11 11.5H11.25V16H6.75V11.5H7C7.55 11.5 8 11.05 8 10.5V2H10V10.5C10 11.05 10.45 11.5 11 11.5ZM2 2H4V10.5C4 11.05 4.45 11.5 5 11.5H5.25V16H2V2ZM16 16H12.75V11.5H13C13.55 11.5 14 11.05 14 10.5V2H16V16Z");
    Path favsWindowIcon = Drawable::parseSVGPath("M6.11224 2.45005C4.57864 2.45005 3.27424 3.00085 2.35984 4.00525C1.45384 4.99885 1.00024 6.35965 1.00024 7.86565C1.00024 10.4817 2.33224 12.5661 4.02424 14.1873C5.70904 15.8013 7.82824 17.0289 9.58264 17.9469C9.71085 18.0141 9.85338 18.0494 9.99815 18.0499C10.1429 18.0503 10.2857 18.0158 10.4142 17.9493C12.1698 17.0409 14.2878 15.8037 15.9738 14.1813C17.6658 12.5553 19.0002 10.4637 19.0002 7.86565C19.0002 6.35365 18.5442 4.99405 17.637 4.00045C16.7214 2.99845 15.417 2.44885 13.8882 2.44885C12.597 2.44885 11.529 2.92765 10.7166 3.83005C10.439 4.14276 10.1986 4.48666 10.0002 4.85485C9.80193 4.48666 9.56152 4.14276 9.28384 3.83005C8.47144 2.92765 7.40344 2.45005 6.11224 2.45005Z");
    Path settingsIcon = Drawable::parseSVGPath("M8 0L16 4.5V13.5L8 18L0 13.5V4.5L8 0ZM8 1.89082L1.68421 5.44336V12.5566L8 16.1092L14.3158 12.5566V5.44336L8 1.89082ZM8 12.2727C7.10664 12.2727 6.24987 11.9279 5.61817 11.3142C4.98646 10.7004 4.63158 9.86798 4.63158 9C4.63158 8.13202 4.98646 7.29959 5.61817 6.68583C6.24987 6.07208 7.10664 5.72727 8 5.72727C8.89336 5.72727 9.75013 6.07208 10.3818 6.68583C11.0135 7.29959 11.3684 8.13202 11.3684 9C11.3684 9.86798 11.0135 10.7004 10.3818 11.3142C9.75013 11.9279 8.89336 12.2727 8 12.2727ZM8 10.6364C8.44668 10.6364 8.87507 10.464 9.19092 10.1571C9.50677 9.85021 9.68421 9.43399 9.68421 9C9.68421 8.56601 9.50677 8.14979 9.19092 7.84292C8.87507 7.53604 8.44668 7.36364 8 7.36364C7.55332 7.36364 7.12493 7.53604 6.80908 7.84292C6.49323 8.14979 6.31579 8.56601 6.31579 9C6.31579 9.43399 6.49323 9.85021 6.80908 10.1571C7.12493 10.464 7.55332 10.6364 8 10.6364Z");

    Rectangle<float> arpWindowBounds = { 0.f, 0.f, 42.f, 49.f };
    Rectangle<float> soundWindowBounds = { 42.f, 0.f, 37.f, 49.f };
    Rectangle<float> favWindowBounds = { 79.f, 0.f, 46.f, 49.f };
    Rectangle<float> pocBounds = { 125.f, 0.f, 40.f, 49.f };
    Rectangle<float> creditsWindowBounds = { 400.f, 0.f, 187.f, 49.f };
    Rectangle<float> settingsWindowBounds = { 950.f, 0.f, 28.f, 49.f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ArpsHeader)
};
