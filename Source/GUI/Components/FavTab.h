/*
  ==============================================================================

    FavTab.h
    Created: 4 Nov 2024 3:18:54pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "FavWindowUtils.h"

class FavTab : public juce::Component
{
public:
    FavTab(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , slotsContainer(cgs, slots)
        , filterSelector(cgs)

        , addSlotsListener(cgs.addSlots, [&] { if (cgs.addSlots > -1) { addFiveSlots(); cgs.addSlots = -1; cgs.updateFavFile(); }  }, false)
        , removeSlotsListener(cgs.removeSlots, [&] { if (cgs.removeSlots > -1) { removeFiveSlotsAtEnd(); cgs.removeSlots = -1; cgs.updateFavFile(); }  }, false)
    {
        addAndMakeVisible(filterSelector);
        slotsViewport.setViewedComponent(&slotsContainer);
        slotsViewport.setScrollBarsShown(true, false, false, false);
        addAndMakeVisible(slotsViewport);

        int maxSize = jmax(20, cgs.state.favPresets.size());
        for (int i = 0; i < maxSize; i++) 
        {
            if (i >= cgs.state.favPresets.size())
                cgs.state.favPresets.create();
            slots.createNew(cgs, i, [&](int a, int b) { swap(a, b); });
        }

        slotsContainer.updateChilds();
    }
    
    ~FavTab() override
    {
        cgs.updateFavFile();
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
        auto corner = 10.f / figmaHeight * cH;

        //bg fill
        g.setColour(Colour(255, 255, 255).withAlpha(0.02f));
        g.fillRoundedRectangle(bounds, corner);
        g.setColour(Colour(255, 255, 255).withAlpha(0.08f));
        g.drawRoundedRectangle(bounds, corner, thickness);

        g.setColour(Colours::white.withAlpha(0.6f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(15.f / figmaHeight * cH).withExtraKerningFactor(0.2f));
        g.drawFittedText("FAVOURITE PRESETS", rescaled({ 26.f, 14.5f, 140.f, 18.f }).toNearestInt(), Justification::centred, 1);

        // ---- BUTTONS ----------
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(14.f / figmaHeight * cH));

        //FILTER LABEL
        g.setColour(Colours::white.withAlpha(0.36f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(16.f / figmaHeight * cH).withExtraKerningFactor(0.01f));
        g.drawFittedText("Filter", rescaled({ 32.f, 46.5f, 40.f, 16.f }).toNearestInt(), Justification::centred, 1);

        //heart icon
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        auto affineTransformPath = heartIcon.getTransformToScaleToFit(rescaled({ 7.75f, 18.45f, 10.5f, 9.1f }), true);
        g.fillPath(heartIcon, affineTransformPath);

        //filter icon
        g.setColour(Colours::white.withAlpha(0.36f));
        affineTransformPath = presetFilterIcon.getTransformToScaleToFit(rescaled({ 15.f, 49.f, 10.f, 10.f }), true);
        g.strokePath(presetFilterIcon, PathStrokeType(1.f), affineTransformPath);


        //Displaying.. Text
        g.setColour(Colours::white.withAlpha(0.4f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(12.f / figmaHeight * cH));

        String filterText = "Displaying " + StringArray("all", "2/4", "3/4", "5/8", "7/8", "9/8")[cgs.selFilter] + " presets...";
        g.drawFittedText(filterText, rescaled({ 5.f, 74.f, 200.f, 12.f }).toNearestInt(), Justification::centredLeft, 1);
    }

    void resized() override
    {
        using namespace EA::GUI::Scaling;
        figmaAutoScale(this, filterSelector, 90.f, 46.5, 193.f, 15.f);

        float viewPortWidth = 279.f;
        float viewPortHeight = (36.f * 4) + (33.f * 3);
        figmaAutoScale(this, slotsViewport, 6.f, 105.f, viewPortWidth, viewPortHeight);

        float boxHeightRatio = 0.f;

        if (slots.size() > 0)
        {
            int rows = slots.size() / 5;
            boxHeightRatio = ((36.f * rows) + (33.f * (rows - 1))) / viewPortHeight;
        }

        int scrollthickness = PI::RoundTo::Int(5.f / viewPortWidth * slotsViewport.getWidth());
        slotsViewport.setScrollBarThickness(scrollthickness);

        scale(slotsContainer, slotsViewport.getLocalBounds().toFloat(), { 0.f, 0.f, 1.f, boxHeightRatio });
    }

    void swap(int srcIdx, int destIdx)
    {
        auto& srcFav = cgs.state.favPresets[srcIdx];
        auto& destFav = cgs.state.favPresets[destIdx];

        //Swapping
        ArpPreset temp;
        temp = srcFav;
        srcFav = destFav;
        destFav = temp;

        cgs.updateFavFile();
    }

    void addFiveSlots()
    {
        if (cgs.addSlots < (slots.size() - 5)) return;

        for (int i = 0; i < 5; i++) 
        {
            cgs.state.favPresets.create();
            slots.createNew(cgs, slots.size(), [&](int a, int b) { swap(a, b); });
        }

        slotsContainer.updateChilds();
        slotsContainer.resized();
        resized();
    }

    void removeFiveSlotsAtEnd()
    {
        if (slots.size() <= 20) return;

        for (int i = 0; i < 5; i++)
            if (cgs.state.favPresets[cgs.state.favPresets.size() - 1].uniqueId > 1)
                break;
            else 
            {
                cgs.state.favPresets.removeAt(cgs.state.favPresets.size() - 1);
                slots.removeAt(slots.size() - 1);
            }

        slotsContainer.updateChilds();
        slotsContainer.resized();
        resized();
    }

    constexpr static float figmaWidth = 292.f;
    constexpr static float figmaHeight = 358.f;
private:
    CommonGUIState& cgs;

    //components
    Viewport slotsViewport;
    SlotsContainer slotsContainer;
    EA::OwnedVector<FavSlot>slots;
    FilterSelector filterSelector;

    //listeners
    EA::ValueListener<int> addSlotsListener;
    EA::ValueListener<int> removeSlotsListener;

    //others

    Path presetFilterIcon = Drawable::parseSVGPath(EASY_OBFUS("M1.375 1.25H12.625M3.25 5H10.75M5.5 8.75H8.5"));
    Path heartIcon = Drawable::parseSVGPath(EASY_OBFUS("M7.14049 2.2493C5.22349 2.2493 3.59299 2.9378 2.44999 4.1933C1.31749 5.4353 0.750488 7.1363 0.750488 9.0188C0.750488 12.2888 2.41549 14.8943 4.53049 16.9208C6.63649 18.9383 9.28549 20.4728 11.4785 21.6203C11.6387 21.7044 11.8169 21.7485 11.9979 21.7491C12.1788 21.7496 12.3573 21.7064 12.518 21.6233C14.7125 20.4878 17.36 18.9413 19.4675 16.9133C21.5825 14.8808 23.2505 12.2663 23.2505 9.0188C23.2505 7.1288 22.6805 5.4293 21.5465 4.1873C20.402 2.9348 18.7715 2.2478 16.8605 2.2478C15.2465 2.2478 13.9115 2.8463 12.896 3.9743C12.5489 4.36519 12.2484 4.79507 12.0005 5.2553C11.7526 4.79507 11.4521 4.36519 11.105 3.9743C10.0895 2.8463 8.75449 2.2493 7.14049 2.2493Z"));
};