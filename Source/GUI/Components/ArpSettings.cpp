/*
  ==============================================================================

    ArpSettings.cpp
    Created: 11 Oct 2024 3:33:38pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include <JuceHeader.h>
#include "ArpSettings.h"

//==============================================================================
ArpSettings::ArpSettings(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    , noteCountSlider(cgs)
    , globalOffsetSlider(cgs)
    , barsTextBox(cgs)
    , gateSlider(cgs)
{
    EA::GUI::Utils::addAndMakeVisible(this, noteCountSlider, globalOffsetSlider, barsTextBox, gateSlider);
}

void ArpSettings::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();

    float x = 0.f / figmaWidth * cW;
    float y = 0.f / figmaHeight * cH;
    float w = 281.f / figmaWidth * cW;
    float h = 81.f / figmaHeight * cH;
    float corner = 18.f / figmaWidth * cW;
    float line = 1.f / figmaWidth * cW;
    
    g.setColour(Colour(255, 224, 101).withAlpha(0.03f));
    g.fillRoundedRectangle(x, y, w, h, corner);  //bg rectangle
    g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
    g.drawRoundedRectangle(x, y, w, h, corner, line);  //border
    
    x = 11.5f / figmaWidth * cW;
    y = 15.f / figmaHeight * cH;
    w = 63.f / figmaWidth * cW;
    h = 15.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
    g.drawFittedText("NO. NOTES", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    
    x = 157.5f / figmaWidth * cW;
    w = 48.f / figmaWidth * cW;
    h = 15.f / figmaHeight * cH;
    g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
    g.drawFittedText("START", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    
    x = 11.5f / figmaWidth * cW;
    y = 49.f / figmaHeight * cH;
    w = 48.f / figmaWidth * cW;
    h = 15.f / figmaHeight * cH;
    g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
    g.drawFittedText("SPEED", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    
    x = 157.5f / figmaWidth * cW;
    w = 63.f / figmaWidth * cW;
    h = 15.f / figmaHeight * cH;
    g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
    g.drawFittedText("GATE", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    
    //shadows
    corner = 5.f / figmaWidth * cW;
    DropShadow arpSettingsShadow;
    Path rectShadow;
    arpSettingsShadow.radius = int(10.f / figmaWidth * cW);
    if (arpSettingsShadow.radius < 1) return;
    arpSettingsShadow.offset = { 3, 5};
    arpSettingsShadow.colour = Colour(0, 0, 0).withAlpha(0.3f);
    
    x = 91.5f / figmaWidth * cW;
    y = 12.f / figmaHeight * cH;
    w = 46.f / figmaWidth * cW;
    h = 22.f / figmaHeight * cH;
    rectShadow.addRoundedRectangle(x, y, w, h, corner, corner);
    AffineTransform shadowTransform = rectShadow.getTransformToScaleToFit(x, y, w, h , true);
    rectShadow.applyTransform(shadowTransform);
    arpSettingsShadow.drawForPath(g, rectShadow);

    x = 223.f / figmaWidth * cW;
    shadowTransform = rectShadow.getTransformToScaleToFit(x, y, w, h , true);
    rectShadow.applyTransform(shadowTransform);
    arpSettingsShadow.drawForPath(g, rectShadow);
  
    x = 91.5f / figmaWidth * cW;
    y = 45.f / figmaHeight * cH;
    shadowTransform = rectShadow.getTransformToScaleToFit(x, y, w, h , true);
    rectShadow.applyTransform(shadowTransform);
    arpSettingsShadow.drawForPath(g, rectShadow);

    x = 223.f / figmaWidth * cW;
    shadowTransform = rectShadow.getTransformToScaleToFit(x, y, w, h , true);
    rectShadow.applyTransform(shadowTransform);
    arpSettingsShadow.drawForPath(g, rectShadow);
}

void ArpSettings::resized()
{
    using namespace EA::GUI::Scaling;

    figmaAutoScale(this, noteCountSlider, 91.5f, 12.f, 48.f, 24.f);
    figmaAutoScale(this, globalOffsetSlider, 223.5f, 12.f, 48.f, 24.f);
    figmaAutoScale(this, barsTextBox, 91.5f, 46.f, 48.f, 24.f);
    figmaAutoScale(this, gateSlider, 223.5f, 46.f, 48.f, 24.f);
}
