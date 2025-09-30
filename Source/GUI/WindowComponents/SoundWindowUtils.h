/*
  ==============================================================================

    SoundWindowUtils.h
    Created: 10 Oct 2024 12:04:31pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
class MuteButton : public juce::Component
{
public:
    MuteButton(CommonGUIState& cgsToUse, int idxToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
    {
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();
        float corner = 5.f / figmaWidth * currWidth;
        float inCorner = 4.f / figmaWidth * currWidth;
        float reduceFactor = 1.f / figmaWidth * currWidth;
        float inReduceFactor = 1.5f / figmaWidth * currWidth;
        float thickness = 1.f / figmaWidth * currWidth;
        
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRoundedRectangle(bounds.reduced(reduceFactor), corner, thickness);
        
        if (idx == 0)
            (cgs.state.muteSound[idx]) ? g.setColour(Colour(243, 209, 82).withAlpha(0.3f)) : g.setColour(Colour(243, 209, 82).withAlpha(0.09f));
        else
            (cgs.state.muteSound[idx]) ? g.setColour(Colour(243, 82, 82).withAlpha(0.3f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.09f));
        g.fillRoundedRectangle(bounds.reduced(inReduceFactor), inCorner);
        
        if (cgs.state.muteSound[idx])
            (idx == 0) ? g.setColour(Colour(251, 230, 123)) : g.setColour(Colour(243, 82, 82));
        else
            g.setColour(Colour(255, 255, 255).withAlpha(0.84f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(currHeight / 2.f));
        g.drawFittedText("M", getLocalBounds(), Justification::centred, 1);
    }

    void mouseDown(const MouseEvent&) override
    {
        if (!isEnabled())
            return;
        cgs.state.muteSound[idx] = !cgs.state.muteSound[idx];
        repaint();
    }

    constexpr static float figmaWidth = 30.f;
    constexpr static float figmaHeight = 30.f;

    CommonGUIState& cgs;
    int idx;
private:

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MuteButton)
};

//==============================================================================
//==============================================================================

class VolumeSlider : public juce::Slider
{
public:
    VolumeSlider(CommonGUIState& cgsToUse, int idxToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
    {
        setSliderStyle(Slider::SliderStyle::LinearHorizontal);
        setDoubleClickReturnValue(true, 0);
        setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        setRange({ -12, 12 }, 0.1);
        setValue(cgs.state.volumeIndB[idx]);
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();
        float corner = 2.f / figmaWidth * currWidth;
        float reduceFactor = 1.f / figmaWidth * currWidth;
        float inReduceFactor = 1.5f / figmaWidth * currWidth;
        float thickness = 1.f / figmaWidth * currWidth;
        float val = float(getValue());
        sliderPos = jmap(float(getValue()), -12.f, 12.f, 0.f, currWidth - 23.f / figmaWidth * currWidth);
        
        // Bg
        float x = 0.f;
        float y = 24.5f / figmaHeight * currHeight;
        float w = 72.f / figmaWidth * currWidth;
        float h = 6.f / figmaHeight * currHeight;
        Rectangle<float> rect {x, y, w, h};
        (idx == 0) ? g.setColour(Colour(243, 209, 82).withAlpha(0.3f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.3f));
        g.fillRoundedRectangle(rect, corner);

        // Fill Bg
        (idx == 0) ? g.setColour(Colour(243, 209, 82).withAlpha(0.84f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.84f));
        if (val >= 0.1f)
        {
            x = 36.f / figmaWidth * currWidth;
            w = sliderPos - (28.f / figmaWidth * currWidth);
            rect = {x, y, w, h};
            g.fillRect(rect);
        }
        else if (val <= 0.f)
        {
            x = sliderPos + (8.f / figmaWidth * currWidth);
            w = (28.f / figmaWidth * currWidth) - sliderPos;
            rect = {x, y, w, h};
            g.fillRect(rect);
        }
        
        // Slider thumb
        x = sliderPos;
        y = 20.f / figmaHeight * currHeight;
        w = 16.f / figmaWidth * currWidth;
        h = 16.f / figmaHeight * currHeight;
        rect = {x, y, w, h};
        thickness = 0.64f / figmaWidth * currWidth;
        (idx == 0) ? g.setColour(Colour(248, 178, 22)) : g.setColour(Colour(143, 45, 45));
        g.drawEllipse(rect.reduced(reduceFactor), thickness);
        
        (idx == 0) ? g.setColour(Colour(255, 210, 52)) : g.setColour(Colour(243, 82, 82));
        g.fillEllipse(rect.reduced(inReduceFactor));
        
        x = sliderPos + (2.67f / figmaWidth * currWidth);
        y = 22.67f / figmaHeight * currHeight;
        w = 10.67f / figmaWidth * currWidth;
        h = 10.67f / figmaHeight * currHeight;
        rect = {x, y, w, h};
        (idx == 0)
            ? ((clicked) ? g.setColour(Colour(0, 0, 0).withAlpha(0.6f)) : g.setColour(Colour(0, 0, 0).withAlpha(0.16f)))
            : ((clicked) ? g.setColour(Colour(0, 0, 0).withAlpha(0.6f)) : g.setColour(Colour(0, 0, 0).withAlpha(0.3f)));
        g.fillEllipse(rect);
        
        // Slider Text Value
        if (showVal)
        {
            x = 20.f / figmaWidth * currWidth;
            y = 38.f / figmaHeight * currHeight;
            w = 33.f / figmaWidth * currWidth;
            h = 15.f / figmaHeight * currHeight;
            corner = 3.f / figmaWidth * currWidth;
            float fontHeight = 13.f / figmaHeight * currHeight;
            rect = {x, y, w, h};
            g.setColour(Colours::white.withAlpha(0.8f));
            g.fillRoundedRectangle(rect, corner);
            g.setColour(Colours::black);
            g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontHeight));
            g.drawFittedText(String(float(getValue()), 1, false) + " dB", int(x), int(y), int(w), int(h), Justification::centred, 1);
        }
    }
    
    void mouseEnter(const MouseEvent&) override
    {
        if (!isEnabled())
            return;
        showVal = true;
        repaint();
    }
    
    void mouseExit(const MouseEvent&) override
    {
        if (!isEnabled())
            return;
        showVal = false;
        repaint();
    }
    
    void mouseDown(const MouseEvent& me) override
    {
        if (!isEnabled())
            return;
        clicked = true;
        Slider::mouseDown(me);
    }
    
    void mouseUp(const MouseEvent& me) override
    {
        if (!isEnabled())
            return;
        clicked = false;
        Slider::mouseDown(me);
    }

    constexpr static float figmaWidth = 80.f;
    constexpr static float figmaHeight = 55.f;

private:
    CommonGUIState& cgs;
    int idx;
    float sliderPos = 0.f;
    bool clicked = false;
    bool showVal = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VolumeSlider)
};

//==============================================================================
//==============================================================================

class EngineKnobs : public juce::Slider
{
public:
    EngineKnobs(CommonGUIState& cgsToUse, int idxToUse, String typeToUse, double startToUse, double endToUse, double incrementToUse, double resetValToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
        , type(typeToUse)
        , start(startToUse)
        , end(endToUse)
        , increment(incrementToUse)
        , resetVal(resetValToUse)
        , reverbToggleListener(cgs.repaintReverbKnob, [&] { if (type.contains("reverb")) repaint(); }, false)
    {
        setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);
        setMouseDragSensitivity(200);
        setSliderSnapsToMousePosition(false);
        setVelocityModeParameters(10.0, 1);
        setRange(start, end, increment);
        setDoubleClickReturnValue(true, resetVal);
        setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        
        setValueFromState();
    }
    
    void setValueFromState()
    {
        if (type == "pan1")
            setValue(cgs.state.pan[0]);
        else if (type == "pan2")
            setValue(cgs.state.pan[1]);
        else if (type == "reverb1")
            setValue(cgs.state.reverbSend[0]);
        else if (type == "reverb2")
            setValue(cgs.state.reverbSend[1]);
        valueChanged();
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();
        float thickness = 1.f / figmaWidth * currWidth;
        
        // Inner circle
        float x = 5.f / figmaWidth * currWidth;
        float y = 5.f / figmaHeight * currHeight;
        float w = 26.f / figmaWidth * currWidth;
        float h = 26.f / figmaHeight * currHeight;
        
        Colour colour;
        (idx == 0)
            ? ((beingChanged) ? colour = Colour(243, 209, 82).withAlpha(1.f) : colour = Colour(243, 209, 82).withAlpha(0.72f))
            : ((beingChanged) ? colour = Colour(243, 82, 82).withAlpha(1.f) : colour = Colour(243, 82, 82).withAlpha(0.72f));
        if (type.contains("reverb") && !cgs.state.reverbToggle[idx]) colour = colour.withAlpha(0.2f);
        
        g.setColour(colour);
        g.drawEllipse(x, y, w, h, thickness);
        
        // Outer arc
        float dia = 36.f / figmaWidth * currWidth;
        float thick = 0.9f;
        float startAngle;
        
        if (type.contains("pan"))
            startAngle = 6.283185f;
        else
            startAngle = 3.92699f;
        
        float endAngle = 8.63938f;
        Path arc;
        (idx == 0) ? colour = Colour(243, 209, 82).withAlpha(0.3f) : colour = Colour(243, 82, 82).withAlpha(0.3f);
        if (type.contains("reverb") && !cgs.state.reverbToggle[idx]) colour = colour.withAlpha(0.2f);
        
        g.setColour(colour);
        arc.addPieSegment(0.f, 0.f, dia, dia, 3.92699f, endAngle, thick);
        g.fillPath(arc);
        
        // Fill outer arc
        float angle = startAngle + (float)(valueInPercentage / 100.f) * (endAngle - startAngle);
        arc.clear();
        (idx == 0)
            ? ((beingChanged) ? colour = Colour(243, 209, 82).withAlpha(1.f) : colour = Colour(243, 209, 82).withAlpha(0.72f))
            : ((beingChanged) ? colour = Colour(243, 82, 82).withAlpha(1.f) : colour = Colour(243, 82, 82).withAlpha(0.72f));
        if (type.contains("reverb") && !cgs.state.reverbToggle[idx]) colour = colour.withAlpha(0.2f);
        
        g.setColour(colour);
        arc.addPieSegment(0.f, 0.f, dia, dia, startAngle, angle, thick);
        g.fillPath(arc);
        
        // Value ball
        float rad = 3.f / figmaWidth * currWidth;
        float pivotX = 18.f / figmaWidth * currWidth;
        float pivotY = 18.f / figmaHeight * currHeight;
        x = 16.5f / figmaWidth * currWidth;
        y = 8.f / figmaHeight * currHeight;
        arc.clear();
        arc.addEllipse(0.f, 0.f, rad, rad);
        auto transform = arc.getTransformToScaleToFit(x, y, rad, rad, true);
        transform = transform.rotated(angle, pivotX, pivotY);
        g.fillPath(arc, transform);
        
        // Value Text
        x = 0.f / figmaWidth * currWidth;
        y = 38.f / figmaHeight * currHeight;
        w = 36.f / figmaWidth * currWidth;
        h = 12.f / figmaHeight * currHeight;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h));
        colour = Colour(255, 255, 255).withAlpha(0.84f);
        if (type.contains("reverb") && !cgs.state.reverbToggle[idx]) colour = colour.withAlpha(0.2f);
        g.setColour(colour);
        g.drawFittedText(getValueString(), int(x), int(y), int(w), int(h), Justification::centred, 1);
    }
    
    void valueChanged() override
    {
        double val = getValue();

        if (type.contains("pan"))
            valueInPercentage = 2 * ((val * 100.f) / (end - start));
        else if (type.contains("reverb"))
            valueInPercentage = jmap(float(val), -64.f, 6.f, 0.f, 100.f);
        else
            valueInPercentage = (val * 100.f) / (end - start);
    }
    
    String getValueString()
    {
        String valString = "";
        if (type.contains("pan"))
        {
            int val = int(getValue());
            if (val > 0) valString = String(val) + "R";
            else if (val < 0) valString = String(abs(val)) + "L";
            else valString = String(val);
        }
        if (type.contains("reverb"))
        {
            double val = -64;
            if (exactlyEqual(getValue(), val))
                valString = "-inf";
            else
                valString = String(float(getValue()), 1, false);
        }
            
        return valString;
    }

    void mouseDown(const MouseEvent& me) override
    {
        if (!isEnabled())
            return;
        beingChanged = true;
        Slider::mouseDown(me);
    }

    void mouseUp(const MouseEvent& me) override
    {
        if (!isEnabled())
            return;
        beingChanged = false;
        Slider::mouseUp(me);
    }

    void mouseWheelMove (const MouseEvent& e, const MouseWheelDetails& wheel) override
    {
        if (!isEnabled())
            return;
        beingChanged = true;
        Slider::mouseWheelMove(e, wheel);
    }

    void mouseExit(const MouseEvent& me) override
    {
        if (!isEnabled())
            return;
        beingChanged = false;
        Slider::mouseExit(me);
    }

    constexpr static float figmaWidth = 36.f;
    constexpr static float figmaHeight = 49.f;

    CommonGUIState& cgs;
    int idx;
    bool beingChanged = false;
    String type = "";
    double start, end, increment, resetVal, valueInPercentage;
private:
    EA::ValueListener<int> reverbToggleListener;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EngineKnobs)
};

//==============================================================================
//==============================================================================

class CloseButton : public Component
{
public:
    CloseButton(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
    }

    void paint(Graphics& g) override
    {
        float cW = getLocalBounds().toFloat().getWidth();
        float cH = getLocalBounds().toFloat().getHeight();
        float reduceFactor = 1.f / figmaWidth * cW;
        float corner = 12.f / figmaWidth * cW;
        
        g.setColour(Colour(255, 255, 255).withAlpha(0.09f));
        g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(reduceFactor), corner);

        (clicking) ? g.setColour(Colour(243, 82, 82)) : g.setColour(Colour(243, 82, 82).withAlpha(0.6f));
        float x = 52.f / figmaWidth * cW;
        float y = 6.f / figmaHeight * cH;
        float w = 10.29f / figmaWidth * cW;
        float h = 10.29f / figmaHeight * cH;
        auto affineTransformPath = closeIcon.getTransformToScaleToFit(x, y, w, h, false);
        g.fillPath(closeIcon, affineTransformPath);
        
        x = 8.f / figmaWidth * cW;
        y = 7.f / figmaHeight * cH;
        w = 39.f / figmaWidth * cW;
        h = 9.f / figmaHeight * cH;
        float fontSize = 14.f / figmaHeight * cH;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontSize));
        (clicking) ? g.setColour(Colour(255, 255, 255)) : g.setColour(Colour(255, 255, 255).withAlpha(0.4f));
        g.drawFittedText("CLOSE", int(x), int(y), int(w), int(h), Justification::centred, 1);
    }
    
    void mouseDown(const MouseEvent&) override { clicking = true; repaint(); }
    void mouseUp(const MouseEvent&) override { clicking = false; cgs.window = 0; }

    CommonGUIState& cgs;

    constexpr static float figmaWidth = 70.f;
    constexpr static float figmaHeight = 22.f;
private:
    Path closeIcon = juce::Drawable::parseSVGPath(EASY_OBFUS("M7.07244 6.00028L11.1426 10.0705V11.1431H10.07L5.99979 7.07293L1.92959 11.1431H0.856934V10.0705L4.92714 6.00028L0.856934 1.93007V0.857422H1.92959L5.99979 4.92763L10.07 0.857422H11.1426V1.93007L7.07244 6.00028Z"));
    bool clicking = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CloseButton)
};

//==============================================================================
//==============================================================================
class CustomVelLimitSlider : public Slider
{
public:
    CustomVelLimitSlider(CommonGUIState& cgsToUse)
     : cgs(cgsToUse)
    {
        setSliderStyle(Slider::SliderStyle::LinearVertical);
        setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        setLookAndFeel(nullptr);
        setSliderSnapsToMousePosition(false);
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f;
        float y = 0.f;
        float w = 27.f / figmaWidth * cW;
        float h = 18.f / figmaHeight * cH;
        float corner = 4.f / figmaWidth * cW;
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.fillRoundedRectangle(x, y, w, h, corner);
    
        x = 0.f / figmaWidth * cW;
        y = 2.f / figmaHeight * cH;
        w = 27.f / figmaWidth * cW;
        h = 14.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText(String(getValue()), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }
    
    void mouseDown(const MouseEvent& me) override
    {
        cgs.isVelLimitHover = false;
        Slider::mouseDown(me);
    }
    
    void mouseEnter(const MouseEvent&) override
    {
        cgs.isVelLimitHover = true;
    }
    
    void mouseExit(const MouseEvent&) override
    {
        cgs.isVelLimitHover = false;
    }

    constexpr static float figmaWidth = 27.f;
    constexpr static float figmaHeight = 18.f;
    
private:
    CommonGUIState& cgs;
};

class VelLimit : public Component
{
public:
    VelLimit(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , velLimitLowSlider(cgs)
        , velLimitUpSlider(cgs)
    {
        setupSliders();
        addAndMakeVisible(velLimitLowSlider);
        addAndMakeVisible(velLimitUpSlider);
    }

    void setupSliders()
    {
        // Initialize the lower limit slider
        if (cgs.fromGUI.velLimitUp > 2)
            velLimitLowSlider.setRange(1, cgs.fromGUI.velLimitUp - 1, 1);
        else
            velLimitLowSlider.setRange(1, 2, 1);
        velLimitLowSlider.setSliderStyle(Slider::LinearVertical);
        velLimitLowSlider.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        velLimitLowSlider.setValue(cgs.fromGUI.velLimitLow);
        velLimitLowSlider.onValueChange = [&]
        {
            int val = (int)velLimitLowSlider.getValue();
            cgs.fromGUI.velLimitLow = val;
            cgs.pushFromGUItoProcessor();
            
            if (val < 126)
                velLimitUpSlider.setRange(val + 1, 127, 1);
            
            repaint();
        };

        if (cgs.fromGUI.velLimitUp < 126)
            velLimitUpSlider.setRange(cgs.fromGUI.velLimitLow + 1, 127, 1);
        else
            velLimitUpSlider.setRange(126, 127, 1);
        velLimitUpSlider.setSliderStyle(Slider::LinearVertical);
        velLimitUpSlider.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        velLimitUpSlider.setValue(cgs.fromGUI.velLimitUp);
        velLimitUpSlider.onValueChange = [&]
        {
            int val = (int)velLimitUpSlider.getValue();
            cgs.fromGUI.velLimitUp = val;
            cgs.pushFromGUItoProcessor();
            
            if (val > 2)
                velLimitLowSlider.setRange(1, val - 1, 1);
            
            repaint();
        };
    }

    void resized() override
    {
        using namespace EA::GUI::Scaling;
        
        figmaAutoScale(this, velLimitLowSlider, 0.f, 0.f, 27.f, 18.f);
        figmaAutoScale(this, velLimitUpSlider, 33.f, 0.f, 27.f, 18.f);
    }
    
    constexpr static float figmaWidth = 60.f;
    constexpr static float figmaHeight = 18.f;
private:
    CommonGUIState& cgs;
    CustomVelLimitSlider velLimitLowSlider, velLimitUpSlider;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VelLimit)
};

//==============================================================================
//==============================================================================

class InstIconComp : public juce::Component
{
public:
    InstIconComp(CommonGUIState& cgsToUse, PI::dsp::Sampler& samplerToUse, int idxToUse)
        : cgs(cgsToUse)
        , sampler(samplerToUse)
        , idx(idxToUse)
        , presetChangeListener(sampler.preset, [&] { setIcon(); resized(); }, false)
    {
        setIcon();
    }
    
    void setIcon()
    {
        if (sampler.preset.containsIgnoreCase("marimba"))
            icon = std::make_unique<PI::InstantImage>("Marimba_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("santoor"))
            icon = std::make_unique<PI::InstantImage>("Santoor_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("guzheng"))
            icon = std::make_unique<PI::InstantImage>("Guzheng_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("panflute"))
            icon = std::make_unique<PI::InstantImage>("PanFlute_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("harp"))
            icon = std::make_unique<PI::InstantImage>("Harp_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("synth"))
            icon = std::make_unique<PI::InstantImage>("Synth_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("musicbox"))
            icon = std::make_unique<PI::InstantImage>("MusicBox_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("handpan"))
            icon = std::make_unique<PI::InstantImage>("HandPan_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("pizzcello"))
            icon = std::make_unique<PI::InstantImage>("PizzCello_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("baraphone"))
            icon = std::make_unique<PI::InstantImage>("Baraphone_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("celesta"))
            icon = std::make_unique<PI::InstantImage>("Celesta_" + String(idx) + ".png");
        else if (sampler.preset.containsIgnoreCase("kalimba"))
            icon = std::make_unique<PI::InstantImage>("Kalimba_" + String(idx) + ".png");
        else
            icon = nullptr;
        
        if (icon != nullptr)
            addAndMakeVisible(*icon);
    }
    
    void resized() override
    {
        using namespace EA::GUI::Scaling;
        
        if (icon != nullptr)
            figmaAutoScale(this, *icon, 0.f, 0.f, 96.f, 48.f);
    }
    
    constexpr static float figmaWidth = 96.f;
    constexpr static float figmaHeight = 48.f;

private:
    CommonGUIState& cgs;
    PI::dsp::Sampler& sampler;
    int idx;
    std::unique_ptr<PI::InstantImage> icon;
    EA::ValueListener<String> presetChangeListener;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InstIconComp)
};

//==============================================================================
//==============================================================================

class ModeSwitch : public juce::Component
{
public:
    ModeSwitch(CommonGUIState& cgsToUse) : cgs(cgsToUse)
    {
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        // Split mode toggle
        float x = 0.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 97.f / figmaWidth * cW;
        float h = 75.f / figmaHeight * cH;
        float corner = 12.f / figmaWidth * cW;
        float line = 1.f / figmaWidth * cW;
        g.setColour(Colour(255, 224, 101).withAlpha(0.06f));
        g.fillRoundedRectangle(x, y, w, h, corner);  //bg rectangle
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRoundedRectangle(x, y, w, h, corner, line);  //bg rectangle
        
        // Toggle switch
        if(cgs.state.splitPoint.first == false)
            y = 5.f / figmaWidth * cW;
        else if(cgs.state.splitPoint.first == true)
            y = 41.f / figmaWidth * cW;
        
        x = 6.f / figmaHeight * cH;
        w = 85.f / figmaWidth * cW;
        h = 30.f / figmaHeight * cH;
        corner = 15.f / figmaWidth * cW;
        g.setColour(Colour(255, 224, 101).withAlpha(0.18f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        // Button texts & icons
        x = 46.5f / figmaWidth * cW;
        y = 12.5f / figmaHeight * cH;
        w = 34.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        g.setFont(Custom::Fonts::jetBrainsLight().withHeight(h).withExtraKerningFactor(0.1f));
        if(cgs.state.splitPoint.first == false)
            g.setColour(Colour(255, 224, 101));
        else if(cgs.state.splitPoint.first == true)
            g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.drawFittedText("arp", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
        x = 24.f / figmaWidth * cW;
        y = 13.f / figmaHeight * cH;
        w = 12.5f / figmaWidth * cW;
        h = 15.5f / figmaHeight * cH;
        auto affineTransformPath = arpsModeIcon.getTransformToScaleToFit({ x, y, w, h }, false, Justification::centred);
        g.fillPath(arpsModeIcon, affineTransformPath);
        
        x = 39.5f / figmaWidth * cW;
        y = 48.5f / figmaHeight * cH;
        w = 42.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        g.setFont(Custom::Fonts::jetBrainsLight().withHeight(h).withExtraKerningFactor(0.1f));
        if(cgs.state.splitPoint.first == false)
            g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        else if(cgs.state.splitPoint.first == true)
            g.setColour(Colour(255, 224, 101));
        g.drawFittedText("split", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
        x = 15.5f / figmaWidth * cW;
        y = 50.f / figmaHeight * cH;
        w = 13.5f / figmaWidth * cW;
        h = 13.5f / figmaHeight * cH;
        affineTransformPath = splitModeIcon.getTransformToScaleToFit(x, y, w, h, false);
        g.fillPath(splitModeIcon, affineTransformPath);
    }
    
    void mouseDown(const MouseEvent& m) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        auto rescaled = [&](Rectangle<float> bound)
            {
                Rectangle<int> rect{ static_cast<int>(bound.getX() / figmaWidth * cW), static_cast<int>(bound.getY() / figmaHeight * cH), static_cast<int>(bound.getWidth() / figmaWidth * cW), static_cast<int>(bound.getHeight() / figmaHeight * cH) };
                return rect;
            };
        
        if (rescaled({ 6, 5, 85, 30 }).contains(m.getPosition()))
        {
            //stop playback
            cgs.state.playheadPlaying.store(false);
            cgs.state.playheadPaused.store(false);
            cgs.state.playHeadPos.store(0.f);

            cgs.state.splitPoint.first = false;
        }
        else if (rescaled({ 6, 41, 85, 30 }).contains(m.getPosition()))
        {
            //stop playback
            cgs.state.playheadPlaying.store(false);
            cgs.state.playheadPaused.store(false);
            cgs.state.playHeadPos.store(0.f);

            cgs.state.splitPoint.first = true;
        }
        repaint();
    }
    
    constexpr static float figmaWidth = 97.f;
    constexpr static float figmaHeight = 75.f;
private:
    CommonGUIState& cgs;
    Path arpsModeIcon = Drawable::parseSVGPath("M4.24264 0L8.48528 4.24264L4.24264 8.48528L0 4.24264L4.24264 0Z M4.24264 11L7.07107 13.8284L4.24264 16.6569L1.41421 13.8284L4.24264 11Z M12.2427 13L15.7782 16.5355L12.2427 20.0711L8.70714 16.5355L12.2427 13Z M12.2427 5L15.0711 7.82843L12.2427 10.6569L9.41425 7.82843L12.2427 5Z");
    Path splitModeIcon = Drawable::parseSVGPath("M16 0H2C0.9 0 0 0.9 0 2V16C0 17.1 0.9 18 2 18H16C17.1 18 18 17.1 18 16V2C18 0.9 17.1 0 16 0ZM11 11.5H11.25V16H6.75V11.5H7C7.55 11.5 8 11.05 8 10.5V2H10V10.5C10 11.05 10.45 11.5 11 11.5ZM2 2H4V10.5C4 11.05 4.45 11.5 5 11.5H5.25V16H2V2ZM16 16H12.75V11.5H13C13.55 11.5 14 11.05 14 10.5V2H16V16Z");

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ModeSwitch)
};

//==============================================================================
//==============================================================================

class PowerButton  : public juce::Component
{
public:
    PowerButton(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();
        
        float x = 8.f / figmaWidth * currWidth;
        auto affineTransformPath = powerIcon.getTransformToScaleToFit(bounds.reduced(x), true);
        x = 0.f / figmaWidth* currWidth;
        float y = 0.f / figmaHeight * currHeight;
        float w = 30.f / figmaWidth* currWidth;
        float h = 30.f / figmaHeight * currHeight;
        float corner = 4.f / figmaWidth * currWidth;
        float line = 1.f / figmaWidth * currWidth;
        g.setColour(Colour(243, 209, 82).withAlpha(0.03f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRoundedRectangle(x, y, w, h, corner, line);
        (cgs.state.params.sequencerBypass)
            ? g.setColour(Colour(180, 76, 76))
            : g.setColour(Colour(180, 159, 76));
        
        g.fillPath(powerIcon, affineTransformPath);
    }

    void mouseDown(const MouseEvent&) override
    {
        cgs.state.params.sequencerBypass->beginChangeGesture();
        cgs.state.params.sequencerBypass.set(!cgs.state.params.sequencerBypass.get());
        cgs.state.params.sequencerBypass->endChangeGesture();
        repaint();
    }
    
    constexpr static float figmaWidth = 30.f;
    constexpr static float figmaHeight = 30.f;

private:
    CommonGUIState& cgs;
    Path powerIcon = Drawable::parseSVGPath("M5.594 3.29791C5.66206 3.26915 5.72378 3.22727 5.77566 3.17466C5.82753 3.12204 5.86853 3.05973 5.89631 2.99127C5.9241 2.92281 5.93813 2.84954 5.93761 2.77566C5.93708 2.70178 5.92201 2.62872 5.89325 2.56066C5.86449 2.49261 5.82261 2.43088 5.76999 2.37901C5.71738 2.32714 5.65506 2.28614 5.5866 2.25835C5.51814 2.23056 5.44488 2.21653 5.371 2.21706C5.29711 2.21758 5.22406 2.23265 5.156 2.26141C3.83104 2.82076 2.70044 3.75839 1.90563 4.957C1.11083 6.15561 0.687115 7.56198 0.6875 9.00016C0.6875 13.0389 3.96125 16.3127 8 16.3127C12.0388 16.3127 15.3125 13.0389 15.3125 9.00016C15.3129 7.56198 14.8892 6.15561 14.0944 4.957C13.2996 3.75839 12.169 2.82076 10.844 2.26141C10.7759 2.23265 10.7029 2.21758 10.629 2.21706C10.5551 2.21653 10.4819 2.23056 10.4134 2.25835C10.3449 2.28614 10.2826 2.32714 10.23 2.37901C10.1774 2.43088 10.1355 2.49261 10.1068 2.56066C10.078 2.62872 10.0629 2.70178 10.0624 2.77566C10.0619 2.84954 10.0759 2.92281 10.1037 2.99127C10.1315 3.05973 10.1725 3.12204 10.2243 3.17466C10.2762 3.22727 10.3379 3.26915 10.406 3.29791C11.7204 3.85435 12.802 4.84792 13.4679 6.11039C14.1337 7.37286 14.3428 8.82665 14.0597 10.2256C13.7766 11.6245 13.0188 12.8826 11.9145 13.7869C10.8102 14.6912 9.42729 15.186 8 15.1877C6.57132 15.1886 5.18633 14.6951 4.08015 13.7909C2.97397 12.8868 2.21476 11.6277 1.9314 10.2274C1.64804 8.82709 1.85798 7.37188 2.5256 6.10878C3.19322 4.84568 4.27736 3.85252 5.594 3.29791Z M7.3 1.2C7.3 0.8134 7.6134 0.5 8 0.5C8.3866 0.5 8.7 0.813401 8.7 1.2V8.8C8.7 9.1866 8.3866 9.5 8 9.5C7.6134 9.5 7.3 9.1866 7.3 8.8V1.2Z");

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PowerButton)
};
