/*
  ==============================================================================

    NoteOutputSettings.h
    Created: 10 Oct 2024 5:48:42pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class RootNoteMenu : public ComboBox
{
public:
    RootNoteMenu(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    {
        setColour(ComboBox::ColourIds::backgroundColourId, Colour(217, 217, 217));
        setColour(ComboBox::ColourIds::textColourId, Colour(255, 255, 255).withAlpha(0.54f));
        addItemList({ "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }, 1);
        onChange = [&]
            {
                if (cgs.fromGUI.mode == 2)
                    cgs.fromGUI.sQRootLive = getSelectedItemIndex();
                else
                    cgs.fromGUI.sQRootSeq = getSelectedItemIndex();

                cgs.pushFromGUItoProcessor();
                cgs.updateHistory++;
                repaint();
            };

        setGUI();
    }
    
    void setGUI()
    {
        (cgs.fromGUI.mode == 2)
            ? setSelectedItemIndex(cgs.fromGUI.sQRootLive, dontSendNotification)
            : setSelectedItemIndex(cgs.fromGUI.sQRootSeq, dontSendNotification);
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 60.f / figmaWidth * cW;
        float h = 24.f / figmaHeight * cH;
        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        x = 13.5f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 18.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText(getText(), (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
        
        x = 37.17f / figmaWidth * cW;
        y = 10.17f / figmaHeight * cH;
        w = 7.66f / figmaWidth * cW;
        h = 4.83f / figmaHeight * cH;
        auto affineTransformPath = arrowIcon.getTransformToScaleToFit(x, y, w, h, false);
        g.fillPath(arrowIcon, affineTransformPath);
    }
    
    constexpr static float figmaWidth = 60.f;
    constexpr static float figmaHeight = 24.f;
private:
    CommonGUIState& cgs;
    
    Path arrowIcon = Drawable::parseSVGPath("M3.85367 3.85318C3.75991 3.94692 3.63275 3.99958 3.50017 3.99958C3.36759 3.99958 3.24044 3.94692 3.14667 3.85318L0.318172 1.02468C0.270416 0.97856 0.232325 0.923388 0.206121 0.862386C0.179916 0.801384 0.166123 0.735774 0.165546 0.669384C0.164969 0.602994 0.17762 0.537155 0.202761 0.475706C0.227901 0.414258 0.265028 0.358432 0.311974 0.311486C0.35892 0.264539 0.414746 0.227413 0.476194 0.202272C0.537643 0.177132 0.603482 0.164481 0.669872 0.165058C0.736262 0.165635 0.801872 0.179428 0.862874 0.205632C0.923876 0.231837 0.979048 0.269928 1.02517 0.317683L3.50017 2.79268L5.97517 0.317683C6.06947 0.226604 6.19577 0.176207 6.32687 0.177346C6.45797 0.178485 6.58338 0.23107 6.67608 0.323774C6.76878 0.416478 6.82137 0.541884 6.82251 0.672983C6.82365 0.804081 6.77325 0.930382 6.68217 1.02468L3.85367 3.85318Z");
};

class ScaleQuantizeMenu : public ComboBox
{
public:
    ScaleQuantizeMenu(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    {
        setColour(ComboBox::ColourIds::backgroundColourId, Colour(217, 217, 217));
        setColour(ComboBox::ColourIds::textColourId, Colour(255, 255, 255).withAlpha(0.54f));
        
        for (int i = 0; i < intervalNames.size(); i++)
        {
            addItem(intervalNames[i], i + 1);
            if(i == 0)
                getRootMenu()->addSeparator();
            else if ((i + 1) % 18 == 0)
                getRootMenu()->addColumnBreak();
        }
        
        onChange = [&]
            {
                if (cgs.fromGUI.mode == 2)
                    cgs.fromGUI.sQIntervalsLive = cgs.sQIntervalSets[getSelectedItemIndex()];
                else
                    cgs.fromGUI.sQIntervalsSeq = cgs.sQIntervalSets[getSelectedItemIndex()];
                
                cgs.pushFromGUItoProcessor();
                cgs.updateHistory++;
                getParentComponent()->getParentComponent()->repaint();
            };

        setGUI();
    }
    
    void setGUI()
    {
        if(cgs.fromGUI.mode == 2)
            setSelectedItemIndex(cgs.findIndexOf(cgs.sQIntervalSets, cgs.fromGUI.sQIntervalsLive), dontSendNotification);
        else
            setSelectedItemIndex(cgs.findIndexOf(cgs.sQIntervalSets, cgs.fromGUI.sQIntervalsSeq), dontSendNotification);
    }

    void paint(Graphics& g)
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 96.f / figmaWidth * cW;
        float h = 24.f / figmaHeight * cH;
        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        x = 10.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 65.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.01f));

        (getSelectedItemIndex() == -1)
            ? g.drawFittedText("Custom*", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1, 1.f)
            : g.drawFittedText(getText(), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1, 1.f);
        
        x = 79.f / figmaWidth * cW;
        y = 10.17f / figmaHeight * cH;
        w = 7.66f / figmaWidth * cW;
        h = 4.83f / figmaHeight * cH;
        auto affineTransformPath = arrowIcon.getTransformToScaleToFit(x, y, w, h, false);
        g.fillPath(arrowIcon, affineTransformPath);
    }
    
    constexpr static float figmaWidth = 96.f;
    constexpr static float figmaHeight = 24.f;
private:
    CommonGUIState& cgs;

    
    Path arrowIcon = Drawable::parseSVGPath("M3.85367 3.85318C3.75991 3.94692 3.63275 3.99958 3.50017 3.99958C3.36759 3.99958 3.24044 3.94692 3.14667 3.85318L0.318172 1.02468C0.270416 0.97856 0.232325 0.923388 0.206121 0.862386C0.179916 0.801384 0.166123 0.735774 0.165546 0.669384C0.164969 0.602994 0.17762 0.537155 0.202761 0.475706C0.227901 0.414258 0.265028 0.358432 0.311974 0.311486C0.35892 0.264539 0.414746 0.227413 0.476194 0.202272C0.537643 0.177132 0.603482 0.164481 0.669872 0.165058C0.736262 0.165635 0.801872 0.179428 0.862874 0.205632C0.923876 0.231837 0.979048 0.269928 1.02517 0.317683L3.50017 2.79268L5.97517 0.317683C6.06947 0.226604 6.19577 0.176207 6.32687 0.177346C6.45797 0.178485 6.58338 0.23107 6.67608 0.323774C6.76878 0.416478 6.82137 0.541884 6.82251 0.672983C6.82365 0.804081 6.77325 0.930382 6.68217 1.02468L3.85367 3.85318Z");
    
    StringArray intervalNames{ "Chromatic", "Major", "Minor", "Maj Triad", "Maj 7", "Maj Dominant", "Maj 6th", "Maj 9th", "Maj Add 9", "Maj Augmented",
            "Minor Triad", "Min 7th", "Min Maj 7th", "Min 6th", "Min 9th", "Min Add 9", "Min Augmented", "Blues", "Dorian", "Mixolydian", "Phrygian", "Lydian", "Locrian", "Harmonic Minor", "Melodic Minor", "Pentatonic Maj", "Dim Half", "Dim Whole", "Augmented", "Roumanian Min", "Gypsy", "Diatonic", "Eight tone", "Enigmatic", "Algerian", "Arabian", "Balinese", "Byzantine",
            "Chinese", "Egyptian", "Hindu", "Hirajoshi", "HungarianGypsy", "Japanese A", "Japanese B", "Persian",
            "Prometheus", "6 tone Symetical", "Super Locrian", "WholeTone", "Diminished", "Half Dim", "Octatonic(h-w)", "Octatonic(w-h)"
    };
};

class NoteQuantizeMenu : public ComboBox
{
public:
    NoteQuantizeMenu()
    {
        setColour(ComboBox::ColourIds::backgroundColourId, Colour(217, 217, 217));
        setColour(ComboBox::ColourIds::textColourId, Colour(255, 255, 255).withAlpha(0.54f));
        addItemList({"1/64"}, 1);
        onChange = [&] {
            //logic to be written
            repaint();
            };
        //setSelectedItemIndex(rootNoteIntervalSets.getIndexOf(cgs.state.sQRoot), dontSendNotification);
    }
    
    void paint(Graphics& g)
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 59.f / figmaWidth * cW;
        float h = 24.f / figmaHeight * cH;
        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        x = 6.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 32.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText(getText(), (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
        
        x = 43.67f / figmaWidth * cW;
        y = 10.17f / figmaHeight * cH;
        w = 7.66f / figmaWidth * cW;
        h = 4.83f / figmaHeight * cH;
        auto affineTransformPath = arrowIcon.getTransformToScaleToFit(x, y, w, h, false);
        g.fillPath(arrowIcon, affineTransformPath);
    }

    constexpr static float figmaWidth = 59.f;
    constexpr static float figmaHeight = 24.f;
private:
    Vector<int> rootNoteIntervalSets{ 1/64 }; // to be added
    Path arrowIcon = Drawable::parseSVGPath("M3.85367 3.85318C3.75991 3.94692 3.63275 3.99958 3.50017 3.99958C3.36759 3.99958 3.24044 3.94692 3.14667 3.85318L0.318172 1.02468C0.270416 0.97856 0.232325 0.923388 0.206121 0.862386C0.179916 0.801384 0.166123 0.735774 0.165546 0.669384C0.164969 0.602994 0.17762 0.537155 0.202761 0.475706C0.227901 0.414258 0.265028 0.358432 0.311974 0.311486C0.35892 0.264539 0.414746 0.227413 0.476194 0.202272C0.537643 0.177132 0.603482 0.164481 0.669872 0.165058C0.736262 0.165635 0.801872 0.179428 0.862874 0.205632C0.923876 0.231837 0.979048 0.269928 1.02517 0.317683L3.50017 2.79268L5.97517 0.317683C6.06947 0.226604 6.19577 0.176207 6.32687 0.177346C6.45797 0.178485 6.58338 0.23107 6.67608 0.323774C6.76878 0.416478 6.82137 0.541884 6.82251 0.672983C6.82365 0.804081 6.77325 0.930382 6.68217 1.02468L3.85367 3.85318Z");
};

class NoteQuantizeSlider : public Slider
{
public:
    NoteQuantizeSlider()
    {
        setSliderStyle(Slider::SliderStyle::LinearBar);
        setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        setLookAndFeel(nullptr);

        setRange({ 0.f, 100.f }, 1.f);
        onValueChange = [&]
            {
            };
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f;
        float y = 0.f;
        float w = 61.f / figmaWidth * cW;
        float h = 24.f / figmaHeight * cH;
        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f)); // Background color
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        // Drawing the filled portion of the slider based on current value
        float sliderValueRatio = float((getValue() - getMinimum()) / (getMaximum() - getMinimum())); // Calculate the ratio of fill
        float fillWidth = sliderValueRatio * w; // Width based on current value
        g.setColour(Colour(255, 224, 101).withAlpha(0.6f));
        g.fillRoundedRectangle(x, y, fillWidth, h, corner);

        x = 14.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 34.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        String sliderValue = String(static_cast<int>(getValue())) + "%";
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText(sliderValue, (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    }

    constexpr static float figmaWidth = 61.f;
    constexpr static float figmaHeight = 24.f;
    
private:
};

class NoteOutputSettings : public juce::Component
{
public:
    NoteOutputSettings(CommonGUIState& cgsToUse);

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown(const MouseEvent& me) override;

    constexpr static float figmaWidth = 281.f;
    constexpr static float figmaHeight = 84.f;
    CommonGUIState& cgs;
    //Scale Filter
    RootNoteMenu rootNoteMenu;
    ScaleQuantizeMenu scaleQuantizeMenu;
    
private:
    //Quantize Settings
    //NoteQuantizeMenu quantizeMenu;
    //NoteQuantizeSlider quantizeSlider;
    Path keyBoardIcon = Drawable::parseSVGPath(EASY_OBFUS("M1 9C0.725 9 0.489667 8.90217 0.294 8.7065C0.0983334 8.51083 0.000333333 8.27533 0 8V1C0 0.725 0.098 0.489667 0.294 0.294C0.49 0.0983334 0.725333 0.000333333 1 0H8C8.275 0 8.5105 0.098 8.7065 0.294C8.9025 0.49 9.00033 0.725333 9 1V8C9 8.275 8.90217 8.5105 8.7065 8.7065C8.51083 8.9025 8.27533 9.00033 8 9H1ZM1 8H2.625V5.75H2.5C2.35833 5.75 2.23967 5.702 2.144 5.606C2.04833 5.51 2.00033 5.39133 2 5.25V1H1V8ZM6.375 8H8V1H7V5.25C7 5.39167 6.952 5.5105 6.856 5.6065C6.76 5.7025 6.64133 5.75033 6.5 5.75H6.375V8ZM3.375 8H5.625V5.75H5.5C5.35833 5.75 5.23967 5.702 5.144 5.606C5.04833 5.51 5.00033 5.39133 5 5.25V1H4V5.25C4 5.39167 3.952 5.5105 3.856 5.6065C3.76 5.7025 3.64133 5.75033 3.5 5.75H3.375V8Z"));
    
    EA::ValueListener<int>menuGUIUpdatesListener;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NoteOutputSettings)
};
