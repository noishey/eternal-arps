/*
  ==============================================================================

    UndoRedoButton.h
    Created: 17 Aug 2023 4:32:42pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "../../Shared/CommonGUIState.h"

class UndoRedoButton : public Component
{
public:
    UndoRedoButton(CommonGUIState& cgsToUse);
    
    void paint(Graphics& g)override;
    void mouseDown(const MouseEvent&)override;

    void loadHistory();
    void undo();
    void redo();
    
    constexpr static float figmaWidth = 24.f;
    constexpr static float figmaHeight = 54.f;
    
    CommonGUIState& cgs;
    
    Path undoIcon = Drawable::parseSVGPath(EASY_OBFUS("M2.5 5L0.500002 3M0.500002 3L2.5 1M0.500002 3H6C6.53043 3 7.03914 3.21071 7.41422 3.58579C7.78929 3.96086 8 4.46957 8 5C8 5.53043 7.78929 6.03914 7.41422 6.41421C7.03914 6.78929 6.53043 7 6 7H5.5"));
    
    Path redoIcon = Drawable::parseSVGPath(EASY_OBFUS("M6.5 5L8.5 3M8.5 3L6.5 1M8.5 3H3C2.46957 3 1.96086 3.21071 1.58579 3.58579C1.21071 3.96086 0.999999 4.46957 0.999999 5C0.999999 5.53043 1.21071 6.03914 1.58579 6.41421C1.96086 6.78929 2.46957 7 3 7H3.5"));

    Rectangle<float>undoBounds = { 0.f, 0.f, 24.f, 24.f };
    Rectangle<float>redoBounds = { 0.f, 30.f, 24.f, 24.f };

    EA::ValueListener<int> undoListener;
    EA::ValueListener<int> redoListener;
  
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(UndoRedoButton)
};
