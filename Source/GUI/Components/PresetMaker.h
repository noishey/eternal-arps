/*
  ==============================================================================

    PresetMaker.h
    Created: 23 Oct 2024 12:41:25pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "JuceHeader.h"
#include "../../Shared/CommonGUIState.h"


class PresetSlot : public Component, public juce::DragAndDropTarget
{
public:
    PresetSlot(CommonGUIState& cgsToUse, int idxToUse, std::function<void(int, int)> swapFuncToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
        , swapFunc(std::move(swapFuncToUse))

        , savedPreset(cgs.PresetMakerSets[idx])
    {
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();

        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto rescaled = [&](Rectangle<float> bound)
            {
                Rectangle<float> rect{ bound.getX() / figmaWidth * cW, bound.getY() / figmaHeight * cH, bound.getWidth() / figmaWidth * cW, bound.getHeight() / figmaHeight * cH };
                return rect;
            };

        g.setFont(Custom::Fonts::jetBrainsBold().withHeight(cH * 0.75f));
        float thickness = 1.f / figmaHeight * cH;
        float x, y;

        if (savedPreset.uniqueId > 0)
        {
            (cgs.selPresetMakerIdx == idx)
                ? g.setColour(Colour(255, 224, 101).withAlpha(0.7f))
                : g.setColour(Colour(12, 14, 15).withAlpha(0.7f));
            g.fillEllipse(bounds.reduced(thickness));

            //border
            if (cgs.selPresetMakerIdx == idx)
            {
                g.setColour(Colour(166, 75, 63));
                g.drawEllipse(bounds.reduced(thickness * 2.5f), thickness * 3.f);
            }
            else
            {
                g.setColour(Colour(248, 178, 22).withAlpha(0.5f));
                g.drawEllipse(bounds.reduced(thickness), thickness);
            }

            //Miniature visualizer
            (cgs.selPresetMakerIdx == idx) ? g.setColour(Colours::black) : g.setColour(Colour(255, 224, 101));
            int size = savedPreset.notesCount.getIntValue();

            auto visualizerWidth = cW / 2.f;
            auto visualizerXOffset = visualizerWidth / 2.f;
            float dimension = visualizerWidth / size;

            auto visualizerHeight = cH / 2.f;
            auto visualizerYOffset = visualizerHeight / 2.f;

            for (int j = 0; j < size; j++)
            {
                x = visualizerXOffset + (j * dimension);
                y = visualizerYOffset + (savedPreset.getPpq(j) * visualizerHeight);
                g.fillEllipse(x, y, dimension, dimension);
            }
        }
        else {
            g.setColour(Colour(54, 58, 58));
            g.fillEllipse(bounds);
            g.setColour(Colours::white.withAlpha(0.3f));
            g.drawEllipse(bounds.reduced(thickness), thickness);

            g.setColour(Colour(255, 224, 101).withAlpha(0.7f));
            auto affineTransformPath = plusIcon.getTransformToScaleToFit(rescaled({14.5, 15.f, 13.f, 13.f}), false);
            g.fillPath(plusIcon, affineTransformPath);
        }
    }

    void itemDropped(const SourceDetails& src) override
    {
        int srcId = src.description[0];  // 100::Preset browser, 101::FavTab, 102::PresetMaker
        int srcIdx = src.description[1];

        if (srcId == 100)
        {
            cgs.PresetMakerSets[idx] = cgs.state.oasis[srcIdx];
            savedPreset.updatePpq();
        }
        else if (srcId == 101)
        {
            cgs.PresetMakerSets[idx] = cgs.state.favPresets[srcIdx];
            savedPreset.updatePpq();
        }
        else if(srcId == 102)
            swapFunc(srcIdx, idx);
        
        getParentComponent()->repaint();
    }
    
    void itemDragEnter(const SourceDetails&) override {}
    void itemDragMove(const SourceDetails&) override {}
    void itemDragExit(const SourceDetails&) override {}
    bool isInterestedInDragSource(const SourceDetails&) override { return true; }
    bool shouldDrawDragImageWhenOver() override { return true; }

    void mouseDrag(const MouseEvent&) override
    {
        if (savedPreset.uniqueId < 1) return;

        auto parent = juce::DragAndDropContainer::findParentDragContainerFor(this);
        var srcDetails;
        srcDetails.insert(0, 102);
        srcDetails.insert(1, idx);
        if (parent != nullptr)
            parent->startDragging(srcDetails, this, ScaledImage{}, false);
    }

    void mouseUp(const MouseEvent& me) override
    {
        mouseClicked = false;

        if (!me.mouseWasDraggedSinceMouseDown())
        {
            if (me.mods.isRightButtonDown())
                savedPreset.uniqueId = -1;
            else
            {
                if (savedPreset.uniqueId > 1)
                {
                    cgs.selPresetMakerIdx = idx;
                    cgs.selFavIdx = -1;
                    cgs.selRing = -1;
                    cgs.selectedPreset = cgs.PresetMakerSets[idx];
                    cgs.updateGUIFromPreset(cgs.selectedPreset);
                    cgs.state.eaPreset.setDirty(true);
                    cgs.updateHistory++;
                    getParentComponent()->getParentComponent()->repaint();

                }
                
                else
                {
                    if (cgs.selRing > -1)
                    {
                        cgs.PresetMakerSets[idx] = cgs.state.oasis[cgs.selRing];
                        savedPreset.updatePpq();
                    }
                    else if (cgs.selFavIdx > -1)
                    {
                        cgs.PresetMakerSets[idx] = cgs.state.favPresets[cgs.selFavIdx];
                        savedPreset.updatePpq();
                    }

                }
            }
        }

        getParentComponent()->repaint();
    }

    constexpr static float figmaWidth = 42.f;
    constexpr static float figmaHeight = 42.f;

private:
    CommonGUIState& cgs;
    int idx;
    bool mouseClicked = false;
    std::function<void(int, int)>swapFunc;
    Path plusIcon = Drawable::parseSVGPath("M-0.00187486 5.668H5.25413V0.412H6.74213V5.668H11.9981V7.156H6.74213V12.436H5.25413V7.156H-0.00187486V5.668Z");
public:
    ArpPreset& savedPreset;
};

//==============================================================================
/*
*/
class PresetMakerTab : public juce::Component
{
public:
    PresetMakerTab(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , clearAllListener(cgs.triggerClearAllPresets, [&] { clearAll(); repaint(); }, false)
        , presetsPushedListener(cgs.presetsPushed, [&] { resized(); repaint(); }, false)
    {
        for (int i = 0; i < 5; i++)
        {
            auto& leftComp = slots.createNew(cgs, i, [&](int a, int b) { swap(a, b); });
            addAndMakeVisible(leftComp);
        }
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();

        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto rescaled = [&](Rectangle<float> bound)
            {
                Rectangle<float> rect{ bound.getX() / figmaWidth * cW, bound.getY() / figmaHeight * cH, bound.getWidth() / figmaWidth * cW, bound.getHeight() / figmaHeight * cH };
                return rect;
            };

        auto thickness = 1.f / figmaWidth * cW;
        auto corner = 15.f / figmaHeight * cH;
        float line = 1.f / figmaWidth * cW;
        
        g.setColour(Colour(255, 255, 255).withAlpha(0.03f));
        g.fillRoundedRectangle(rescaled({0, 0, 292, 160}), corner);
        g.drawRoundedRectangle(rescaled({0, 0, 292, 160}), corner, line);

        g.setColour(Colours::white.withAlpha(0.6f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(15.f / figmaHeight * cH).withExtraKerningFactor(0.2f));
        g.drawFittedText("USER PRESETS", rescaled({ 36.f, 14.5f, 103.f, 15.f }).toNearestInt(), Justification::centred, 1);
        auto affineTransformPath = userIcon.getTransformToScaleToFit(rescaled({14.33f, 16.f, 9.33f, 9.33f}), false);
        g.fillPath(userIcon, affineTransformPath);

        g.setColour(Colour(255, 224, 101).withAlpha(0.6f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(15.f / figmaHeight * cH));
        g.drawFittedText("Drag & Collect Your Fav Presets Here", rescaled({ 12.f, 78.f, 268.f, 16.f }).toNearestInt(), Justification::centred, 1);

        // ---- BUTTONS ----------
        corner = 10.f / figmaHeight * cH;
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(16.f / figmaHeight * cH));

        //LOAD BUTTON
       
        auto loadRescaledBounds = rescaled(initBounds);
        g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
        g.fillRoundedRectangle(loadRescaledBounds.reduced(thickness), corner);

        g.setColour(Colours::white.withAlpha(0.6f));
        g.drawFittedText("INIT", loadRescaledBounds.toNearestInt(), Justification::centred, 1);
        

        //CLEAR BUTTON
        auto clearRescaledBounds = rescaled(clearBounds);
        g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
        g.fillRoundedRectangle(clearRescaledBounds.reduced(thickness), corner);

        (cgs.selPresetMakerIdx > -1)
            ? g.setColour(Colours::white.withAlpha(0.6f))
            : g.setColour(Colours::white.withAlpha(0.3f));

        float x = 90.f / figmaWidth * cW;
        float y = 49.5f / figmaHeight * cH;
        float w = 39.f / figmaWidth * cW;
        float h = 9.f / figmaHeight * cH;
        g.drawFittedText("CLEAR", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
        
        affineTransformPath = deleteIcon.getTransformToScaleToFit(rescaled({133.f, 48.8f, 8.f, 9.f}), false);
        thickness = 1.2f / figmaWidth * cW;
        
        (cgs.selPresetMakerIdx > -1)
            ? g.setColour(Colour(251, 123, 123))
            : g.setColour(Colour(251, 123, 123).withAlpha(0.42f));
        g.strokePath(deleteIcon, PathStrokeType(thickness), affineTransformPath);

        //SAVE BUTTON
        auto saveRescaledBounds = rescaled(saveBounds);

        g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
        g.fillRoundedRectangle(saveRescaledBounds.reduced(thickness), corner);

        g.setColour(Colours::white.withAlpha(0.6f));
        g.drawFittedText("SAVE PRESET", saveRescaledBounds.toNearestInt(), Justification::centred, 1);

    }

    void mouseDown(const MouseEvent& me) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();
        auto mousePosition = me.getPosition().toFloat();

        auto IsMouseInsideBounds = [&](Rectangle<float> boundsToCheck) {
            auto x = boundsToCheck.getX() / figmaWidth * cW;
            auto y = boundsToCheck.getY() / figmaHeight * cH;
            auto w = boundsToCheck.getWidth() / figmaWidth * cW;
            auto h = boundsToCheck.getHeight() / figmaHeight * cH;

            if (Rectangle<float>{ x, y, w, h }.contains(mousePosition))
                return true;
            return false;
            };

        if (IsMouseInsideBounds(initBounds))
        {
            clearAll(); //init
            repaint();
        }
        else if (IsMouseInsideBounds(saveBounds))
        {
            cgs.favTabPresetsToSave.clear();

            for (auto& favItem : slots)
                if (favItem->savedPreset.uniqueId > 0)
                    cgs.favTabPresetsToSave.push_back(favItem->savedPreset);

            if (cgs.favTabPresetsToSave.size() > 0)
                cgs.triggerSaveAsPreset++;
        }
        else if (IsMouseInsideBounds(clearBounds))
        {
            if (cgs.selPresetMakerIdx > -1)
            {
                slots[cgs.selPresetMakerIdx]->savedPreset.uniqueId = -1; //clear
                cgs.selPresetMakerIdx = -1;
            }
            repaint();
        }
        else {
            cgs.selPresetMakerIdx = -1;
            repaint();
        }
    }

    void clearAll()
    {
        for (auto& favItem : slots)
            favItem->savedPreset.uniqueId = -1;
    }

    void resized() override
    {
        using namespace EA::GUI::Scaling;

        for (int i = 0; i < slots.size(); i++)
            figmaAutoScale(this, slots[i], 17.f + (i * 54.f), 106.f, 42.f, 42.f);
    }

    void swap(int srcIdx, int destIdx)
    {
        auto& srcFavItem = slots[srcIdx];
        auto& destFavItem = slots[destIdx];

        //swapping
        ArpPreset temp;
        temp = srcFavItem->savedPreset;
        srcFavItem->savedPreset = destFavItem->savedPreset;
        destFavItem->savedPreset = temp;
    }

    void addToFav()
    {
        auto getSelPresetFromRing = [&]
            {
                if (cgs.selRing > -1 && cgs.selRing < cgs.state.oasis.size())
                    return cgs.state.oasis[cgs.selRing];
                return ArpPreset{};
            };

        for (auto& favItem : slots)
            if (favItem->savedPreset.uniqueId < 1)
            {
                favItem->savedPreset = getSelPresetFromRing();
                repaint();
                return;
            }
    }
    constexpr static float figmaWidth = 292.f;
    constexpr static float figmaHeight = 160.f;
private:
    CommonGUIState& cgs;

    EA::OwnedVector<PresetSlot>slots;

    Rectangle<float> initBounds = { 12.f, 42.f, 60.f, 24.f };
    Rectangle<float> clearBounds = { 81.f, 42.f, 72.f, 24.f };
    Rectangle<float> saveBounds = { 178.f, 42.f, 100.f, 24.f };

    Path userIcon = Drawable::parseSVGPath("M5.00016 4.99967C6.28933 4.99967 7.3335 3.95551 7.3335 2.66634C7.3335 1.37717 6.28933 0.333008 5.00016 0.333008C3.711 0.333008 2.66683 1.37717 2.66683 2.66634C2.66683 3.95551 3.711 4.99967 5.00016 4.99967ZM5.00016 6.16634C3.44266 6.16634 0.333496 6.94801 0.333496 8.49967V9.08301C0.333496 9.40384 0.595996 9.66634 0.916829 9.66634H9.0835C9.40433 9.66634 9.66683 9.40384 9.66683 9.08301V8.49967C9.66683 6.94801 6.55766 6.16634 5.00016 6.16634Z");
    Path deleteIcon = Drawable::parseSVGPath("M2 2L2.467 8.5355C2.47597 8.66152 2.53231 8.77947 2.6247 8.86564C2.71708 8.95181 2.83866 8.99981 2.965 9H7.034C7.16042 8.99994 7.28213 8.95199 7.37462 8.86581C7.46711 8.77962 7.52352 8.6616 7.5325 8.5355L8 2M5 4.5V6.5M9 2H1M3.25 2L3.522 1.184C3.58832 0.984875 3.71561 0.811665 3.88585 0.688904C4.05608 0.566143 4.26062 0.500054 4.4705 0.5H5.529C5.73896 0.499949 5.94362 0.565989 6.11395 0.688758C6.28428 0.811526 6.41165 0.984794 6.478 1.184L6.75 2");
    EA::ValueListener<int> clearAllListener;
    EA::ValueListener<int> presetsPushedListener;
};
