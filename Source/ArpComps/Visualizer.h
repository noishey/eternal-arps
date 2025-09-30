/*
  ==============================================================================

    Visualizer.h
    Created: 25 Sep 2024 7:32:37pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "../Shared/CommonGUIState.h"
#include "../GUI/Components/Dice.h"
#include "../GUI/Components/DropVisualizer.h"
#include "../GUI/Components/ScatterSlider.h"
#include "../GUI/Components/VariationSlider.h"
#include "../EditButton.h"
#include "../GUI/WindowComponents/MIDIRecButton.h"
#include "../GUI/Components/UndoRedoButton.h"

//==============================================================================
/*
*/
class FavoritesTabButton : public Component
{
public:
    FavoritesTabButton(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    {}
    
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        if (isClick || cgs.window == 2)
            g.setColour(Colour(255, 224, 101).withAlpha(0.6f));
        else if (isHover)
            g.setColour(Colour(255, 224, 101).withAlpha(0.24f));
        else
            g.setColour(Colour(255, 224, 101).withAlpha(0.f));
        
        float x = 0.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 67.f / figmaWidth * cW;
        float h = 66.f / figmaHeight * cH;
        auto affineTransformPath = background.getTransformToScaleToFit(x, y, w, h, false);
        g.fillPath(background, affineTransformPath);
        
        if (isClick || cgs.window == 2)
            g.setColour(Colour(255, 224, 101));
        else if (isHover)
            g.setColour(Colour(255, 255, 255).withAlpha(0.8f));
        else
            g.setColour(Colour(255, 255, 255).withAlpha(0.8f));
        x = 24.f / figmaWidth * cW;
        y = 21.f / figmaHeight * cH;
        w = 21.f / figmaWidth * cW;
        h = 19.2f / figmaHeight * cH;
        affineTransformPath = heartIcon.getTransformToScaleToFit(x, y, w, h, false);
        g.fillPath(heartIcon, affineTransformPath);
    }
    
    void mouseEnter(const MouseEvent&) override
    {
        isHover = true;
        repaint();
    }
    void mouseExit(const MouseEvent&) override
    {
        isHover = false;
        repaint();
    }
    void mouseDown(const MouseEvent&) override
    {
        isClick = true;
        if (cgs.window == 2)
            cgs.window = 0;
        else
            cgs.window = 2;
        repaint();
    }
    void mouseUp(const MouseEvent&) override
    {
        isClick = false;
        repaint();
    }
    
    constexpr static float figmaWidth = 67.f;
    constexpr static float figmaHeight = 67.f;
private:
    CommonGUIState& cgs;
    bool isHover = false;
    bool isClick = false;
    
    Path background = Drawable::parseSVGPath(EASY_OBFUS("M39.3121 65.639L54.4918 55.5912C68.3078 46.446 72.0943 27.8323 62.9492 14.0163C53.804 0.200247 35.1903 -3.58623 21.3743 5.55893L0.790527 19.1838C15.745 32.7046 28.7439 48.3481 39.3121 65.639Z"));
    Path heartIcon = Drawable::parseSVGPath(EASY_OBFUS("M7.14049 2.2493C5.22349 2.2493 3.59299 2.9378 2.44999 4.1933C1.31749 5.4353 0.750488 7.1363 0.750488 9.0188C0.750488 12.2888 2.41549 14.8943 4.53049 16.9208C6.63649 18.9383 9.28549 20.4728 11.4785 21.6203C11.6387 21.7044 11.8169 21.7485 11.9979 21.7491C12.1788 21.7496 12.3573 21.7064 12.518 21.6233C14.7125 20.4878 17.36 18.9413 19.4675 16.9133C21.5825 14.8808 23.2505 12.2663 23.2505 9.0188C23.2505 7.1288 22.6805 5.4293 21.5465 4.1873C20.402 2.9348 18.7715 2.2478 16.8605 2.2478C15.2465 2.2478 13.9115 2.8463 12.896 3.9743C12.5489 4.36519 12.2484 4.79507 12.0005 5.2553C11.7526 4.79507 11.4521 4.36519 11.105 3.9743C10.0895 2.8463 8.75449 2.2493 7.14049 2.2493Z"));
};

//==============================================================================

class DiceTypeMenu : public ComboBox
{
public:
    DiceTypeMenu()
    {
    }
    
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();

        float corner = 11.f / figmaWidth * cW;
        
        g.setColour(Colour(10, 12, 13).withAlpha(0.92f));
        g.fillRoundedRectangle(bounds, corner);
        
        float x = 10.5f / figmaWidth * cW;
        float y = 4.f / figmaHeight * cH;
        float w = 48.f / figmaWidth * cW;
        float h = 16.f / figmaHeight * cH;
        g.setColour(Colour(255, 224, 101).withAlpha(0.6f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.05f));
        g.drawFittedText(getText().upToFirstOccurrenceOf(" time", false, false), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
        
        x = 64.5f / figmaWidth * cW;
        y = 9.25f / figmaHeight * cH;
        w = 9.99f / figmaWidth * cW;
        h = 5.75f / figmaHeight * cH;
        auto affineTransformPath = arrowIcon.getTransformToScaleToFit(x, y, w, h, false);
        g.fillPath(arrowIcon, affineTransformPath);
    }
    
    constexpr static float figmaWidth = 85.f;
    constexpr static float figmaHeight = 24.f;
private:
    Path arrowIcon = Drawable::parseSVGPath("M3.85367 3.85318C3.75991 3.94692 3.63275 3.99958 3.50017 3.99958C3.36759 3.99958 3.24044 3.94692 3.14667 3.85318L0.318172 1.02468C0.270416 0.97856 0.232325 0.923388 0.206121 0.862386C0.179916 0.801384 0.166123 0.735774 0.165546 0.669384C0.164969 0.602994 0.17762 0.537155 0.202761 0.475706C0.227901 0.414258 0.265028 0.358432 0.311974 0.311486C0.35892 0.264539 0.414746 0.227413 0.476194 0.202272C0.537643 0.177132 0.603482 0.164481 0.669872 0.165058C0.736262 0.165635 0.801872 0.179428 0.862874 0.205632C0.923876 0.231837 0.979048 0.269928 1.02517 0.317683L3.50017 2.79268L5.97517 0.317683C6.06947 0.226604 6.19577 0.176207 6.32687 0.177346C6.45797 0.178485 6.58338 0.23107 6.67608 0.323774C6.76878 0.416478 6.82137 0.541884 6.82251 0.672983C6.82365 0.804081 6.77325 0.930382 6.68217 1.02468L3.85367 3.85318Z");
};

//==============================================================================

class VisualizerPresetSlot : public Component, public juce::DragAndDropTarget
{
public:
    VisualizerPresetSlot(CommonGUIState& cgsToUse, int idxToUse)
        : cgs(cgsToUse)
        , idx(std::move(idxToUse))
    {
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cH = bounds.getHeight();
        float cW = bounds.getWidth();

        g.setFont(Custom::Fonts::satoshiRegular().withHeight(14.f / figmaHeight * cH));

        auto thickness = 2.f / figmaHeight * cH;

        if (idx < cgs.state.oasis.size())
        {
            if (cgs.selRing == idx)
            {
                g.setGradientFill(ColourGradient(Colour(255, 214, 109).brighter(0.3f), cW / 2.f, 0.f, Colour(255, 214, 109).withAlpha(0.3f), cW * 2.f, cH * 1.5f, false));
                g.fillEllipse(bounds.reduced(thickness));

                g.setColour(Colours::black);
            }
            else if (hovered)
            {
                g.setColour(Colours::white.withAlpha(0.07f));
                g.fillEllipse(bounds.reduced(thickness));

                g.setColour(Colour(180, 159, 76));
            }
            else
                g.setColour(Colour(180, 159, 76));

            int size = cgs.state.oasis[idx].notesCount.getIntValue();

            auto visualizerWidth = cW / 2.f;
            auto visualizerXOffset = visualizerWidth / 2.f;
            float dimension = visualizerWidth / size;

            auto visualizerHeight = cH / 2.f;
            auto visualizerYOffset = visualizerHeight / 2.f;

            AffineTransform transform;
            for (int j = 0; j < size; j++)
            {
                auto x = bounds.getX() + visualizerXOffset + (j * dimension);
                auto y = bounds.getY() + visualizerYOffset + (cgs.state.oasis[idx].getPpq(j) * visualizerHeight);

                transform = cgs.diamond.getTransformToScaleToFit(x, y, dimension, dimension, true, Justification::centred);
                g.fillPath(cgs.diamond, transform);
            }
        }
    }
    void mouseDown(const MouseEvent& me) override
    {
        Path circle;
        circle.addEllipse(getLocalBounds().toFloat());

        if (circle.contains(me.position))
        {
            if (me.mods.isRightButtonDown())
            {
                cgs.state.midiLearnFor.store(idx);
            }
            
            if (cgs.fromGUI.mode == 1/*Seq*/ && cgs.fromGUI.multiSeqEnabled)
            {
                cgs.fromGUI.multiSeqEnabled = false;
                cgs.pushFromGUItoProcessor();
                getParentComponent()->getParentComponent()->repaint();
            }

            if (idx < cgs.state.oasis.size())
            {
                cgs.updateSelectedOasisPreset(idx);

                if (cgs.state.oasis[idx].uniqueId > 1)
                    cgs.updateHistory++;
            }
        }
    }
    void mouseMove(const MouseEvent& me) override
    {
        Path circle;
        circle.addEllipse(getLocalBounds().toFloat());

        hovered = circle.contains(me.position);
        repaint();
    }

    void mouseExit(const MouseEvent&) override
    {
        hovered = false;
        repaint();
    }
    
    void itemDropped(const SourceDetails& src) override
    {
        int srcId = src.description[0];  // 100::Preset browser, 101::FavTab, 102::PresetMaker
        int srcIdx = src.description[1];

        if (srcId == 102)
            return;
        else if (srcId == 100)
            cgs.state.oasis[idx] = cgs.state.oasis[srcIdx];
        else if (srcId == 101)
        {
            cgs.state.oasis[idx] = cgs.state.favPresets[srcIdx];
            cgs.state.oasis[idx].updatePpq();
        }
        
        cgs.state.eaPreset.setDirty(true);
        getParentComponent()->repaint();
    }

    void itemDragEnter(const SourceDetails&) override {}
    void itemDragMove(const SourceDetails&) override {}
    void itemDragExit(const SourceDetails&) override {}
    bool isInterestedInDragSource(const SourceDetails&) override { return true; }
    bool shouldDrawDragImageWhenOver() override { return true; }

    void mouseDrag(const MouseEvent& me) override
    {
        if (me.mouseWasClicked()) return;
        if (idx >= cgs.state.oasis.size()) return;
        
        auto parent = juce::DragAndDropContainer::findParentDragContainerFor(this);
        auto img = createComponentSnapshot(getLocalBounds());
        img.multiplyAllAlphas(0.6f);
        
        if (parent == nullptr) return;
        
        if (!parent->isDragAndDropActive())
        {
            var srcDetails;
            srcDetails.insert(0, 100);
            srcDetails.insert(1, idx);
            parent->startDragging(srcDetails, this, ScaledImage(img, 1), false);
        }
        else
        {
            auto distance = me.getOffsetFromDragStart().getDistanceFrom({me.getMouseDownX(), me.getMouseDownY()});
            float scale = 1 + distance * 0.0015f;
            if (scale < 1.7f)
                parent->setCurrentDragImage(ScaledImage(img, scale));
        }
    }

    constexpr static float figmaWidth = 60.f;
    constexpr static float figmaHeight = 60.f;
private:
    CommonGUIState& cgs;
    int idx;
    bool hovered = false;
};

//==============================================================================

class Visualizer : public juce::Component
{
public:
    Visualizer(CommonGUIState& cgsToUse);

    void paint(juce::Graphics& g) override;
    void resized() override;
    
    void mouseDown(const MouseEvent& me) override;
    void mouseMove(const MouseEvent&) override;
    
    constexpr static float figmaWidth = 673.f;
    constexpr static float figmaHeight = 579.f;
private:
    CommonGUIState& cgs;

    OwnedVector<VisualizerPresetSlot>slots;

    ScatterSlider scatter;
    VariationSlider variation;
    
    FavoritesTabButton favoritesButton;

    DropVisualizer dropVisualizer;
    DiceTypeMenu diceTypeMenu;
    //EditButton editButton;

    Dice dice;

    UndoRedoButton undoRedoButton;
    MIDIRecButton midiCaptureButton;

    EA::ValueListener<int> repaintListener;
    EA::AtomicListener<int> midiCaptureListener;

    bool isHover = false;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Visualizer)
};
