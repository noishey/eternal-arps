/*
  ==============================================================================

    Footer.h
    Created: 17 Oct 2024 10:15:40am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "CustomMidiKbd.h"
#if !JucePlugin_IsMidiEffect
    #include "ComboPresetSel.h"
    #include "SoundPresetSelComp.h"
#endif

//==============================================================================

#if !JucePlugin_IsMidiEffect
class VolumeKnob : public juce::Slider
{
public:
    VolumeKnob(CommonGUIState& cgsToUse, int idxToUse, String typeToUse, double startToUse, double endToUse, double incrementToUse, double resetValToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
        , type(typeToUse)
        , start(startToUse)
        , end(endToUse)
        , increment(incrementToUse)
        , resetVal(resetValToUse)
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
        if (type == "vol1")
            setValue(cgs.state.volumeIndB[0]);
        else if (type == "vol2")
            setValue(cgs.state.volumeIndB[1]);
        valueChanged();
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float currWidth = bounds.getWidth();
        float currHeight = bounds.getHeight();
        float thickness = 1.f / figmaWidth * currWidth;
        
        // Inner circle
        float x = 3.f / figmaWidth * currWidth;
        float y = 3.f / figmaHeight * currHeight;
        float w = 14.f / figmaWidth * currWidth;
        float h = 14.f / figmaHeight * currHeight;
        
        Colour colour;
        (idx == 0)
            ? ((beingChanged) ? colour = Colour(243, 209, 82).withAlpha(1.f) : colour = Colour(243, 209, 82).withAlpha(0.72f))
            : ((beingChanged) ? colour = Colour(243, 82, 82).withAlpha(1.f) : colour = Colour(243, 82, 82).withAlpha(0.72f));
        
        g.setColour(colour);
        g.drawEllipse(x, y, w, h, thickness);
        
        // Outer arc
        float dia = 20.f / figmaWidth * currWidth;
        float thick = 0.9f;
        float startAngle = 6.283185f;
        float endAngle = 8.63938f;
        
        Path arc;
        (idx == 0) ? colour = Colour(243, 209, 82).withAlpha(0.6f) : colour = Colour(243, 82, 82).withAlpha(0.6f);
        
        g.setColour(colour);
        arc.addPieSegment(0.f, 0.f, dia, dia, 3.92699f, endAngle, thick);
        g.fillPath(arc);
        
        // Fill outer arc
        float angle = startAngle + (float)(valueInPercentage / 100.f) * (endAngle - startAngle);
        arc.clear();
        (idx == 0)
            ? ((beingChanged) ? colour = Colour(243, 209, 82).withAlpha(1.f) : colour = Colour(243, 209, 82).withAlpha(0.72f))
            : ((beingChanged) ? colour = Colour(243, 82, 82).withAlpha(1.f) : colour = Colour(243, 82, 82).withAlpha(0.72f));
        
        g.setColour(colour);
        arc.addPieSegment(0.f, 0.f, dia, dia, startAngle, angle, thick);
        g.fillPath(arc);
        
        // Value ball
        float rad = 3.f / figmaWidth * currWidth;
        float pivotX = 10.f / figmaWidth * currWidth;
        float pivotY = 10.f / figmaHeight * currHeight;
        x = 8.5f / figmaWidth * currWidth;
        y = 6.f / figmaHeight * currHeight;
        arc.clear();
        arc.addEllipse(0.f, 0.f, rad, rad);
        auto transform = arc.getTransformToScaleToFit(x, y, rad, rad, true);
        transform = transform.rotated(angle, pivotX, pivotY);
        g.fillPath(arc, transform);
    }
    
    void valueChanged() override
    {
        valueInPercentage = 2 * ((getValue() * 100.f) / (end - start));
    }

    void mouseDown(const MouseEvent& me) override
    {
        beingChanged = true;
        Slider::mouseDown(me);
    }

    void mouseUp(const MouseEvent& me) override
    {
        beingChanged = false;
        Slider::mouseUp(me);
    }

    void mouseWheelMove (const MouseEvent& e, const MouseWheelDetails& wheel) override
    {
        beingChanged = true;
        Slider::mouseWheelMove(e, wheel);
    }

    void mouseExit(const MouseEvent& me) override
    {
        beingChanged = false;
        Slider::mouseExit(me);
    }

    constexpr static float figmaWidth = 20.f;
    constexpr static float figmaHeight = 20.f;

    CommonGUIState& cgs;
    int idx;
    bool beingChanged = false;
    String type = "";
    double start, end, increment, resetVal, valueInPercentage;
private:

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VolumeKnob)
};
#endif

//==============================================================================

#if !JucePlugin_IsMidiEffect
class Footer : public Component, public Slider::Listener
{
public:
    Footer(CommonGUIState& cgsToUse, ComboPresetSel& comboPresetSelToUse, SoundPresetSelComp& comp1, SoundPresetSelComp& comp2)
        : cgs(cgsToUse)
        , comboPresetSel(comboPresetSelToUse)
        , arpSound(comp1)
        , instSound(comp2)
        , arpVol(cgs, 0, "vol1", -12, 12, 0.1, 0)
        , instVol(cgs, 1, "vol2", -12, 12, 0.1, 0)
        , presetChanged(cgs.state.comboPresetChanged, [&]{ arpVol.setValue(cgs.state.volumeIndB[0]); instVol.setValue(cgs.state.volumeIndB[1]); }, false)
        , hostChangesListener(cgs.hostChanged, [&] { repaint(); }, false)
        , kbd(cgs)
        , splitListener(cgs.state.splitPoint.first, [&]{ addAndMakeVisibleComps(); repaint(); resized(); }, false)
#else
class Footer : public Component
{
public:
    Footer(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , kbd(cgs)
        , splitListener(cgs.state.splitPoint.first, [&]{ repaint(); resized(); }, false)
#endif
    {
        addAndMakeVisible(kbd);
        
#if !JucePlugin_IsMidiEffect
        addAndMakeVisibleComps();
        
        arpVol.addListener(this);
        instVol.addListener(this);
#endif
    }
    
#if !JucePlugin_IsMidiEffect
    ~Footer() override
    {
        arpVol.removeListener(this);
        instVol.removeListener(this);
    }
#endif
    
#if !JucePlugin_IsMidiEffect
    void addAndMakeVisibleComps()
    {
        if (cgs.window != 1 && cgs.state.splitPoint.first)
        {
            addAndMakeVisible(comboPresetSel);
            addAndMakeVisible(arpSound);
            addAndMakeVisible(instSound);
            addAndMakeVisible(arpVol);
            addAndMakeVisible(instVol);
            
            comboPresetSel.setEnabled(true);
            comboPresetSel.setAlpha(1.f);
            instSound.setEnabled(true);
            instSound.setAlpha(1.f);
        }
        else if (cgs.window != 1 && !cgs.state.splitPoint.first)
        {
            addAndMakeVisible(arpSound);
            addAndMakeVisible(arpVol);
            addChildComponent(comboPresetSel);
            addChildComponent(instSound);
            addChildComponent(instVol);
            
            comboPresetSel.setVisible(false);
            instSound.setVisible(false);
            instVol.setVisible(false);
        }
    }
#endif

    void paint (Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        float x, y, w, h;
        
#if !JucePlugin_IsMidiEffect
        if (cgs.window != 1)
        {
            g.saveState();
            Path p = Drawable::parseSVGPath("M0 0H311.5L335.598 39.5H653L677.22 0H988V114.5L0 115V0Z");
            auto transform = p.getTransformToScaleToFit(bounds, true);
            g.reduceClipRegion(p, transform);
        }
#endif
        
        y = 3.f / figmaHeight * cH;
        if (cgs.skinIdx == 1)
            g.setGradientFill(ColourGradient::vertical(Colour(17, 22, 21), y, Colour(13, 16, 17), cH));
        else
            g.setGradientFill(ColourGradient::vertical(Colour(27, 27, 27), y, Colour(17, 17, 18), cH));
        g.fillRect(0.f, y, cW, cH - y);
        
#if !JucePlugin_IsMidiEffect
        if (cgs.window == 1)
        {
#endif
            h = 3.f / figmaHeight * cH;
            g.setColour(Colours::black);
            g.fillRect(0.f, 0.f, cW, h);
#if !JucePlugin_IsMidiEffect
        }
        else
            g.restoreState();
        
        if (cgs.window != 1)
        {
            // Texts
            (cgs.state.splitPoint.first) ? x = 47.f / figmaWidth * cW : x = 360.f / figmaWidth * cW;
            (cgs.state.splitPoint.first) ? y = 16.f / figmaHeight * cH : y = 13.f / figmaHeight * cH;
            w = 74.f / figmaWidth * cW;
            h = 16.f / figmaHeight * cH;
            float fontSize = 14.f / figmaWidth * cW;
            g.setColour(Colour(243, 209, 82));
            g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontSize).withExtraKerningFactor(0.2f));
            (cgs.state.splitPoint.first)
            ? g.drawFittedText("ARP", int(x), int(y), int(w), int(h), Justification::left, 1)
            : g.drawFittedText("ARP SOUND", int(x), int(y), int(w), int(h), Justification::centred, 1);
            
            if (cgs.state.splitPoint.first)
            {
                x = 716.f / figmaWidth * cW;
                g.setColour(Colour(243, 82, 82));
                g.drawFittedText("INST", int(x), int(y), int(w), int(h), Justification::left, 1);
            }
            
            // Icons
            (cgs.state.splitPoint.first) ? x = 29.f / figmaWidth * cW : x = 338.f / figmaWidth * cW;
            (cgs.state.splitPoint.first) ? y = 17.f / figmaHeight * cH : y = 14.f / figmaHeight * cH;
            w = 9.f / figmaWidth * cW;
            h = 12.f / figmaHeight * cH;
            auto affineTransformPath = arpIcon.getTransformToScaleToFit({ x, y, w, h }, false, Justification::centred);
            g.setColour(Colour(243, 209, 82));
            g.fillPath(arpIcon, affineTransformPath);
            
            (cgs.state.splitPoint.first) ? x = 270.f / figmaWidth * cW : x = 632.5f / figmaWidth * cW;
            (cgs.state.splitPoint.first) ?  y = 17.f / figmaHeight * cH : y = 15.f / figmaHeight * cH;
            w = 13.5f / figmaWidth * cW;
            h = 13.5f / figmaHeight * cH;

            g.setColour(Colour(243, 209, 82));

            if (cgs.state.hostManager.getHostType(0) == HostType::ExternalSynth)
            {
                affineTransformPath = openHostIcon.getTransformToScaleToFit(x, y, w, h, false);
                g.fillPath(openHostIcon, affineTransformPath);
            }
            else
            {
                affineTransformPath = settingsIcon.getTransformToScaleToFit(x, y, w, h, false);
                g.fillPath(settingsIcon, affineTransformPath);
            }
            
            if (cgs.state.splitPoint.first)
            {
                x = 695.5f / figmaWidth * cW;
                y = 19.f / figmaHeight * cH;
                w = 9.f / figmaWidth * cW;
                h = 9.f / figmaHeight * cH;
                affineTransformPath = instIcon.getTransformToScaleToFit(x, y, w, h, false);
                g.setColour(Colour(243, 82, 82));
                g.fillPath(instIcon, affineTransformPath);
                
                x = 942.f / figmaWidth * cW;
                y = 17.f / figmaHeight * cH;
                w = 13.5f / figmaWidth * cW;
                h = 13.5f / figmaHeight * cH;

                if (cgs.state.hostManager.getHostType(1) == HostType::ExternalSynth)
                {
                    affineTransformPath = openHostIcon.getTransformToScaleToFit(x, y, w, h, false);
                    g.fillPath(openHostIcon, affineTransformPath);
                }
                else
                {
                    affineTransformPath = settingsIcon.getTransformToScaleToFit(x, y, w, h, false);
                    g.fillPath(settingsIcon, affineTransformPath);
                }
            }
        }
#endif
    }
    
#if !JucePlugin_IsMidiEffect
    void mouseDown(const MouseEvent& me) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        int xPos = me.getMouseDownX();
        int yPos = me.getMouseDownY();
        auto currX = [&](float ex){ return ex / figmaWidth * cW; };
        auto currY = [&](float why){ return why / figmaHeight * cH; };
        
        if (!cgs.state.splitPoint.first)
        {
            if (xPos > currX(632.5f) && xPos < currX(646.f))
                if (yPos < currY(31.f))
                {
                    if (cgs.state.hostManager.getHostType(0) == HostType::ExternalSynth)
                        arpSound.showHideHostedPluginEditor(0, false);
                    else 
                        cgs.window = 1;
                }
        }
        else
        {
            if (xPos > currX(270.f) && xPos < currX(283.5f))
            {
                if (yPos < currY(31.f))
                {
                    if (cgs.state.hostManager.getHostType(0) == HostType::ExternalSynth)
                        arpSound.showHideHostedPluginEditor(0, false);
                    else
                        cgs.window = 1;
                }
            }
            else if (xPos > currX(942.f) && xPos < currX(956.f))
            {
                if (yPos < currY(31.f))
                {
                    if (cgs.state.hostManager.getHostType(1) == HostType::ExternalSynth)
                        instSound.showHideHostedPluginEditor(1, false);
                    else
                        cgs.window = 1;
                }
            }
        }
    }
#endif

    void resized() override
    {
        using namespace EA::GUI::Scaling;
        figmaAutoScale(this, kbd, 17, 55, 954, 42);
        
#if !JucePlugin_IsMidiEffect
        if (cgs.window != 1)
        {
            if (cgs.state.splitPoint.first)
            {
                figmaAutoScale(this, arpSound, 90, 12, 138, 24);
                figmaAutoScale(this, arpVol, 240, 14, 20, 20);
                figmaAutoScale(this, comboPresetSel, 365, 1.5, 252, 34);
                figmaAutoScale(this, instSound, 762, 12, 138, 24);
                figmaAutoScale(this, instVol, 912, 14, 20, 20);
            }
            else
            {
                figmaAutoScale(this, arpSound, 448, 9, 138, 24);
                figmaAutoScale(this, arpVol, 598, 12, 20, 20);
            }
        }
#endif
    }
    
#if !JucePlugin_IsMidiEffect
    void sliderValueChanged(juce::Slider* slider) override
    {
        if (slider == &arpVol)
            cgs.state.volumeIndB[0] = float(arpVol.getValue());
        else if (slider == &instVol)
            cgs.state.volumeIndB[1] = float(instVol.getValue());
    }
#endif
    
    constexpr static float figmaWidth = 988.f;
    constexpr static float figmaHeight = 115.f;
    
    CommonGUIState& cgs;
private:
#if !JucePlugin_IsMidiEffect
    ComboPresetSel& comboPresetSel;
    SoundPresetSelComp& arpSound;
    SoundPresetSelComp& instSound;
    VolumeKnob arpVol, instVol;
    EA::ValueListener<int> presetChanged;
    EA::ValueListener<int> hostChangesListener;
#endif
    CustomMidiKbd kbd;
    Path arpIcon = Drawable::parseSVGPath("M4.24264 0L8.48528 4.24264L4.24264 8.48528L0 4.24264L4.24264 0Z M4.24264 11L7.07107 13.8284L4.24264 16.6569L1.41421 13.8284L4.24264 11Z M12.2427 13L15.7782 16.5355L12.2427 20.0711L8.70714 16.5355L12.2427 13Z M12.2427 5L15.0711 7.82843L12.2427 10.6569L9.41425 7.82843L12.2427 5Z");
    Path instIcon = Drawable::parseSVGPath("M16 0H2C0.9 0 0 0.9 0 2V16C0 17.1 0.9 18 2 18H16C17.1 18 18 17.1 18 16V2C18 0.9 17.1 0 16 0ZM11 11.5H11.25V16H6.75V11.5H7C7.55 11.5 8 11.05 8 10.5V2H10V10.5C10 11.05 10.45 11.5 11 11.5ZM2 2H4V10.5C4 11.05 4.45 11.5 5 11.5H5.25V16H2V2ZM16 16H12.75V11.5H13C13.55 11.5 14 11.05 14 10.5V2H16V16Z");
    Path settingsIcon = Drawable::parseSVGPath("M11.7129 1C11.7129 0.801088 11.6339 0.610322 11.4932 0.46967C11.3526 0.329018 11.1618 0.25 10.9629 0.25C10.764 0.25 10.5732 0.329018 10.4326 0.46967C10.2919 0.610322 10.2129 0.801088 10.2129 1V1.75H1.21289C1.01398 1.75 0.823213 1.82902 0.682561 1.96967C0.541908 2.11032 0.462891 2.30109 0.462891 2.5C0.462891 2.69891 0.541908 2.88968 0.682561 3.03033C0.823213 3.17098 1.01398 3.25 1.21289 3.25H10.2129V4C10.2129 4.19891 10.2919 4.38968 10.4326 4.53033C10.5732 4.67098 10.764 4.75 10.9629 4.75C11.1618 4.75 11.3526 4.67098 11.4932 4.53033C11.6339 4.38968 11.7129 4.19891 11.7129 4V3.25H13.2129C13.4118 3.25 13.6026 3.17098 13.7432 3.03033C13.8839 2.88968 13.9629 2.69891 13.9629 2.5C13.9629 2.30109 13.8839 2.11032 13.7432 1.96967C13.6026 1.82902 13.4118 1.75 13.2129 1.75H11.7129V1ZM1.21289 6.25C1.01398 6.25 0.823213 6.32902 0.682561 6.46967C0.541908 6.61032 0.462891 6.80109 0.462891 7C0.462891 7.19891 0.541908 7.38968 0.682561 7.53033C0.823213 7.67098 1.01398 7.75 1.21289 7.75H2.71289V8.5C2.71289 8.69891 2.79191 8.88968 2.93256 9.03033C3.07321 9.17098 3.26398 9.25 3.46289 9.25C3.6618 9.25 3.85257 9.17098 3.99322 9.03033C4.13387 8.88968 4.21289 8.69891 4.21289 8.5V7.75H13.2129C13.4118 7.75 13.6026 7.67098 13.7432 7.53033C13.8839 7.38968 13.9629 7.19891 13.9629 7C13.9629 6.80109 13.8839 6.61032 13.7432 6.46967C13.6026 6.32902 13.4118 6.25 13.2129 6.25H4.21289V5.5C4.21289 5.30109 4.13387 5.11032 3.99322 4.96967C3.85257 4.82902 3.6618 4.75 3.46289 4.75C3.26398 4.75 3.07321 4.82902 2.93256 4.96967C2.79191 5.11032 2.71289 5.30109 2.71289 5.5V6.25H1.21289ZM0.462891 11.5C0.462891 11.3011 0.541908 11.1103 0.682561 10.9697C0.823213 10.829 1.01398 10.75 1.21289 10.75H10.2129V10C10.2129 9.80109 10.2919 9.61032 10.4326 9.46967C10.5732 9.32902 10.764 9.25 10.9629 9.25C11.1618 9.25 11.3526 9.32902 11.4932 9.46967C11.6339 9.61032 11.7129 9.80109 11.7129 10V10.75H13.2129C13.4118 10.75 13.6026 10.829 13.7432 10.9697C13.8839 11.1103 13.9629 11.3011 13.9629 11.5C13.9629 11.6989 13.8839 11.8897 13.7432 12.0303C13.6026 12.171 13.4118 12.25 13.2129 12.25H11.7129V13C11.7129 13.1989 11.6339 13.3897 11.4932 13.5303C11.3526 13.671 11.1618 13.75 10.9629 13.75C10.764 13.75 10.5732 13.671 10.4326 13.5303C10.2919 13.3897 10.2129 13.1989 10.2129 13V12.25H1.21289C1.01398 12.25 0.823213 12.171 0.682561 12.0303C0.541908 11.8897 0.462891 11.6989 0.462891 11.5Z");
    Path openHostIcon = Drawable::parseSVGPath(EASY_OBFUS("M5.49751 8.3701H10.1174C10.3639 8.37208 10.6084 8.32524 10.8367 8.23228C11.065 8.13931 11.2726 8.00207 11.4476 7.82846C11.6226 7.65486 11.7615 7.44832 11.8563 7.22077C11.9511 6.99321 11.9999 6.74915 11.9999 6.50264V1.88275C12.0029 1.6347 11.9563 1.38856 11.8627 1.15881C11.7692 0.929051 11.6306 0.720329 11.4552 0.544922C11.2798 0.369514 11.0711 0.230967 10.8413 0.137434C10.6116 0.0439003 10.3654 -0.00272878 10.1174 0.000290362H5.49751C5.00223 0.000290362 4.52723 0.19704 4.17702 0.547256C3.8268 0.897472 3.63005 1.37247 3.63005 1.86775V6.48764C3.62907 6.73386 3.67659 6.97787 3.7699 7.20573C3.86322 7.43359 4.0005 7.64083 4.17391 7.81564C4.34732 7.99044 4.55346 8.12938 4.78056 8.22451C5.00767 8.31964 5.25129 8.36911 5.49751 8.3701ZM10.1174 1.14026C10.3163 1.14026 10.5071 1.21928 10.6477 1.35993C10.7884 1.50058 10.8674 1.69134 10.8674 1.89025V6.51014C10.8674 6.70905 10.7884 6.89981 10.6477 7.04046C10.5071 7.18111 10.3163 7.26012 10.1174 7.26012H5.49751C5.2986 7.26012 5.10784 7.18111 4.96719 7.04046C4.82654 6.89981 4.74753 6.70905 4.74753 6.51014V1.88275C4.74753 1.68384 4.82654 1.49308 4.96719 1.35243C5.10784 1.21178 5.2986 1.13276 5.49751 1.13276L10.1174 1.14026Z M1.88277 11.9995H6.50266C6.99794 11.9995 7.47294 11.8028 7.82315 11.4526C8.17337 11.1024 8.37012 10.6274 8.37012 10.1321V5.49719C8.36814 5.00251 8.17076 4.52867 7.82097 4.17888C7.47118 3.82909 6.99733 3.6317 6.50266 3.62973H1.88277C1.63627 3.62775 1.39182 3.67459 1.16351 3.76755C0.93521 3.86051 0.727568 3.99776 0.552567 4.17136C0.377565 4.34497 0.238667 4.55151 0.143882 4.77906C0.0490971 5.00661 0.000301361 5.25068 0.00030899 5.49719V10.1171C-0.00271034 10.3651 0.0439186 10.6113 0.137452 10.841C0.230985 11.0708 0.369533 11.2795 0.54494 11.4549C0.720346 11.6303 0.92907 11.7689 1.15882 11.8624C1.38858 11.9559 1.63472 12.0026 1.88277 11.9995ZM6.50266 4.7697C6.70157 4.7697 6.89233 4.84872 7.03298 4.98937C7.17363 5.13002 7.25264 5.32078 7.25264 5.51969V10.1396C7.25264 10.3385 7.17363 10.5292 7.03298 10.6699C6.89233 10.8105 6.70157 10.8896 6.50266 10.8896H1.88277C1.68386 10.8896 1.4931 10.8105 1.35245 10.6699C1.2118 10.5292 1.13278 10.3385 1.13278 10.1396V5.49719C1.13278 5.29828 1.2118 5.10752 1.35245 4.96687C1.4931 4.82622 1.68386 4.7472 1.88277 4.7472L6.50266 4.7697Z"));

    EA::ValueListener<bool> splitListener;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Footer)
};
