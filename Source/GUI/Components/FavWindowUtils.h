/*
  ==============================================================================

    FavWindowUtils.h
    Created: 4 Nov 2024 3:18:04pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "JuceHeader.h"
#include "../../Shared/CommonGUIState.h"

class FavSlot : public Component, public juce::DragAndDropTarget
{
public:
    FavSlot(CommonGUIState& cgsToUse, int idxToUse, std::function<void(int, int)> swapFuncToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
        , swapFunc(std::move(swapFuncToUse))
    {
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        g.setFont(Custom::Fonts::jetBrainsBold().withHeight(cH * 0.75f));
        auto thickness = 1.f / figmaHeight * cH;
        float x, y, h, w;

        if (cgs.state.favPresets[idx].uniqueId > 1)
        {
            if (cgs.selFavIdx == idx)
                g.setColour(Colour(255, 224, 101).withAlpha(0.7f));
            else if (cgs.selFilter == 0 || cgs.selFilter == cgs.state.favPresets[idx].groupId)
                g.setColour(Colour(12, 14, 15).withAlpha(0.7f));
            else
                g.setColour(Colour(12, 14, 15).withAlpha(0.3f));
            
            g.fillEllipse(bounds.reduced(thickness));

            //border
            if (cgs.selFavIdx == idx)
            {
                g.setColour(Colour(166, 75, 63));
                g.drawEllipse(bounds.reduced(thickness * 2.5f), thickness * 3.f);
            }
            else
            {
                (cgs.selFilter == 0 || cgs.selFilter == cgs.state.favPresets[idx].groupId)
                    ? g.setColour(Colour(248, 178, 22).withAlpha(0.5f))
                    : g.setColour(Colour(248, 178, 22).withAlpha(0.2f));

                g.drawEllipse(bounds.reduced(thickness), thickness);
            }
            
            //Miniature visualizer
            if (cgs.selFavIdx == idx)
                g.setColour(Colours::black);
            else if (cgs.selFilter == 0 || cgs.selFilter == cgs.state.favPresets[idx].groupId)
                g.setColour(Colour(255, 224, 101));
            else
                g.setColour(Colour(255, 224, 101).withAlpha(0.3f));

            int size = cgs.state.favPresets[idx].notesCount.getIntValue();

            auto visualizerWidth = cW / 2.f;
            auto visualizerXOffset = visualizerWidth / 2.f;
            float dimension = visualizerWidth / size;

            auto visualizerHeight = cH / 2.f;
            auto visualizerYOffset = visualizerHeight / 2.f;

            for (int j = 0; j < size; j++)
            {
                x = visualizerXOffset + (j * dimension);
                y = visualizerYOffset + (cgs.state.favPresets[idx].getPpq(j) * visualizerHeight);
                g.fillEllipse(x, y, dimension, dimension);
            }
        }
        else {
            g.setColour(Colour(54, 58, 58));
            g.fillEllipse(bounds);
            g.setColour(Colours::white.withAlpha(0.3f));
            g.drawEllipse(bounds.reduced(thickness), thickness);

            x = 13.f / figmaWidth * cW;
            y = 12.f / figmaHeight * cH;
            w = 10.f / figmaWidth * cW;
            h = 10.f / figmaHeight * cH;
            g.setColour(Colour(255, 224, 101).withAlpha(0.7f));
            auto affineTransformPath = plusIcon.getTransformToScaleToFit(x, y, w, h, false);
            g.fillPath(plusIcon, affineTransformPath);
        }
    }

    void itemDropped(const SourceDetails& src) override
    {
        int srcId = src.description[0];  // 100::Preset browser, 101::FavTab, 102::PresetMaker
        int srcIdx = src.description[1];

        if (srcId == 100)
        {
            cgs.state.favPresets[idx] = cgs.state.oasis[srcIdx];
            cgs.addSlots = idx;
            cgs.updateHistory++;
        }
        else if (srcId == 101)
        {
            swapFunc(srcIdx, idx);
            cgs.updateHistory++;
        }
        else if (srcId == 102)
            return;

        getParentComponent()->repaint();
    }

    void itemDragEnter(const SourceDetails&) override {}
    void itemDragMove(const SourceDetails&) override {}
    void itemDragExit(const SourceDetails&) override {}
    bool isInterestedInDragSource(const SourceDetails&) override { return true; }
    bool shouldDrawDragImageWhenOver() override { return true; }

    void mouseDrag(const MouseEvent&) override
    {
        if (cgs.state.favPresets[idx].uniqueId < 1) return;
        if (cgs.selFilter > 0 && cgs.selFilter != cgs.state.favPresets[idx].groupId) return;

        auto parent = juce::DragAndDropContainer::findParentDragContainerFor(this);
        var srcDetails;
        srcDetails.insert(0, 101);
        srcDetails.insert(1, idx);
        if (parent != nullptr)
            parent->startDragging(srcDetails, this, ScaledImage{}, false);
    }

    void mouseUp(const MouseEvent& me) override
    {
        if (cgs.selFilter > 0 && cgs.selFilter != cgs.state.favPresets[idx].groupId) return;

        if (!me.mouseWasDraggedSinceMouseDown())
        {
            if (me.mods.isRightButtonDown())
            {
                cgs.state.favPresets[idx].uniqueId = -1;
                cgs.removeSlots++;
                cgs.updateHistory++;
            }
            else if (cgs.state.favPresets[idx].uniqueId > 1) //selecting this preset
            {
                cgs.selFavIdx = idx;
                cgs.selRing = -1;
                cgs.selPresetMakerIdx = -1;
                cgs.updateHistory++;
                cgs.state.eaPreset.setDirty(true);
                cgs.selectedPreset = cgs.state.favPresets[idx];
                cgs.updateGUIFromPreset(cgs.selectedPreset);
                findParentComponentOfClass<Component>()->findParentComponentOfClass<Component>()->findParentComponentOfClass<Component>()->findParentComponentOfClass<Component>()->getParentComponent()->repaint();
            }
            else //adding preset here from Rings
            {
                if (cgs.selRing > -1 && cgs.selRing < cgs.state.oasis.size()) 
                {
                    cgs.state.favPresets[idx] = cgs.state.oasis[cgs.selRing];
                    cgs.addSlots = idx;
                    cgs.updateHistory++;
                }
            }
        }
        getParentComponent()->repaint();
    }

    constexpr static float figmaWidth = 36.f;
    constexpr static float figmaHeight = 36.f;

private:
    CommonGUIState& cgs;
    int idx;
    std::function<void(int, int)>swapFunc;
    Path plusIcon = Drawable::parseSVGPath("M-0.00187486 5.668H5.25413V0.412H6.74213V5.668H11.9981V7.156H6.74213V12.436H5.25413V7.156H-0.00187486V5.668Z");
};

//==============================================================================
/*
*/
class SlotsContainer : public juce::Component
{
public:
    SlotsContainer(CommonGUIState& cgsToUse, EA::OwnedVector<FavSlot>& slotsToUse)
        : cgs(cgsToUse)
        , slots(slotsToUse)
    {
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();

        float x, y;
        
        float w = 36.f / figmaWidth * cW;
        float h = 9.f / figmaWidth * cW;
        
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(9.f / figmaWidth * cW).withExtraKerningFactor(0.2f));
        g.setColour(Colours::white.withAlpha(0.4f));

        for (int i = 0; i < slots.size(); ++i)
        {
            x = (13.5f + ((i % 5) * 54.f)) / figmaWidth * cW;
            y = (42.f + (69.f * (i / 5))) / figmaWidth * cW;
        
            g.drawFittedText("#" + juce::String(i + 1), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
        }
    }
    void resized() override
    {
        auto parentBounds = getParentComponent()->getBoundsInParent().toFloat();
        auto parentWidth = parentBounds.getWidth();
        auto parentHeight = parentBounds.getHeight();

        float w = 36.f / figmaWidth * parentWidth;
        float h = 36.f / figmaHeight * parentHeight;

        for (int i = 0; i < slots.size(); i++)
        {
            float x = (13.5f + ((i % 5) * 54.f)) / figmaWidth * parentWidth;

            float y = ((i / 5) * 69.f) / figmaHeight * parentHeight;

            EA::GUI::Scaling::setTransformedBounds(*slots[i], { x, y, w, h });
        }
    }

    void updateChilds()
    {
        for (auto& slot : slots)
            addAndMakeVisible(slot);
    }

    constexpr static float figmaWidth = 279.f;
    constexpr static float figmaHeight = (36.f * 4) + (33.f * 3);

private:
    CommonGUIState& cgs;
    EA::OwnedVector<FavSlot>& slots;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SlotsContainer)
};

class FilterSelector : public Component
{
public:
    FilterSelector(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {}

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

        g.setColour(Colours::white.withAlpha(1.f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(14.f / figmaHeight * cH));

        
        for (int i = 0; i < filterBounds.size(); i++)
        {
            auto rFilterBounds = rescaled(filterBounds[i]);
            if (cgs.selFilter == i)
            {
                g.setColour(Colour(255, 224, 101).withAlpha(0.3f));
                g.fillRoundedRectangle(rFilterBounds, 3.f);

                g.setColour(Colour(255, 224, 101));
            }
            g.drawFittedText(StringArray{ "ALL","2/4","3/4", "5/8", "7/8","9/8" } [i] , rFilterBounds.toNearestInt(), Justification::centred, 1);

            if (cgs.selFilter == i)
                g.setColour(Colours::white.withAlpha(1.f));
        }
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

        for (int i = 0; i < filterBounds.size(); i++)
        {
            if (IsMouseInsideBounds(filterBounds[i]))
            {
                cgs.selFilter = i;

                if(cgs.selFilter != 0)
                    if(cgs.selFavIdx > -1 && cgs.selFavIdx < cgs.state.favPresets.size())
                        if(cgs.state.favPresets[cgs.selFavIdx].groupId != cgs.selFilter)
                            cgs.selFavIdx = -1;
                    
                getParentComponent()->repaint();
                break;
            }
        }
    }
    constexpr static float figmaWidth = 193.f;
    constexpr static float figmaHeight = 15.f;

private:
    CommonGUIState& cgs;

    EA::Vector<Rectangle<float>> filterBounds
    {
        { 0.f, 0.f, 28.f, 15.f }
        ,{ 32.f, 0.f, 28.f, 15.f }
        ,{ 64.f, 0.f, 28.f, 15.f }
        ,{ 96.f, 0.f, 28.f, 15.f }
        ,{ 128.f, 0.f, 28.f, 15.f }
        ,{ 160.f, 0.f, 28.f, 15.f }
    };
};
