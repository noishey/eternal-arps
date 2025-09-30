/*
  ==============================================================================

    Stepper.cpp
    Created: 22 Aug 2023 5:10:31pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "Stepper.h"

TempoStepper::TempoStepper(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    , numDisplay(true, 0.9f, Custom::Fonts::satoshiRegular(), [] {}, [&] { giveAwayKeyboardFocus(); })
    , buttonDec([&](const MouseEvent&) { tweakTempo(-1); })
    , buttonInc([&](const MouseEvent&) { tweakTempo(+1); })
    , bpmChangesListener(cgs.fromGUI.UIbpm, [&] { refreshText(); })
    , tmpSrcChangesListener(cgs.fromGUI.tempoSrc, [&]() {updateTextInput(); }, false)
{
    setName(EASY_OBFUS("TempoStepper"));
    addAndMakeVisible(numDisplay);
    addAndMakeVisible(buttonDec);
    addAndMakeVisible(buttonInc);

    setInterceptsMouseClicks(false, true);

    if (cgs.skinIdx == 1)
        setColour(TextEditor::ColourIds::textColourId, Colour(220, 219, 228));
    else if (cgs.skinIdx == 2)
        setColour(TextEditor::ColourIds::textColourId, Colour(72, 80, 86));

    numDisplay.applyColourToAllText(findColour(TextEditor::ColourIds::textColourId));
    numDisplay.setIndents(0, 0);
    numDisplay.setJustification(Justification::centred);
    numDisplay.setInputRestrictions(3, "0123456789");
    
    numDisplay.onFocusLost = [&]()
    {
        if (numDisplay.getText().isEmpty())
        {
            refreshText();
        }
        manuallyTweakTempo();
    };
    
    updateTextInput();
}

void TempoStepper::resized()
{
    using namespace EA::GUI::Scaling;

    figmaAutoScale(this, buttonDec, 0, 0, 11, 20);
    figmaAutoScale(this, buttonInc, 47, 0, 11, 20);
    
    if (cgs.fromGUI.UIbpm >= 1 && cgs.fromGUI.UIbpm < 10)
        figmaAutoScale(this, numDisplay, 16, 2.5, 29, 15);
    else if (cgs.fromGUI.UIbpm >= 10 && cgs.fromGUI.UIbpm < 100)
        figmaAutoScale(this, numDisplay, 16, 2.5, 29, 15);
    else if (cgs.fromGUI.UIbpm >= 100 && cgs.fromGUI.UIbpm <= 960)
        figmaAutoScale(this, numDisplay, 16, 2.5, 29, 15);
}

void TempoStepper::tweakTempo(int num)
{
    if (cgs.fromGUI.tempoSrc == 1)
    {
        giveAwayKeyboardFocus();
        return;
    }
    if (num == -1 && cgs.fromGUI.UIbpm == 1.f)
    {
        giveAwayKeyboardFocus();
        return;
    }
    if (num == 1 && cgs.fromGUI.UIbpm == 960.f)
    {
        giveAwayKeyboardFocus();
        return;
    }

    cgs.fromGUI.UIbpm = cgs.fromGUI.UIbpm + num;
    cgs.pushFromGUItoProcessor();
}

void TempoStepper::refreshText()
{
    numDisplay.setText(String(round(cgs.fromGUI.UIbpm)));
    giveAwayKeyboardFocus();
    resized();
}

void TempoStepper::manuallyTweakTempo()
{
    if (numDisplay.getText().containsOnly(EASY_OBFUS("0123456789")))
    {
        std::stringstream x;
        x << numDisplay.getText();
        int val;
        x >> val;

        if (val >= 1 && val <= 960)
            cgs.fromGUI.UIbpm = val;
        else
            refreshText();
    }
    else
        refreshText();

    cgs.pushFromGUItoProcessor();
}

void TempoStepper::paint(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float currWidth = bounds.getWidth();
    float currHeight = bounds.getHeight();

    float reduceFactor = 1.f / figmaWidth * currWidth;
    float inReduceFactor = 1.5f / figmaWidth * currWidth;
    float corner = 5.f / figmaWidth * currWidth;
    float inCorner = 4.5f / figmaWidth * currWidth;
    float thickness = 1.f / figmaWidth * currWidth;

    g.setColour(findColour(borderColour));
    g.drawRoundedRectangle(bounds.reduced(reduceFactor), corner, thickness);

    if(cgs.skinIdx==1)
        g.setColour(Colour(77,74,76));
    else if(cgs.skinIdx==2)
        g.setColour(Colour(255,255,255));
    
    g.fillRoundedRectangle(bounds.reduced(inReduceFactor), inCorner);

    g.setColour(findColour(TextEditor::ColourIds::textColourId));
    float x = 8.f / figmaWidth * currWidth;
    float y = 9.f / figmaHeight * currHeight;
    float w = 3.f / figmaWidth * currWidth;
    float h = 1.f / figmaHeight * currHeight;
    AffineTransform affineTransformPath = minusIcon.getTransformToScaleToFit({ x, y, w, h }, false, Justification::centred);
    g.fillPath(minusIcon, affineTransformPath);

    x = 47.f / figmaWidth * currWidth;
    y = 7.f / figmaHeight * currHeight;
    w = 6.f / figmaWidth * currWidth;
    h = 6.f / figmaHeight * currHeight;
    affineTransformPath = plusIcon.getTransformToScaleToFit({ x, y, w, h }, false, Justification::centred);
    g.fillPath(plusIcon, affineTransformPath);
}

void TempoStepper::updateTextInput()
{
    if (cgs.fromGUI.tempoSrc == 1)
    {
        numDisplay.setReadOnly(true);
        numDisplay.setCaretVisible(false);
        numDisplay.setSelectAllWhenFocused(false);
    }
    else
    {
        numDisplay.setReadOnly(false);
        numDisplay.setCaretVisible(true);
        numDisplay.setSelectAllWhenFocused(true);
    }
}
