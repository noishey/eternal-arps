/*
  ==============================================================================

    Visualizer.cpp
    Created: 25 Sep 2024 7:32:37pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "Visualizer.h"

Visualizer::Visualizer(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    , scatter(cgs)
    , variation(cgs)
    , favoritesButton(cgs)
    , dropVisualizer(cgs)
    //, editButton(cgs)
    , dice(cgs)
    , undoRedoButton(cgs)
    , midiCaptureButton(cgs)

    , repaintListener(cgs.repaintOasis, [&] { dropVisualizer.repaint(); for(auto& slot : slots) slot->repaint(); }, false)
    , midiCaptureListener(cgs.midiFileChanged, [&]() { midiCaptureButton.resized(); midiCaptureButton.repaint(); }, false)
{
    EA::GUI::Utils::addAndMakeVisible(this
    , scatter
    , variation
    , favoritesButton
    , dropVisualizer
    //, editButton
    , diceTypeMenu
    , dice
    , undoRedoButton
    , midiCaptureButton
    );

    diceTypeMenu.setColour(ComboBox::ColourIds::backgroundColourId, Colour(217, 217, 217));
    diceTypeMenu.setColour(ComboBox::ColourIds::textColourId, Colour(255, 255, 255).withAlpha(0.54f));
    diceTypeMenu.addItemList({"Random", "4/4 time", "3/4 time", "5/8 time", "7/8 time"}, 1);
    diceTypeMenu.onChange = [&] 
    {
        cgs.timeSignLock = diceTypeMenu.getSelectedItemIndex();
        cgs.loadTimeSignBasedOasis();
        cgs.diceClicked = true;
        cgs.state.eaPreset.setDirty(true);
        cgs.updateHistory++;
    };
    diceTypeMenu.setSelectedItemIndex(cgs.timeSignLock, dontSendNotification);

    for (int i = 0; i < 5; i++)
    {
        auto& slot = slots.createNew(cgs, i);
        addAndMakeVisible(slot);
    }
}

void Visualizer::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    auto cW = bounds.getWidth();
    auto cH = bounds.getHeight();
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(14.f / figmaHeight * cH));

    auto rescaled = [&](Rectangle<float> area)
        {
            Rectangle<float> rect{ area.getX() / figmaWidth * cW, area.getY() / figmaHeight * cH, area.getWidth() / figmaWidth * cW, area.getHeight() / figmaHeight * cH };
            return rect;
        };
    
    if(isHover)
    {
        g.setColour(Colour(255, 255, 255).withAlpha(0.36f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(14.f / figmaHeight * cH));
        g.drawFittedText("PATTERN 1 (" + MidiMessage::getMidiNoteName(cgs.state.presetMidiControls[0], true, true, 3) + ")", rescaled({ 300.f, 180.f, 80.f, 16.f }).toNearestInt(), Justification::centred, 1);
        g.drawFittedText("PATTERN 2 (" + MidiMessage::getMidiNoteName(cgs.state.presetMidiControls[1], true, true, 3) + ")", rescaled({ 421.f, 250.f, 80.f, 16.f }).toNearestInt(), Justification::centred, 1);
        g.drawFittedText("PATTERN 3 (" + MidiMessage::getMidiNoteName(cgs.state.presetMidiControls[2], true, true, 3) + ")", rescaled({ 421.f, 392.f, 80.f, 16.f }).toNearestInt(), Justification::centred, 1);
        g.drawFittedText("PATTERN 4 (" + MidiMessage::getMidiNoteName(cgs.state.presetMidiControls[3], true, true, 3) + ")", rescaled({ 182.f, 392.f, 80.f, 16.f }).toNearestInt(), Justification::centred, 1);
        g.drawFittedText("PATTERN 5 (" + MidiMessage::getMidiNoteName(cgs.state.presetMidiControls[4], true, true, 3) + ")", rescaled({ 182.f, 250.f, 80.f, 16.f }).toNearestInt(), Justification::centred, 1);
    }

    g.setColour(Colours::white.withAlpha(0.06f));
    g.fillRoundedRectangle(rescaled({ 627.f, 471.f, 30.f, 90.f }), 15.f / figmaWidth * cW);
}

void Visualizer::mouseDown(const MouseEvent&)
{
    cgs.state.midiLearnFor.store(-1);
    if (cgs.state.midiLearning)
        cgs.state.midiLearning.store(false);
}

void Visualizer::mouseMove(const MouseEvent& me)
{
    auto bounds = getLocalBounds().toFloat();
    auto cW = bounds.getWidth();
    auto cH = bounds.getHeight();

    Path ellipsePath;
    ellipsePath.addEllipse({ 128.f / figmaWidth * cW, 78.f / figmaHeight * cH, 420.f / figmaWidth * cW, 420.f / figmaHeight * cH });

    (ellipsePath.contains(me.position))
        ? isHover = true
        : isHover = false;
    
    repaint();
}

void Visualizer::resized()
{
    using namespace EA::GUI::Scaling;
    
    figmaAutoScale(this, scatter, 70.f, 110.f, 102.f, 200.f);
    figmaAutoScale(this, variation, 514.f, 249.f, 102.f, 212.f);
    figmaAutoScale(this, favoritesButton, 479.f, 110.f, 69.f, 68.f);
    figmaAutoScale(this, diceTypeMenu, 295.f, 538.f, 85.f, 24.f);
    figmaAutoScale(this, dropVisualizer, 260.f, 197.f, 157.f, 197.f);

    for (int i = 0; i < slots.size(); i++)
    {
        switch (i) {

        case 0:
            figmaAutoScale(this, slots[0], 307.f, 118.f, 60.f, 60.f);
            break;
        case 1:
            figmaAutoScale(this, slots[1], 428.f, 188.f, 60.f, 60.f);
            break;
        case 2:
            figmaAutoScale(this, slots[2], 428.f, 328.f, 60.f, 60.f);
            break;
        case 3:
            figmaAutoScale(this, slots[3], 186.f, 328.f, 60.f, 60.f);
            break;
        case 4:
            figmaAutoScale(this, slots[4], 186.f, 188.f, 60.f, 60.f);
            break;
        }
    }
    //figmaAutoScale(this, editButton, 304.f, 430.f, 63.f, 20.f);
    figmaAutoScale(this, dice, 295.f, 448.f, 86.f, 86.f);
    figmaAutoScale(this, undoRedoButton, 630.f, 474.f, 24.f, 54.f);
    figmaAutoScale(this, midiCaptureButton, 520.f, 530.f, 155.f, 33.f);
}