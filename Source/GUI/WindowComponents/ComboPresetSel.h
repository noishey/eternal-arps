/*
  ==============================================================================

    ComboPresetSel.h
    Created: 25 Sep 2024 3:12:29pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================

class ComboPresetSel : public juce::ComboBox
{
public:
    ComboPresetSel(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , comboIdListener(cgs.state.comboId, [&] { comboDefinition(); }, false)
    {
        if (cgs.state.init)
        {
            cgs.state.init = false;
            File file = cgs.state.comboPreset.getPresetsDirs()["Combo"] / "03 - HarpNHarp.comboPreset";
            cgs.state.currentPreset = "03 - HarpNHarp";
            EA::Presets::Helpers::loadFile(cgs.state.comboPreset, file);
        }
        
        comboDefinition();
        onChange = [&] { onChangeFunc(); };
        
        setTextWhenNothingSelected("Custom");
    }
    
    void comboDefinition()
    {
        clear();
        PopupMenu subMenu;
        auto* menu = getRootMenu();
        auto presets = cgs.state.comboPreset.getPresetsDirs()["Combo"].findChildFiles(2, false, "*.comboPreset");
        presets.sort();
        numPresets = presets.size();
        int i = 1;
        for (auto& preset : presets)
        {
            PopupMenu::Item item (preset.getFileNameWithoutExtension());
            if (item.text == cgs.state.currentPreset)
            {
                cgs.state.comboId = i - 1;
                cgs.state.currentPreset = "";
            }
            item.action = [&, preset]
            {
                presetToLoad = preset;
            };
            item.setID(i);
            subMenu.addItem(item);
            i++;
        }
        
        PopupMenu::MenuItemIterator iter (subMenu, false);
        while (iter.next())
            menu->addItem(iter.getItem());
        
        setSelectedItemIndex(cgs.state.comboId);
    }
    
    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto currHeight = bounds.getHeight();
        auto currWidth = bounds.getWidth();

        // Text
        float h = 14.f / figmaHeight * currHeight;
        g.setColour(Colour(243, 209, 82));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h));
        
        String text = getText().fromFirstOccurrenceOf("- ", false, false);
        if (text.isEmpty()) text = getTextWhenNothingSelected();
        g.drawFittedText(text, getLocalBounds(), Justification::centred, 1);
        
        // Arrows
        float x = 18.5f / figmaWidth * currWidth;
        float y = 12.f / figmaHeight * currHeight;
        float w = 9.f / figmaWidth * currWidth;
        h = 9.f / figmaHeight * currHeight;
        AffineTransform transform = leftArrow.getTransformToScaleToFit(x, y, w, h, true);
        g.setColour(Colour(243, 209, 82).withAlpha(0.6f));
        g.fillPath(leftArrow, transform);
        
        x = 215.5f / figmaWidth * currWidth;
        transform = rightArrow.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(rightArrow, transform);
    }
    
    void onChangeFunc()
    {
        if (getSelectedItemIndex() != cgs.state.comboId)
        {
            cgs.state.comboId = getSelectedItemIndex();
            EA::Presets::Helpers::loadFile(cgs.state.comboPreset, presetToLoad);
            cgs.state.comboPresetChanged++;
            cgs.hostChanged++;
        }
    }
    
    void mouseDown(const MouseEvent& me) override
    {
        if (!isEnabled())
            return;
        auto bounds = getLocalBounds().toFloat();
        float width = bounds.getWidth();
        float x1 = 26.5f / figmaWidth * width;
        float x2 = 215.5f / figmaWidth * width;
        
        if (me.getMouseDownX() < x1) setPrevPreset();
        else if (me.getMouseDownX() > x2) setNextPreset();
        else ComboBox::mouseDown(me);
    }
    
    void setPrevPreset()
    {
        int idx = cgs.state.comboId;
        idx--;
        if (idx < 0)
            idx = numPresets - 1;
        
        setIndex(idx);
    }
    
    void setNextPreset()
    {
        int idx = cgs.state.comboId;
        idx++;
        if (idx >= numPresets)
            idx = 0;
        
        setIndex(idx);
    }
    
    void setIndex(int idx)
    {
        auto* menu = getRootMenu();
        PopupMenu::MenuItemIterator iter(*menu);
        while(iter.next())
        {
            auto item = iter.getItem();
            if (item.itemID == idx + 1)
                juce::MessageManager::callAsync(item.action);
        }
        setSelectedItemIndex(idx);
    }
    
    constexpr static float figmaWidth = 242.f;
    constexpr static float figmaHeight = 30.f;
    
    CommonGUIState& cgs;
    File presetToLoad;
    int numPresets = 0;
    EA::ValueListener<int> comboIdListener;
    Path leftArrow = Drawable::parseSVGPath("M0.646329 3.85416C0.552593 3.7604 0.499935 3.63324 0.499935 3.50066C0.499935 3.36808 0.552593 3.24092 0.646329 3.14716L3.47483 0.31866C3.52095 0.270905 3.57612 0.232814 3.63713 0.206609C3.69813 0.180405 3.76374 0.166611 3.83013 0.166035C3.89652 0.165458 3.96236 0.178109 4.02381 0.203249C4.08525 0.228389 4.14108 0.265516 4.18803 0.312462C4.23497 0.359409 4.2721 0.415235 4.29724 0.476683C4.32238 0.538131 4.33503 0.603971 4.33445 0.67036C4.33388 0.73675 4.32008 0.80236 4.29388 0.863362C4.26767 0.924364 4.22958 0.979536 4.18183 1.02566L1.70683 3.50066L4.18183 5.97566C4.27291 6.06996 4.3233 6.19626 4.32217 6.32736C4.32103 6.45846 4.26844 6.58387 4.17574 6.67657C4.08303 6.76927 3.95763 6.82186 3.82653 6.823C3.69543 6.82414 3.56913 6.77374 3.47483 6.68266L0.646329 3.85416Z");
    Path rightArrow = Drawable::parseSVGPath("M4.35367 3.85416C4.44741 3.7604 4.50006 3.63324 4.50006 3.50066C4.50006 3.36808 4.44741 3.24092 4.35367 3.14716L1.52517 0.31866C1.47905 0.270905 1.42388 0.232814 1.36287 0.206609C1.30187 0.180405 1.23626 0.166611 1.16987 0.166035C1.10348 0.165458 1.03764 0.178109 0.976195 0.203249C0.914746 0.228389 0.85892 0.265516 0.811974 0.312462C0.765028 0.359409 0.727901 0.415235 0.702761 0.476683C0.67762 0.538131 0.664969 0.603971 0.665546 0.67036C0.666123 0.73675 0.679916 0.80236 0.706121 0.863362C0.732325 0.924364 0.770416 0.979536 0.818171 1.02566L3.29317 3.50066L0.818171 5.97566C0.727092 6.06996 0.676695 6.19626 0.677834 6.32736C0.678974 6.45846 0.731558 6.58387 0.824262 6.67657C0.916966 6.76927 1.04237 6.82186 1.17347 6.823C1.30457 6.82414 1.43087 6.77374 1.52517 6.68266L4.35367 3.85416Z");
private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ComboPresetSel)
};
