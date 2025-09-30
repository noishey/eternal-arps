/*
  ==============================================================================

    EditButton.h
    Created: 22 Oct 2024 11:25:07am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "Shared/CommonGUIState.h"

class EditButton : public Component
{
public:
    EditButton(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {

    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();

        float corner = 8.f / figmaWidth * cW;

        float x = 0.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 63.f / figmaWidth * cW;
        float h = 20.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.03f));
        g.fillRoundedRectangle(x, y, w, h, corner);

        g.setFont(Custom::Fonts::satoshiRegular().withHeight(16.f / figmaHeight * cH));
        x = 10.f / figmaWidth * cW;
        y = 7.f / figmaHeight * cH;
        w = 27.f / figmaWidth * cW;
        h = 20.f / figmaWidth * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        g.drawFittedText("EDIT", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);

        x = 43.5f / figmaWidth * cW;
        y = 5.f / figmaHeight * cH;
        w = 9.f / figmaWidth * cW;
        h = 10.41f / figmaHeight * cH;
        auto affineTransformPath = buttonIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(buttonIcon, affineTransformPath);
    }

    void mouseDown(const MouseEvent&) override
    {

    }

    constexpr static float figmaWidth = 63.f;
    constexpr static float figmaHeight = 20.f;
private:
    CommonGUIState& cgs;

    Path buttonIcon = Drawable::parseSVGPath(EASY_OBFUS("M8 1C8 0.867392 7.94732 0.740215 7.85355 0.646447C7.75979 0.552678 7.63261 0.5 7.5 0.5C7.36739 0.5 7.24021 0.552678 7.14645 0.646447C7.05268 0.740215 7 0.867392 7 1V1.5H1C0.867392 1.5 0.740215 1.55268 0.646447 1.64645C0.552678 1.74021 0.5 1.86739 0.5 2C0.5 2.13261 0.552678 2.25979 0.646447 2.35355C0.740215 2.44732 0.867392 2.5 1 2.5H7V3C7 3.13261 7.05268 3.25978 7.14645 3.35355C7.24021 3.44732 7.36739 3.5 7.5 3.5C7.63261 3.5 7.75979 3.44732 7.85355 3.35355C7.94732 3.25978 8 3.13261 8 3V2.5H9C9.13261 2.5 9.25979 2.44732 9.35355 2.35355C9.44732 2.25979 9.5 2.13261 9.5 2C9.5 1.86739 9.44732 1.74021 9.35355 1.64645C9.25979 1.55268 9.13261 1.5 9 1.5H8V1ZM1 4.5C0.867392 4.5 0.740215 4.55268 0.646447 4.64645C0.552678 4.74022 0.5 4.86739 0.5 5C0.5 5.13261 0.552678 5.25979 0.646447 5.35355C0.740215 5.44732 0.867392 5.5 1 5.5H2V6C2 6.13261 2.05268 6.25979 2.14645 6.35355C2.24021 6.44732 2.36739 6.5 2.5 6.5C2.63261 6.5 2.75979 6.44732 2.85355 6.35355C2.94732 6.25979 3 6.13261 3 6V5.5H9C9.13261 5.5 9.25979 5.44732 9.35355 5.35355C9.44732 5.25979 9.5 5.13261 9.5 5C9.5 4.86739 9.44732 4.74022 9.35355 4.64645C9.25979 4.55268 9.13261 4.5 9 4.5H3V4C3 3.86739 2.94732 3.74022 2.85355 3.64645C2.75979 3.55268 2.63261 3.5 2.5 3.5C2.36739 3.5 2.24021 3.55268 2.14645 3.64645C2.05268 3.74022 2 3.86739 2 4V4.5H1ZM0.5 8C0.5 7.86739 0.552678 7.74021 0.646447 7.64645C0.740215 7.55268 0.867392 7.5 1 7.5H7V7C7 6.86739 7.05268 6.74022 7.14645 6.64645C7.24021 6.55268 7.36739 6.5 7.5 6.5C7.63261 6.5 7.75979 6.55268 7.85355 6.64645C7.94732 6.74022 8 6.86739 8 7V7.5H9C9.13261 7.5 9.25979 7.55268 9.35355 7.64645C9.44732 7.74021 9.5 7.86739 9.5 8C9.5 8.13261 9.44732 8.25979 9.35355 8.35355C9.25979 8.44732 9.13261 8.5 9 8.5H8V9C8 9.13261 7.94732 9.25979 7.85355 9.35355C7.75979 9.44732 7.63261 9.5 7.5 9.5C7.36739 9.5 7.24021 9.44732 7.14645 9.35355C7.05268 9.25979 7 9.13261 7 9V8.5H1C0.867392 8.5 0.740215 8.44732 0.646447 8.35355C0.552678 8.25979 0.5 8.13261 0.5 8Z"));
};