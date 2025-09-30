/*
  ==============================================================================

    DropVisualizer.h
    Created: 10 Oct 2024 10:56:57am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
//==============================================================================
/*
*/
class DropVisualizer  : public juce::Component
{
public:
    DropVisualizer(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , playHeadPositionListener(cgs.state.playHeadPos, [&] { repaint(); }, false)
        , dropsVisualizerRepaintListener(cgs.repaintDropsVisualizer, [&] { repaint();  }, false)
    {
        
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        Vector<Trigger> triggersForGUI = cgs.state.triggers;
        EA::Vector<Drop> dropsForGUI = cgs.state.drops;
        NoteInputSet noteinputsForGUI = cgs.state.noteInputsForGUI;

        //================   Horizontal Triggers Lines    =================
        int triggersSize = triggersForGUI.size();
        auto rowHeight = cH / (float)triggersSize;

        for (int i = 0; i < triggersSize; i++)
        {
            auto y = i * rowHeight;

            if (triggersForGUI[i].enabled) 
            {
                (hoveredTrigger == i)
                    ? g.setGradientFill(ColourGradient(Colour(246, 218, 143), cW / 2.f, y, Colour(144, 128, 84).withAlpha(0.3f), 0.f, y, true))
                    : g.setGradientFill(ColourGradient(Colour(246, 218, 143).withAlpha(0.7f), cW / 2.f, y, Colour(208, 185, 123).withAlpha(0.1f), 0.f, y, true));
                g.drawLine(0.f, y, cW, y);
            }

            else {
                (hoveredTrigger == i)
                    ? g.setColour(Colour(246, 218, 143).withAlpha(0.17f))
                    : g.setColour(Colour(246, 218, 143).withAlpha(0.1f));
                g.drawLine(0.f, y, cW, y);
            }
        }

        //=======================    DROPS    =================================
        auto thickness = 1.f / figmaWidth * cW;
        auto dropsSize = dropsForGUI.size();

        auto maxAllowedDropRadius = 8.f / figmaHeight * cH;
        auto radius = (figmaWidth / dropsSize) / 4.f;
        radius = radius / figmaHeight * cH;
        if (radius > maxAllowedDropRadius)
            radius = maxAllowedDropRadius;

        //drops
        auto dimension = radius * 2.f;
        auto gap = (cW - (dimension * dropsSize)) / (dropsSize + 1);

        auto gate = cgs.state.params.gate.get();

        if (gate < 0.3f)
            gate = 0.3f; //limiting for a threshold to have a smooth painting

        auto gateInTicks = ((cgs.state.Resolution * cgs.state.loopLength) / 2.f) / cgs.state.triggers.size() * gate;
        
        for (int i = 0; i < dropsSize; i++)
        {
            auto y = 0.f - radius; //accounting offset
            y += cH * float(dropsForGUI[i].ppqPos);

            bool mutedNote = false;
            for (auto& input : noteinputsForGUI)
                if (input.interval == dropsForGUI[i].noteIntervalOffset)
                    if (!input.mute) {
                        mutedNote = true;
                        break;
                    }

            auto octaveIdx = dropsForGUI[i].noteOctaveOffset;
            (octaveIdx >= OctaveColours.size())
                ? g.setColour(Colours::lightseagreen.withAlpha(0.7f))
                : g.setColour(OctaveColours[octaveIdx]);
            
            if (mutedNote)
            {
                AffineTransform transform = cgs.diamond.getTransformToScaleToFit(gap + (i * (gap + dimension)), y, dimension, dimension, true, Justification::centred);
                g.strokePath(cgs.diamond, PathStrokeType(thickness, PathStrokeType::curved), transform);
            }
            else if (dropsForGUI[i].playing)
            {
                int passedTimeInPercentage = int(floor(dropsForGUI[i].passedTicks / gateInTicks * 100.f));

                passedTimeInPercentage = 100 - jlimit(0, 100, passedTimeInPercentage);
                auto highlighterOffset = 2.f / figmaWidth * cW * passedTimeInPercentage / 100.f;

                AffineTransform transform = cgs.diamond.getTransformToScaleToFit(gap + (i * (gap + dimension)) - highlighterOffset, y - highlighterOffset, dimension + (highlighterOffset * 2.f), dimension + (highlighterOffset * 2.f), true, Justification::centred);
                g.fillPath(cgs.diamond, transform);
            }
            else
            {
                AffineTransform transform = cgs.diamond.getTransformToScaleToFit(gap + (i * (gap + dimension)), y, dimension, dimension, true, Justification::centred);
                g.fillPath(cgs.diamond, transform);
            }
        }
    }

    void mouseExit(const juce::MouseEvent&) override
    {
        if (hoveredTrigger > -1) 
        {
            hoveredTrigger = -1;
            repaint();
        }
    }
    void mouseMove(const juce::MouseEvent& m) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        int triggersSize = cgs.state.triggers.size();
        auto rowHeight = cH / (float)triggersSize;

        hoveredTrigger = -1;

        for (int i = 0; i < triggersSize; i++)
        {
            juce::Rectangle<float> triggerBounds(0.f, (i * rowHeight) - 4.f / figmaHeight * cH, cW, 8.f / figmaHeight * cH);

            if (triggerBounds.contains(m.position))
            {
                hoveredTrigger = i;
                break;
            }
        }
        repaint();
    }

    void mouseDown(const juce::MouseEvent& m) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        int triggersSize = cgs.state.triggers.size();
        auto rowHeight = cH / (float)triggersSize;

        for (int i = 0; i < triggersSize; i++)
        {
            juce::Rectangle<float> triggerBounds(0.f, (i * rowHeight) - 4.f / figmaHeight * cH, cW, 8.f / figmaHeight * cH);

            if (triggerBounds.contains(m.position))
            {
                cgs.state.triggers[i].enabled = !cgs.state.triggers[i].enabled;

                String triggersAsString;
                for (int j = 0; j < triggersSize; j++)
                    triggersAsString += cgs.state.triggers[j].enabled ? '1' : '0';

                if (cgs.selectedPreset.uniqueId > 0)
                    cgs.selectedPreset.triggers = triggersAsString;

                repaint();
                break;
            }
        }
    }

    constexpr static float figmaWidth = 157.f;
    constexpr static float figmaHeight = 197.f;
private:
    CommonGUIState& cgs;

    EA::Vector<Colour>OctaveColours = 
    {
        Colour(242, 230, 0),
        Colour(242, 105, 0),
        Colour(125, 242, 0),
        Colour(0, 218, 242),
        Colour(0, 242, 89),
        Colour(0, 121, 242),
        Colour(40, 0, 242),
        Colour(97, 0, 242),
        Colour(177, 0, 242),
        Colour(226, 0, 242),
        Colour(242, 0, 141),
        Colour(242, 0, 4),
    };

    int hoveredTrigger = -1;

    EA::AtomicListener<double> playHeadPositionListener;
    EA::ValueListener<int> dropsVisualizerRepaintListener;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DropVisualizer)
};
