/*
  ==============================================================================

    SoundWindow.cpp
    Created: 8 Oct 2024 4:49:12pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include <JuceHeader.h>
#include "SoundWindow.h"

//==============================================================================
SoundWindow::SoundWindow(CommonGUIState& cgsToUse, ComboPresetSel& comboToUse, SoundPresetSelComp& comp1, SoundPresetSelComp& comp2)
    : cgs(cgsToUse)
    , comboPresetSel(comboToUse)
    , soundPresetSelComp1(comp1)
    , soundPresetSelComp2(comp2)
    , openHost1([&] { soundPresetSelComp1.showHideHostedPluginEditor(0, false); }, [&] { soundPresetSelComp1.showHideHostedPluginEditor(0, true); }, soundPresetSelComp1.getProps().savedPluginWindowPos, cgs, 0)
    , openHost2([&] { soundPresetSelComp2.showHideHostedPluginEditor(1, false); }, [&] { soundPresetSelComp2.showHideHostedPluginEditor(1, true); }, soundPresetSelComp2.getProps().savedPluginWindowPos, cgs, 1)
    , mute1(cgs, 0)
    , mute2(cgs, 1)
    , vol1(cgs, 0)
    , vol2(cgs, 1)
    , tune1("transpose", cgs.state.sampler1, 0, -12, 12, 1, 0)
    , tune2("transpose", cgs.state.sampler2, 1, -12, 12, 1, 0)
    , pan1(cgs, 0, "pan1", -63, 64, 1, 0)
    , pan2(cgs, 1, "pan2", -63, 64, 1, 0)
    , reverbSend1(cgs, 0, "reverb1", -64, 6, 0.1, 0)
    , reverbSend2(cgs, 1, "reverb2", -64, 6, 0.1, 0)
    , revTog1(cgs, 0)
    , revTog2(cgs, 1)
    , arpSamplerUI(cgs, cgs.state.sampler1, 0)
    , instSamplerUI(cgs, cgs.state.sampler2, 1)
    , velCurve(cgs)
    , octaveStepper1(cgs, 0)
    , octaveStepper2(cgs, 1)
    , adsr1(cgs, 0)
    , adsr2(cgs, 1)
    , closeButton(cgs)
    , revMainToggle(cgs)
    , reverbUi(cgs)
    , velLimit(cgs)
    , icon1(cgs, cgs.state.sampler1, 0)
    , icon2(cgs, cgs.state.sampler2, 1)
    , playModeSwitch(cgs)
    , powerButton(cgs)
    , repaintListener(cgs.state.comboPresetChanged, [&] { repaintComps(); repaint(); }, false)
    , reverbToggleListener(cgs.repaintReverbKnob, [&] { repaint(); }, false)
    , modeSwitchListener(cgs.state.splitPoint.first, [&] { setAlphaforDisabled(); }, false)
    , hostChangeListener(cgs.hostChanged, [&] { showHideHostSwitch(); resized(); setAlphaBasedOnHost(); }, false)
    , velCurveHoverListener(cgs.isVelCurveHover, [&] { repaint(); }, false)
    , velLimitHoverListener(cgs.isVelLimitHover, [&] { repaint(); }, false)
{
    EA::GUI::Utils::addAndMakeVisible(this, soundPresetSelComp1, mute1, vol1, tune1, pan1, revTog1, reverbSend1, octaveStepper1, adsr1, soundPresetSelComp2, mute2, vol2, tune2, pan2, revTog2, reverbSend2, octaveStepper2, adsr2, closeButton, revMainToggle, reverbUi, velCurve, comboPresetSel, arpSamplerUI, instSamplerUI, velLimit, icon1, icon2, playModeSwitch, powerButton, openHost1, openHost2);
    
    vol1.addListener(this);
    vol2.addListener(this);
    pan1.addListener(this);
    pan2.addListener(this);
    reverbSend1.addListener(this);
    reverbSend2.addListener(this);
    tune1.addListener(this);
    tune2.addListener(this);
    
    showHideHostSwitch();
    setAlphaforDisabled();
    setAlphaBasedOnHost();
}

SoundWindow::~SoundWindow()
{
    vol1.removeListener(this);
    vol2.removeListener(this);
    pan1.removeListener(this);
    pan2.removeListener(this);
    reverbSend1.removeListener(this);
    reverbSend2.removeListener(this);
    tune1.removeListener(this);
    tune2.removeListener(this);
}

void SoundWindow::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();
    
    if (cgs.skinIdx == 1)
    {
        ColourGradient gradient(Colour(17, 22, 21), 0.f, 0.f, Colour(13, 16, 17), 0.f + cW, 0.f, false);
        g.setGradientFill(gradient);
    }
    else if(cgs.skinIdx == 2)
    {
        ColourGradient gradientDark(Colour(19, 20, 20), 0.f, 0.f, Colour(23, 23, 23), 0.f + cW, 0.f, false);
        g.setGradientFill(gradientDark);
    }
    g.fillAll();
    
    // Sound Lab Heading
    float x = 14.f / figmaWidth * cW;
    float y = 17.5f / figmaHeight * cH;
    float w = 960.f / figmaWidth * cW;
    float h = 22.f / figmaHeight * cH;
    float fontSize = 18.f / figmaWidth * cW;
    g.setColour(Colour(255, 255, 255).withAlpha(0.4f));
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontSize).withExtraKerningFactor(0.3f));
    g.drawFittedText("SOUND STAGE", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    // FX Heading
    x = 14.f / figmaWidth * cW;
    y = 402.5f / figmaHeight * cH;
    w = 960.f / figmaWidth * cW;
    h = 22.f / figmaHeight * cH;
    fontSize = 18.f / figmaWidth * cW;
    g.setGradientFill(ColourGradient::vertical(Colour(255, 255, 255).withAlpha(0.6f), y, Colour(152, 152, 153).withAlpha(0.6f), y + h));
    g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(fontSize).withExtraKerningFactor(0.3f));
    g.drawFittedText("FX", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    // Combi Presets text
    x = 300.f / figmaWidth * cW;
    y = 58.5f / figmaHeight * cH;
    w = 128.f / figmaWidth * cW;
    h = 16.f / figmaHeight * cH;
    fontSize = 14.f / figmaWidth * cW;
    if (cgs.state.splitPoint.first == false)
        g.setColour(Colour(243, 209, 82).withAlpha(0.20f));
    else
        g.setColour(Colour(243, 209, 82).withAlpha(0.52f));
    
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontSize).withExtraKerningFactor(0.2f));
    g.drawFittedText("COMBI PRESETS", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    // Engine Bgs
    auto bg = [&] (float ex, float why, float uu, float hite, Colour borderColour, Colour gradient1, Colour gradient2, bool horizontal, bool vertical, bool radial)
    {
        Rectangle<float> rect {ex, why, uu, hite};
        float outCorner = 12.f / figmaWidth * cW;
        float inCorner = 10.5f / figmaWidth * cW;
        float thickness = 1.f / figmaWidth * cW;
        float reduceFactor = 2.f / figmaWidth * cW;
        if (borderColour != Colour(0, 0, 0))
        {
            g.setColour(borderColour);
            g.drawRoundedRectangle(rect.reduced(thickness), outCorner, thickness);
        }
        if (horizontal)
            g.setGradientFill(ColourGradient::horizontal(gradient1, ex, gradient2, ex + uu));
        else if (vertical)
            g.setGradientFill(ColourGradient::vertical(gradient1, why, gradient2, why + hite));
        else if (radial)
            g.setGradientFill(ColourGradient(gradient1, ex, y, gradient2, ex + uu, y, true));
        else
            g.setColour(gradient1);
        g.fillRoundedRectangle(rect.reduced(reduceFactor), inCorner);
    };
    
    x = 446.f / figmaWidth * cW;
    y = 51.5f / figmaHeight * cH;
    w = 242.f / figmaWidth * cW;
    h = 30.f / figmaHeight * cH;
    bg(x, y, w, h, Colour(0, 0, 0), Colour(255, 255, 255).withAlpha(0.06f), Colour(0, 0, 0), false, false, false);
    
    x = 14.f / figmaWidth * cW;
    y = 99.5f / figmaHeight * cH;
    w = 471.f / figmaWidth * cW;
    h = 291.f / figmaHeight * cH;
    bg(x, y, w, h, Colour(255, 255, 255).withAlpha(0.06f), Colour(13, 16, 16).withAlpha(0.3f), Colour(19, 24, 34).withAlpha(0.3f), true, false, false);
    x = 503.f / figmaWidth * cW;
    
    float alpha;
    if (cgs.state.splitPoint.first == false)
        alpha = 0.5f;
    else
        alpha = 1.f;
        
    bg(x, y, w, h, Colour(255, 255, 255).withAlpha(0.06f * alpha), Colour(13, 16, 16).withAlpha(0.3f * alpha), Colour(19, 24, 34).withAlpha(0.3f * alpha), true, false, false);
    
    // FX Bgs
    x = 347.5f / figmaWidth * cW;
    y = 435.5f / figmaHeight * cH;
    w = 293.f / figmaWidth * cW;
    h = 120.f / figmaHeight * cH;
    bg(x, y, w, h, Colour(255, 255, 255).withAlpha(0.12f), Colour(243, 209, 82).withAlpha(0.02f), Colour(255, 255, 255).withAlpha(0.02f), true, false, false);
        
    // Arp Engine and Inst Engine Text
    x = 59.f / figmaWidth * cW;
    y = 123.f / figmaHeight * cH;
    w = 127.f / figmaWidth * cW;
    h = 19.f / figmaHeight * cH;
    fontSize = 16.f / figmaWidth * cW;
    g.setColour(Colour(243, 209, 82));
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontSize).withExtraKerningFactor(0.2f));
    g.drawFittedText("ARP ENGINE", int(x), int(y), int(w), int(h), Justification::centred, 1);

    x = 548.f / figmaWidth * cW;
    if (cgs.state.splitPoint.first == false)
        g.setColour(Colour(104, 50, 48));
    else
        g.setColour(Colour(243, 82, 82));
    g.drawFittedText("INST ENGINE", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    // Inner bgs
    x = 32.f / figmaWidth * cW;
    y = 159.5f / figmaHeight * cH;
    w = 437.f / figmaWidth * cW;
    h = 212.f / figmaHeight * cH;
    float corner = 12.f / figmaWidth * cW;
    float thick = 1.f / figmaWidth * cW;
    Rectangle<float> rec {x, y, w, h};
    bg(x, y, w, h, Colour(0, 0, 0), Colour(243, 209, 82).withAlpha(0.06f), Colour(243, 209, 82).withAlpha(0.f), false, true, false);
    g.setGradientFill(ColourGradient::vertical(Colour(243, 209, 82).withAlpha(0.f), y, Colour(243, 209, 82).withAlpha(0.2f), y + h));
    g.drawRoundedRectangle(rec.reduced(thick * 1.5f), corner, thick);
    
    x = 520.f / figmaWidth * cW;
    rec = {x, y, w, h};
    bg(x, y, w, h, Colour(0, 0, 0), Colour(243, 82, 82).withAlpha(0.06f), Colour(243, 82, 82).withAlpha(0.f), false, true, false);
    g.setGradientFill(ColourGradient::vertical(Colour(243, 82, 82).withAlpha(0.f), y, Colour(243, 82, 82).withAlpha(0.2f), y + h));
    g.drawRoundedRectangle(rec.reduced(thick * 1.5f), corner, thick);
    
    // Inner inner bgs
    x = 49.f / figmaWidth * cW;
    y = 219.5f / figmaHeight * cH;
    w = 186.f / figmaWidth * cW;
    h = 54.f / figmaHeight * cH;
    bg(x, y, w, h, Colour(255, 255, 255).withAlpha(0.2f), Colour(255, 255, 255).withAlpha(0.06f), Colour(0, 0, 0), false, false, false);
    x = 537.f / figmaWidth * cW;
    if (cgs.state.splitPoint.first == false)
        alpha = 0.5f;
    else
        alpha = 1.f;
    bg(x, y, w, h, Colour(255, 255, 255).withAlpha(0.2f * alpha), Colour(255, 255, 255).withAlpha(0.06f * alpha), Colour(0, 0, 0), false, false, false);
    
    w = 180.f / figmaWidth * cW;
    x = 272.f / figmaWidth * cW;
    
  
    bg(x, y, w, h, Colour(255, 255, 255).withAlpha(0.2f), Colour(255, 255, 255).withAlpha(0.06f), Colour(0, 0, 0), false, false, false);
    x = 760.f / figmaWidth * cW;
    if (cgs.state.splitPoint.first == false)
        alpha = 0.5f;
    else
        alpha = 1.f;
    bg(x, y, w, h, Colour(255, 255, 255).withAlpha(0.2f * alpha), Colour(255, 255, 255).withAlpha(0.06f * alpha), Colour(0, 0, 0), false, false, false);
    
    // Texts
    x = 49.f / figmaWidth * cW;
    y = 185.f / figmaHeight * cH;
    w = 42.f / figmaWidth * cW;
    h = 9.f / figmaHeight * cH;
    fontSize = 14.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
    g.setFont(Custom::Fonts::satoshiLight().withHeight(fontSize).withExtraKerningFactor(0.2f));
    g.drawFittedText("SOUND", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    x = 536.5f / figmaWidth * cW;
    if (cgs.state.splitPoint.first == false)
        g.setColour(Colour(255, 255, 255).withAlpha(0.08f));
    else
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
    g.drawFittedText("SOUND", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    x = 240.f / figmaWidth * cW;
    w = 60.f / figmaWidth * cW;
    g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
    g.drawFittedText("VELOCITY", int(x), int(y), int(w), int(h), Justification::centred, 1);
    x = 739.5f / figmaWidth * cW;
    if (cgs.state.splitPoint.first == false)
        g.setColour(Colour(255, 255, 255).withAlpha(0.08f));
    else
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
    g.drawFittedText("VELOCITY", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    x = 366.f / figmaWidth * cW;
    w = 44.f / figmaWidth * cW;
    g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
    g.drawFittedText("OCTAVE", int(x), int(y), int(w), int(h), Justification::centred, 1);
    x = 854.5f / figmaWidth * cW;
    if (cgs.state.splitPoint.first == false)
        g.setColour(Colour(255, 255, 255).withAlpha(0.08f));
    else
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
    g.drawFittedText("OCTAVE", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    x = 350.f / figmaWidth * cW;
    y = 128.f / figmaHeight * cH;
    w = 23.f / figmaWidth * cW;
    h = 9.f / figmaHeight * cH;
    fontSize = 12.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    g.setFont(Custom::Fonts::satoshiLight().withHeight(fontSize).withExtraKerningFactor(0.2f));
    g.drawFittedText("VOL", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    x = 837.f / figmaWidth * cW;
    if (cgs.state.splitPoint.first == false)
        g.setColour(Colour(255, 255, 255).withAlpha(0.2f));
    else
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    g.drawFittedText("VOL", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    y = 341.f / figmaHeight * cH;
    w = 36.f / figmaWidth * cW;
    h = 14.f / figmaHeight * cH;
    fontSize = 12.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    g.setFont(Custom::Fonts::satoshiLight().withHeight(fontSize).withExtraKerningFactor(0.2f));

    // Draw first set of labels
    x = 117.f / figmaWidth * cW;
    g.drawFittedText("PAN", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    if (openHost1.isVisible())
        g.setColour(Colour(255, 255, 255).withAlpha(0.18f));
    
    x = 67.f / figmaWidth * cW;
    g.drawFittedText("TUNE", int(x), int(y), int(w), int(h), Justification::centred, 1);

    x = 272.f / figmaWidth * cW;
    g.drawFittedText("ATK", int(x), int(y), int(w), int(h), Justification::centred, 1);

    x = 322.f / figmaWidth * cW;
    g.drawFittedText("DEC", int(x), int(y), int(w), int(h), Justification::centred, 1);

    x = 370.f / figmaWidth * cW;
    g.drawFittedText("SUS", int(x), int(y), int(w), int(h), Justification::centred, 1);

    x = 418.f / figmaWidth * cW;
    g.drawFittedText("REL", int(x), int(y), int(w), int(h), Justification::centred, 1);

    // Draw second set of labels
    if(cgs.state.splitPoint.first == false)
        g.setColour(Colour(255, 255, 255).withAlpha(0.18f));
    else
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    x = 605.f / figmaWidth * cW;
    g.drawFittedText("PAN", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    if (openHost2.isVisible())
        g.setColour(Colour(255, 255, 255).withAlpha(0.18f));
    
    x = 555.f / figmaWidth * cW;
    g.drawFittedText("TUNE", int(x), int(y), int(w), int(h), Justification::centred, 1);

    x = 760.f / figmaWidth * cW;
    g.drawFittedText("ATK", int(x), int(y), int(w), int(h), Justification::centred, 1);

    x = 810.f / figmaWidth * cW;
    g.drawFittedText("DEC", int(x), int(y), int(w), int(h), Justification::centred, 1);

    x = 858.f / figmaWidth * cW;
    g.drawFittedText("SUS", int(x), int(y), int(w), int(h), Justification::centred, 1);

    x = 906.f / figmaWidth * cW;
    g.drawFittedText("REL", int(x), int(y), int(w), int(h), Justification::centred, 1);

    if (!cgs.state.reverbToggle[0]) g.setColour(Colour(255, 255, 255).withAlpha(0.2f));
    else g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    x = 159.f / figmaWidth * cW;
    w = 50.f / figmaWidth * cW;
    g.drawFittedText("REVERB", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    if(cgs.state.splitPoint.first == false)
        g.setColour(Colour(255, 255, 255).withAlpha(0.18f));
    else
    {
        if (!cgs.state.reverbToggle[1]) g.setColour(Colour(255, 255, 255).withAlpha(0.2f));
        else g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    }
    x = 647.f / figmaWidth * cW;
    g.drawFittedText("REVERB", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    x = 480.5f / figmaWidth * cW;
    y = 453.f / figmaHeight * cH;
    w = 45.f / figmaWidth * cW;
    h = 16.f / figmaHeight * cH;
    fontSize = 12.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    g.setFont(Custom::Fonts::jetBrainsLight().withHeight(fontSize).withExtraKerningFactor(0.1f));
    g.drawFittedText("REVERB", int(x), int(y), int(w), int(h), Justification::centred, 1);
    
    x = 362.f / figmaWidth * cW;
    y = 520.f / figmaHeight * cH;
    w = 36.f / figmaWidth * cW;
    h = 49.f / figmaHeight * cH;
    fontSize = 9.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    g.setFont(Custom::Fonts::satoshiLight().withHeight(fontSize).withExtraKerningFactor(0.2f));
    g.drawFittedText("ROOM SIZE", int(x), int(y), int(w), int(h), Justification::centred, 2);
    
    x = 408.f / figmaWidth * cW;
    g.drawFittedText("EARLY LVL", int(x), int(y), int(w), int(h), Justification::centred, 2);
    
    x = 454.f / figmaWidth * cW;
    g.drawFittedText("LATE PREDLY", int(x), int(y), int(w), int(h), Justification::centred, 2);
    
    x = 500.f / figmaWidth * cW;
    g.drawFittedText("LATE LVL", int(x), int(y), int(w), int(h), Justification::centred, 2);
    
    x = 546.f / figmaWidth * cW;
    g.drawFittedText("LATE DEC", int(x), int(y), int(w), int(h), Justification::centred, 2);
    
    x = 592.f / figmaWidth * cW;
    g.drawFittedText("DAMPING", int(x), int(y), int(w), int(h), Justification::centred, 2);
    
    // Divider line
    x = 253.f / figmaWidth * cW;
    y = 294.5f / figmaHeight * cH;
    w = 1.f / figmaWidth * cW;
    h = 60.f / figmaHeight * cH;
    corner = 2.f / figmaWidth * cW;
    g.setColour(Colour(243, 209, 82).withAlpha(0.3f));
    g.fillRoundedRectangle(x, y, w, h, corner);
    
    x = 741.f / figmaWidth * cW;
    g.setColour(Colour(243, 82, 82).withAlpha(0.3f));
    g.fillRoundedRectangle(x, y, w, h, corner);
    
    x = 229.f / figmaWidth * cW;
    y = 179.f / figmaHeight * cH;
    h = 21.f / figmaHeight * cH;
    corner = 2.f / figmaWidth * cW;
    g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
    g.fillRoundedRectangle(x, y, w, h, corner);
    
    x = 723.5f / figmaWidth * cW;
    g.fillRoundedRectangle(x, y, w, h, corner);
    
    // Icons
    x = 34.f / figmaWidth * cW;
    y = 123.f / figmaHeight * cH;
    w = 15.7f / figmaWidth * cW;
    h = 20.f / figmaHeight * cH;
    auto affineTransformPath = arpIcon.getTransformToScaleToFit({ x, y, w, h }, false, Justification::centred);
    g.setColour(Colour(243, 209, 82));
    g.fillPath(arpIcon, affineTransformPath);
    
    x = 521.f / figmaWidth * cW;
    y = 123.f / figmaHeight * cH;
    w = 18.f / figmaWidth * cW;
    h = 18.f / figmaHeight * cH;
    affineTransformPath = instIcon.getTransformToScaleToFit(x, y, w, h, false);
    
    if (cgs.state.splitPoint.first == false)
        g.setColour(Colour(104, 50, 48));
    else
        g.setColour(Colour(243, 82, 82));
    g.fillPath(instIcon, affineTransformPath);
    
    // Mode label
    x = 18.f / figmaWidth * cW;
    y = 459.f / figmaHeight * cH;
    w = 97.f / figmaWidth * cW;
    h = 16.f / figmaHeight * cH;
    fontSize = 16.f / figmaHeight * cH;
    g.setFont(Custom::Fonts::jetBrainsLight().withHeight(fontSize).withExtraKerningFactor(0.1f));
    g.setColour(Colour(255, 255, 255).withAlpha(0.36f));
    g.drawFittedText("MODE", int(x), int(y), int(w), int(h), Justification::centred, 2);
    
    g.setFont(Custom::Fonts::jetBrainsLight().withHeight(fontSize));
    x = 280.5f / figmaWidth * cW;
    y = 200.f / figmaHeight * cH;
    w = 100.f / figmaWidth * cW;
    h = 16.f / figmaHeight * cH;
    if(cgs.isVelLimitHover)
    {
        g.setColour(Colours::white);
        g.fillRoundedRectangle(x, y, w, h, corner);
        g.setColour(Colours::black);
        w = 90.f / figmaWidth * cW;
        x = 285.5f / figmaWidth * cW;
        g.drawFittedText("velocity limit", x, y, w, h, Justification::centred, 1);
    }
    
    x = 775.5f / figmaWidth * cW;
    y = 200.f / figmaHeight * cH;
    w = 100.f / figmaWidth * cW;
    h = 15.f / figmaHeight * cH;
    g.setFont(Custom::Fonts::jetBrainsLight().withHeight(h));
    if(cgs.isVelCurveHover && cgs.state.splitPoint.first == true)
    {
        g.setColour(Colours::white);
        g.fillRoundedRectangle(x, y, w, h, corner);
        g.setColour(Colours::black);
        w = 90.f / figmaWidth * cW;
        x = 780.5f / figmaWidth * cW;
        g.drawFittedText("velocity curve", x, y, w, h, Justification::centred, 1);
    }
    
}

void SoundWindow::resized()
{
    using namespace EA::GUI::Scaling;
    
    figmaAutoScale(this, comboPresetSel, 446.f, 51.5f, 242.f, 30.f);
    
    figmaAutoScale(this, soundPresetSelComp1, 100.f, 177.5f, 120.f, 24.f);
    figmaAutoScale(this, soundPresetSelComp2, 587.5f, 177.5f, 120.f, 24.f);

    figmaAutoScale(this, mute1, 308.f, 117.5f, 30.f, 30.f);
    figmaAutoScale(this, mute2, 795.f, 117.5f, 30.f, 30.f);

    figmaAutoScale(this, vol1, 385.f, 105.f, 80.f, 55.f);
    figmaAutoScale(this, vol2, 872.f, 105.f, 80.f, 55.f);
    
    figmaAutoScale(this, tune1, 67.f, 288.5f, 36.f, 49.f);
    figmaAutoScale(this, tune2, 555.f, 288.5f, 36.f, 49.f);

    figmaAutoScale(this, pan1, 115.f, 288.5f, 36.f, 49.f);
    figmaAutoScale(this, pan2, 603.f, 288.5f, 36.f, 49.f);

    figmaAutoScale(this, reverbSend1, 163.f, 288.5f, 36.f, 49.f);
    figmaAutoScale(this, reverbSend2, 651.f, 288.5f, 36.f, 49.f);
    
    figmaAutoScale(this, arpSamplerUI, 272.f, 285.5f, 180.f, 49.f);
    figmaAutoScale(this, instSamplerUI, 760.f, 285.5f, 180.f, 49.f);
    
    figmaAutoScale(this, revTog1, 205.f, 288.5f, 12.f, 12.f);
    figmaAutoScale(this, revTog2, 693.f, 288.5f, 12.f, 12.f);
    
    figmaAutoScale(this, velCurve, 804.5f, 180.5f, 38.f, 18.f);

    figmaAutoScale(this, octaveStepper1, 416.f, 180.5f, 36.f, 18.f);
    figmaAutoScale(this, octaveStepper2, 904.5f, 180.5f, 36.f, 18.f);
    
    figmaAutoScale(this, adsr1, 282.f, 225.5f, 160.f, 42.f);
    figmaAutoScale(this, adsr2, 770.f, 225.5f, 160.f, 42.f);
    
    figmaAutoScale(this, closeButton, 906.f, 12.f, 70.f, 22.f);
    figmaAutoScale(this, revMainToggle, 462.5f, 455.f, 12.f, 12.f);

    figmaAutoScale(this, reverbUi, 354.f, 478.f, 280.f, 52.f);
    
    figmaAutoScale(this, velLimit, 305.f, 180.5f, 49.f, 18.f);
    
    figmaAutoScale(this, icon1, 94.f, 222.5f, 96.f, 48.f);
    figmaAutoScale(this, icon2, 582.f, 222.5f, 96.f, 48.f);
    
    figmaAutoScale(this, playModeSwitch, 18.f, 480.f, 97.f, 75.f);
    figmaAutoScale(this, powerButton, 180.f, 118.f, 30.f, 30.f);
    
    if (openHost1.isVisible())
        figmaAutoScale(this, openHost1, 49.f, 220.f, 186.f, 54.f);
    if (openHost2.isVisible())
        figmaAutoScale(this, openHost2, 537.f, 220.f, 186.f, 54.f);
}

void SoundWindow::repaintComps()
{
    mute1.repaint();
    mute2.repaint();
 
    vol1.setValue(cgs.state.volumeIndB[0]);
    vol2.setValue(cgs.state.volumeIndB[1]);
    
    tune1.setValue(cgs.state.sampler1.getTranspose());
    tune2.setValue(cgs.state.sampler2.getTranspose());
    
    revTog1.repaint();
    revTog2.repaint();
    
    pan1.setValue(cgs.state.pan[0]);
    pan2.setValue(cgs.state.pan[1]);
    
    reverbSend1.setValue(cgs.state.reverbSend[0]);
    reverbSend2.setValue(cgs.state.reverbSend[1]);
}

void SoundWindow::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &vol1)
        cgs.state.volumeIndB[0] = float(vol1.getValue());
    else if (slider == &vol2)
        cgs.state.volumeIndB[1] = float(vol2.getValue());
    else if (slider == &pan1)
        cgs.state.pan[0] = float(pan1.getValue());
    else if (slider == &pan2)
        cgs.state.pan[1] = float(pan2.getValue());
    else if (slider == &reverbSend1)
        cgs.state.reverbSend[0] = float(reverbSend1.getValue());
    else if (slider == &reverbSend2)
        cgs.state.reverbSend[1] = float(reverbSend2.getValue());
    else if (slider == &tune1)
        cgs.state.sampler1.setTranspose(int(tune1.getValue()), 128);
    else if (slider == &tune2)
        cgs.state.sampler2.setTranspose(int(tune2.getValue()), 128);
}

void SoundWindow::setAlphaforDisabled()
{
    float alpha;
    bool enabled;

    if (cgs.state.splitPoint.first == false) 
    {
        alpha = 0.2f;
        enabled = false;
    } 
    else
    {
        alpha = 1.f;
        enabled = true;
    }
    
    comboPresetSel.setAlpha(alpha);
    soundPresetSelComp2.setAlpha(alpha);
    mute2.setAlpha(alpha);
    vol2.setAlpha(alpha);
    tune2.setAlpha(alpha);
    pan2.setAlpha(alpha);
    reverbSend2.setAlpha(alpha);
    revTog2.setAlpha(alpha);
    instSamplerUI.setAlpha(alpha);
    icon2.setAlpha(alpha);
    velCurve.setAlpha(alpha);
    octaveStepper2.setAlpha(alpha);
    adsr2.setAlpha(alpha);
    openHost2.setAlpha(alpha);

    comboPresetSel.setEnabled(enabled);
    soundPresetSelComp2.setEnabled(enabled);
    mute2.setEnabled(enabled);
    vol2.setEnabled(enabled);
    tune2.setEnabled(enabled);
    pan2.setEnabled(enabled);
    reverbSend2.setEnabled(enabled);
    revTog2.setEnabled(enabled);
    instSamplerUI.setEnabled(enabled);
    icon2.setEnabled(enabled);
    velCurve.setEnabled(enabled);
    octaveStepper2.setEnabled(enabled);
    openHost2.setEnabled(enabled);
    
    repaint();
}

void SoundWindow::setAlphaBasedOnHost()
{
    float alpha;
    bool enabled;
    
    if (openHost1.isVisible())
    {
        alpha = 0.2f;
        enabled = false;
    }
    else
    {
        alpha = 1.f;
        enabled = true;
    }
    
    tune1.setAlpha(alpha);
    arpSamplerUI.setAlpha(alpha);
    adsr1.setAlpha(alpha);
    tune1.setEnabled(enabled);
    arpSamplerUI.setEnabled(enabled);
    
    if (cgs.state.splitPoint.first)
    {
        if (openHost2.isVisible())
        {
            alpha = 0.2f;
            enabled = false;
        }
        else
        {
            alpha = 1.f;
            enabled = true;
        }
        
        tune2.setAlpha(alpha);
        instSamplerUI.setAlpha(alpha);
        adsr2.setAlpha(alpha);
        tune2.setEnabled(enabled);
        instSamplerUI.setEnabled(enabled);
    }
    
    repaint();
}

void SoundWindow::showHideHostSwitch()
{
    if (soundPresetSelComp1.getHostManager().getHostType(0) == HostType::ExternalSynth)
        openHost1.setVisible(true);
    else
        openHost1.setVisible(false);
    
    if (soundPresetSelComp1.getHostManager().getHostType(1) == HostType::ExternalSynth)
        openHost2.setVisible(true);
    else
        openHost2.setVisible(false);
}
