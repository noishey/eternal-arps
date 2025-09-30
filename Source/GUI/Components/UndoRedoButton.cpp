/*
  ==============================================================================

    UndoRedoButton.cpp
    Created: 17 Aug 2023 4:35:12pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "UndoRedoButton.h"

UndoRedoButton::UndoRedoButton(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    , undoListener(cgs.undo, [&]() { undo(); }, false)
    , redoListener(cgs.redo, [&]() { redo(); }, false)
{
}

void UndoRedoButton::paint(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();

    //=== Undo ====
    float x = 6.f / figmaWidth * cW;
    float y = 6.f / figmaHeight * cH;
    float w = 12.f / figmaWidth * cW;
    float h = 12.f / figmaHeight * cH;
    
    (cgs.historyIdx <= 0)
        ? g.setColour(Colour(255, 224, 101).withAlpha(0.5f))
        : g.setColour(Colour(255, 224, 101).withAlpha(0.9f));
    
    auto transform = undoIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
    g.strokePath(undoIcon, PathStrokeType(1.2f / figmaWidth * cW, PathStrokeType::JointStyle::curved, PathStrokeType::EndCapStyle::rounded), transform);

    //=== Redo ====
    (cgs.historyIdx < (cgs.historyVec.size() - 1))
        ? g.setColour(Colour(255, 224, 101).withAlpha(0.9f))
        : g.setColour(Colour(255, 224, 101).withAlpha(0.5f));
    
    x = 6.f / figmaWidth * cW;
    y = 36.f / figmaHeight * cH;
    w = 12.f / figmaWidth * cW;
    h = 12.f / figmaHeight * cH;
    
    transform = redoIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
    g.strokePath(redoIcon, PathStrokeType(1.2f / figmaWidth * cW, PathStrokeType::JointStyle::curved, PathStrokeType::EndCapStyle::rounded), transform);
}

void UndoRedoButton::mouseDown(const MouseEvent& me)
{
    if (cgs.state.params.sequencerBypass) return;

    auto bounds = getLocalBounds().toFloat();
    auto cW = bounds.getWidth();
    auto cH = bounds.getHeight();

    auto mousePosition = me.getPosition();
    auto IsMouseInsideBounds = [&](Rectangle<float> boundsToCheck) {
        auto x = boundsToCheck.getX() / figmaWidth * cW;
        auto y = boundsToCheck.getY() / figmaHeight * cH;
        auto w = boundsToCheck.getWidth() / figmaWidth * cW;
        auto h = boundsToCheck.getHeight() / figmaHeight * cH;

        if (Rectangle<float>{ x, y, w, h }.contains(mousePosition.toFloat()))
            return true;
        return false;
        };

    if (IsMouseInsideBounds(undoBounds))
        undo();
    
    else if (IsMouseInsideBounds(redoBounds))
        redo();
}

void UndoRedoButton::undo()
{
    if (cgs.historyIdx <= 0)
        return;

    cgs.historyIdx--;
    loadHistory();
}

void UndoRedoButton::redo()
{
    if (cgs.historyIdx >= cgs.historyVec.size() - 1)
        return;

    cgs.historyIdx++;
    loadHistory();
}

void UndoRedoButton::loadHistory()
{
    auto& historyToLoad = cgs.historyVec[cgs.historyIdx];
    //state
    cgs.state.params.fOffset->beginChangeGesture();
    cgs.state.params.fOffset.set(historyToLoad.scatter);
    cgs.state.params.fOffset->endChangeGesture();

    cgs.state.params.evenOffset->beginChangeGesture();
    cgs.state.params.evenOffset.set(historyToLoad.variation);
    cgs.state.params.evenOffset->endChangeGesture();

    cgs.state.params.notesCount->beginChangeGesture();
    cgs.state.params.notesCount.set(historyToLoad.notesCount);
    cgs.state.params.notesCount->endChangeGesture();

    cgs.state.params.globalOffset->beginChangeGesture();
    cgs.state.params.globalOffset.set(historyToLoad.start);
    cgs.state.params.globalOffset->endChangeGesture();

    cgs.state.params.gate->beginChangeGesture();
    cgs.state.params.gate.set(historyToLoad.gate);
    cgs.state.params.gate->endChangeGesture();

    cgs.state.loopLength.store(historyToLoad.speed);
    cgs.state.oasis = historyToLoad.oasis;
    cgs.state.favPresets = historyToLoad.favPresets;

    //CGS
    cgs.selRing = historyToLoad.selRing;
    cgs.selFavIdx = historyToLoad.selFavIdx;
    cgs.selPresetMakerIdx = historyToLoad.selPresetMakerIdx;

    //fromGUI
    cgs.fromGUI.sQRootLive = historyToLoad.sqRootLive;
    cgs.fromGUI.sQRootSeq = historyToLoad.sqRootSeq;

    cgs.fromGUI.sQIntervalsLive = historyToLoad.sQIntervalsLive;
    cgs.fromGUI.sQIntervalsSeq = historyToLoad.sQIntervalsSeq;

    cgs.fromGUI.singleNoteInputs = historyToLoad.singleNoteInputs;
    cgs.fromGUI.multiNoteInputs = historyToLoad.multiNoteInputs;
    cgs.fromGUI.multiInputPresets = historyToLoad.multiInputPresets;

    cgs.pushFromGUItoProcessor();
    
    //post loading - GUI Updates here
    if (cgs.selRing > -1 && cgs.selRing < cgs.state.oasis.size())
        cgs.updateSelectedOasisPreset(cgs.selRing);

    cgs.recreateMainWindow++;
}
