/*
  ==============================================================================

    NoteOutputSettings.cpp
    Created: 10 Oct 2024 5:48:42pm
    Author:  Ananthakrishnan

  ==============================================================================
*/

#include <JuceHeader.h>
#include "NoteOutputSettings.h"

//==============================================================================
NoteOutputSettings::NoteOutputSettings(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    , rootNoteMenu(cgs)
    , scaleQuantizeMenu(cgs)
    //, quantizeMenu(cgs)
    //, quantizeSlider(cgs)

    , menuGUIUpdatesListener(cgs.updateSqOutputMenuGUI, [&] { rootNoteMenu.setGUI(); scaleQuantizeMenu.setGUI(); }, false)

{
    EA::GUI::Utils::addAndMakeVisible(this, rootNoteMenu, scaleQuantizeMenu/*, quantizeMenu, quantizeSlider*/);
}

void NoteOutputSettings::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();

    float corner = 18.f / figmaWidth * cW;
    float thickness = 1.f / figmaWidth * cW;
    
    //background fill
    g.setColour(Colour(255, 224, 101).withAlpha(0.03f));
    g.fillRoundedRectangle(bounds, corner);
    g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
    g.drawRoundedRectangle(bounds, corner, thickness);
    
    
    float x = 65.f / figmaWidth * cW;
    float y = 15.f / figmaHeight * cH;
    float w = 162.f / figmaWidth * cW;
    float h = 15.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
    g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
    g.drawFittedText("CHOOSE SCALE FILTER", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    
    x = 223.f / figmaWidth * cW;
    y = 42.f / figmaHeight * cH;
    w = 19.f / figmaWidth * cW;
    h = 19.f / figmaHeight * cH;
    corner = 2.f / figmaWidth * cW;
    g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
    g.fillRoundedRectangle(x, y, w, h, corner);
    
    x = 226.5f / figmaWidth * cW;
    y = 45.f / figmaHeight * cH;
    w = 12.f / figmaWidth * cW;
    h = 12.f / figmaHeight * cH;
    g.setColour(Colour(255, 224, 101));
    AffineTransform transform = keyBoardIcon.getTransformToScaleToFit(x, y, w, h, true);
    g.fillPath(keyBoardIcon, transform);

    x = 24.f / figmaWidth * cW;
    y = 0.f / figmaHeight * cH;
    w = 1.f / figmaWidth * cW;
    h = 84.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
    g.drawRect(x, y, w, h);
    
    x = -12.f / figmaWidth * cW;
    y = 33.f / figmaHeight * cH;
    w = 50.f / figmaWidth * cW;
    h = 16.f / figmaHeight * cH;

    DropShadow glowShadow;
    glowShadow.colour = Colour(255, 224, 101).withAlpha(0.1f);
    glowShadow.radius = int(12.f / figmaWidth * cW);
    glowShadow.offset = {0, 0};
    
    g.saveState();
    juce::AffineTransform rotation = juce::AffineTransform::rotation(-juce::MathConstants<float>::pi * 0.5f, x + w * 0.5f, y + h * 0.5f);
    g.addTransform(rotation);
    glowShadow.drawForRectangle(g, Rectangle<int>((int)x, (int)y, (int)w, (int)h).reduced(int(2.f / figmaWidth * cW)));
    g.setColour(Colour(255, 224, 101).withAlpha(0.72f));
    g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
    g.drawFittedText("OUTPUT", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    g.restoreState(); // restore defaults
}

void NoteOutputSettings::resized()
{
    using namespace EA::GUI::Scaling;
    figmaAutoScale(this, rootNoteMenu, 55.f, 40.f, 60.f, 24.f);
    figmaAutoScale(this, scaleQuantizeMenu, 122.f, 40.f, 96.f, 24.f);
    //figmaAutoScale(this, quantizeMenu, 143.5f, 40.f, 59.f, 24.f);
    //figmaAutoScale(this, quantizeSlider, 208.f, 40.f, 61.f, 24.f);
}

void NoteOutputSettings::mouseDown(const MouseEvent& me)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();
    
    float x = 223.f / figmaWidth * cW;
    float y = 42.f / figmaHeight * cH;
    float w = 19.f / figmaWidth * cW;
    float h = 19.f / figmaHeight * cH;

    if(me.x > x && me.x < x + w && me.y > y && me.y < y + h)
        cgs.isFilterKeyboardVisible = !cgs.isFilterKeyboardVisible;
}
