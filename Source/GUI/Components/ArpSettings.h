/*
  ==============================================================================

    ArpSettings.h
    Created: 11 Oct 2024 3:33:38pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class NoteCountSlider : public Slider, public Timer
{
public:
    NoteCountSlider(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , notesCountListener(*cgs.state.params.notesCount, [&] { setValue(cgs.state.params.notesCount, dontSendNotification); cgs.repaintDropsVisualizer++; }, false)
    {
        setSliderStyle(Slider::SliderStyle::LinearVertical);
        setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        setLookAndFeel(nullptr);
        setSliderSnapsToMousePosition(false);
        setDoubleClickReturnValue(true, 7.f);

        setRange({ 1.f, 48.f }, 1.f);
        setValue(cgs.state.params.notesCount, dontSendNotification);
        onValueChange = [&]
            {
                cgs.state.params.notesCount->beginChangeGesture();
                cgs.state.params.notesCount.set(int(getValue()));
                cgs.state.params.notesCount->endChangeGesture();
                cgs.state.createDrops();

                if (cgs.selectedPreset.uniqueId > 0)
                    cgs.selectedPreset.notesCount = String(cgs.state.params.notesCount);

                startTimer(300);
            };
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f;
        float y = 0.f;
        float w = 48.f / figmaWidth * cW;
        float h = 24.f / figmaHeight * cH;
        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f)); // Background color
        g.fillRoundedRectangle(x, y, w, h, corner);
    
        x = 8.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 34.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        String sliderValue = String(static_cast<int>(getValue()));
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText(sliderValue, (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }

    void timerCallback() override
    {
        cgs.updateHistory++;
        cgs.state.eaPreset.setDirty(true);
        stopTimer();
    }

    void mouseDown(const MouseEvent& me) override
    {
        setMouseCursor(MouseCursor::UpDownResizeCursor);
        Slider::mouseDown(me);
    }

    void mouseUp(const MouseEvent& me) override
    {
        setMouseCursor(MouseCursor::NormalCursor);
        Slider::mouseUp(me);
    }

    constexpr static float figmaWidth = 48.f;
    constexpr static float figmaHeight = 24.f;
    
private:
    CommonGUIState& cgs;
    EA::Audio::ParamListener notesCountListener;
};

class GlobalOffsetSlider : public Slider, public Timer
{
public:
    GlobalOffsetSlider(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , globalOffsetListener(*cgs.state.params.globalOffset, [&] { setValue(cgs.state.params.globalOffset.get(), dontSendNotification); cgs.repaintOasis++; }, true)
    {
        setSliderStyle(Slider::SliderStyle::LinearVertical);
        setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        setLookAndFeel(nullptr);
        setSliderSnapsToMousePosition(false);
        setDoubleClickReturnValue(true, 0.f);

        setRange({ 0.f, 1.f }, 0.001f);
        onValueChange = [&] 
            {
                cgs.state.params.globalOffset->beginChangeGesture();
                cgs.state.params.globalOffset.set(getValue());
                cgs.state.params.globalOffset->endChangeGesture();

                updateSelOasis();
                startTimer(300); 
            };
    }

    void updateSelOasis()
    {
        if (cgs.selRing > -1 && cgs.selRing < cgs.state.oasis.size())
        {
            auto globalOffAsStr = String(State::round_to<float>(cgs.state.params.globalOffset));

            auto& presetToUpdate = cgs.state.oasis[cgs.selRing];

            if (presetToUpdate.uniqueId < 1)
                presetToUpdate.uniqueId = cgs.fromGUI.randomBetween(10000, 999999);

            presetToUpdate.globalOffset = globalOffAsStr;
            presetToUpdate.updatePpq();
        }
    }
    void timerCallback() override
    {
        cgs.state.eaPreset.setDirty(true);
        cgs.updateHistory++;
        stopTimer();
    }
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f;
        float y = 0.f;
        float w = 48.f / figmaWidth * cW;
        float h = 24.f / figmaHeight * cH;
        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f)); // Background color
        g.fillRoundedRectangle(x, y, w, h, corner);
    
        x = 8.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 34.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
        int val = int(jmap(cgs.state.params.globalOffset.get(), 0.f, 1.f, 0.f, 100.f));
        g.drawFittedText(String(val) + "%", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }

    void mouseDown(const MouseEvent& me) override
    {
        setMouseCursor(MouseCursor::UpDownResizeCursor);
        Slider::mouseDown(me);
    }

    void mouseUp(const MouseEvent& me) override
    {
        setMouseCursor(MouseCursor::NormalCursor);
        Slider::mouseUp(me);
    }

    constexpr static float figmaWidth = 48.f;
    constexpr static float figmaHeight = 24.f;
    
private:
    CommonGUIState& cgs;

    EA::Audio::ParamListener globalOffsetListener;
};

class BarsTextBox : public ComboBox
{
public:
    BarsTextBox(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
        setLookAndFeel(nullptr);
        setColour(ComboBox::ColourIds::backgroundColourId, Colour(217, 217, 217));
        setColour(ComboBox::ColourIds::textColourId, Colours::black);

        StringArray displayLoopLengthSets{ "1/4x", "1/2x", "1x", "2x", "4x" };
        addItemList(displayLoopLengthSets, 1);

        onChange = [&]
        {
            int selectedIndex = getSelectedItemIndex();
            if (selectedIndex >= 0 && selectedIndex < loopLengthSets.size())
            {
                cgs.state.loopLength.store(loopLengthSets[selectedIndex].getIntValue());
                if (cgs.selectedPreset.uniqueId > 0)
                    cgs.selectedPreset.loopLength = String(int(cgs.state.loopLength));
            }
            repaint();
            cgs.state.eaPreset.setDirty(true);
            cgs.updateHistory++;
        };
        setSelectedItemIndex(loopLengthSets.indexOf(String(int(cgs.state.loopLength)), true), dontSendNotification);
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f;
        float y = 0.f;
        float w = 48.f / figmaWidth * cW;
        float h = 24.f / figmaHeight * cH;
        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f)); // Background color
        g.fillRoundedRectangle(x, y, w, h, corner);
    
        x = 8.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 34.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText(getText(), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }

    constexpr static float figmaWidth = 48.f;
    constexpr static float figmaHeight = 24.f;
    
private:
    CommonGUIState& cgs;
    StringArray loopLengthSets{ "16", "8", "4", "2", "1"};
};

class GateSlider : public Slider, public Timer
{
public:
    GateSlider(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , gateListener(*cgs.state.params.gate, [&] { setValue(cgs.state.params.gate.get(), dontSendNotification); }, false)
    {
        setSliderStyle(Slider::SliderStyle::LinearVertical);
        setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        setLookAndFeel(nullptr);
        setSliderSnapsToMousePosition(false);
        setDoubleClickReturnValue(true, 0.1f);

        setRange({ 0.01f, 1.f }, 0.01f);
        setValue(cgs.state.params.gate.get(), dontSendNotification);
        onValueChange = [&]
            {
                cgs.state.params.gate->beginChangeGesture();
                cgs.state.params.gate.set(getValue());
                cgs.state.params.gate->endChangeGesture();

                startTimer(300);
            };
    }

    void timerCallback() override
    {
        cgs.state.eaPreset.setDirty(true);
        cgs.updateHistory++;
        stopTimer();
    }
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f;
        float y = 0.f;
        float w = 48.f / figmaWidth * cW;
        float h = 24.f / figmaHeight * cH;
        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f)); // Background color
        g.fillRoundedRectangle(x, y, w, h, corner);
    
        x = 8.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 34.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
        String valueToShow = String(roundToInt(cgs.state.params.gate.get() * 100.f)) + "%";
        g.drawFittedText(valueToShow, (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }

    void mouseDown(const MouseEvent& me) override
    {
        setMouseCursor(MouseCursor::UpDownResizeCursor);
        Slider::mouseDown(me);
    }

    void mouseUp(const MouseEvent& me) override
    {
        setMouseCursor(MouseCursor::NormalCursor);
        Slider::mouseUp(me);
    }

    constexpr static float figmaWidth = 48.f;
    constexpr static float figmaHeight = 24.f;
    
private:
    CommonGUIState& cgs;
    EA::Audio::ParamListener gateListener;
};

class ArpSettings : public juce::Component
{
public:
    ArpSettings(CommonGUIState& cgsToUse);

    void paint (juce::Graphics&) override;
    void resized() override;

    constexpr static float figmaWidth = 281.f;
    constexpr static float figmaHeight = 81.f;
private:
    CommonGUIState& cgs;
    
    NoteCountSlider noteCountSlider;
    GlobalOffsetSlider globalOffsetSlider;
    BarsTextBox barsTextBox;
    GateSlider gateSlider;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ArpSettings)
};
