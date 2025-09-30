/*
  ==============================================================================

    MultiNoteInputsTab.h
    Created: 27 Sep 2024 11:24:03am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "JuceHeader.h"

//============================================================================
//============================================================================
class InputTypeMenu : public ComboBox
{
public:
    InputTypeMenu()
    {
    }
    
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        float x = 0.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 146.f / figmaWidth * cW;
        float h = 24.f / figmaHeight * cH;
        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        x = 13.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 100.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText(getText(), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
        
        x = 125.67f / figmaWidth * cW;
        y = 10.17f / figmaHeight * cH;
        w = 7.66f / figmaWidth * cW;
        h = 4.83f / figmaHeight * cH;
        auto affineTransformPath = arrowIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(arrowIcon, affineTransformPath);
    }
    
    constexpr static float figmaWidth = 146.f;
    constexpr static float figmaHeight = 24.f;
private:
    Path arrowIcon = Drawable::parseSVGPath("M3.85367 3.85318C3.75991 3.94692 3.63275 3.99958 3.50017 3.99958C3.36759 3.99958 3.24044 3.94692 3.14667 3.85318L0.318172 1.02468C0.270416 0.97856 0.232325 0.923388 0.206121 0.862386C0.179916 0.801384 0.166123 0.735774 0.165546 0.669384C0.164969 0.602994 0.17762 0.537155 0.202761 0.475706C0.227901 0.414258 0.265028 0.358432 0.311974 0.311486C0.35892 0.264539 0.414746 0.227413 0.476194 0.202272C0.537643 0.177132 0.603482 0.164481 0.669872 0.165058C0.736262 0.165635 0.801872 0.179428 0.862874 0.205632C0.923876 0.231837 0.979048 0.269928 1.02517 0.317683L3.50017 2.79268L5.97517 0.317683C6.06947 0.226604 6.19577 0.176207 6.32687 0.177346C6.45797 0.178485 6.58338 0.23107 6.67608 0.323774C6.76878 0.416478 6.82137 0.541884 6.82251 0.672983C6.82365 0.804081 6.77325 0.930382 6.68217 1.02468L3.85367 3.85318Z");
};

//============================================================================
//============================================================================
class InputsLengthMenu : public ComboBox
{
public:
    InputsLengthMenu()
    {
    }

    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();

        float corner = 11.f / figmaWidth * cW;
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f));
        g.fillRoundedRectangle(bounds, corner);

        float x = 10.f / figmaWidth * cW;
        float y = 4.f / figmaHeight * cH;
        float w = 45.f / figmaWidth * cW;
        float h = 16.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.9f));
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(14.f / figmaHeight * cH).withExtraKerningFactor(0.01f));
        g.drawFittedText(getText(), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);

        x = 64.f / figmaWidth * cW;
        y = 10.5f / figmaHeight * cH;
        w = 6.f / figmaWidth * cW;
        h = 3.f / figmaHeight * cH;
        auto affineTransformPath = arrowIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(arrowIcon, affineTransformPath);
    }

    constexpr static float figmaWidth = 83.f;
    constexpr static float figmaHeight = 24.f;
private:
    Path arrowIcon = Drawable::parseSVGPath("M3.85367 3.85318C3.75991 3.94692 3.63275 3.99958 3.50017 3.99958C3.36759 3.99958 3.24044 3.94692 3.14667 3.85318L0.318172 1.02468C0.270416 0.97856 0.232325 0.923388 0.206121 0.862386C0.179916 0.801384 0.166123 0.735774 0.165546 0.669384C0.164969 0.602994 0.17762 0.537155 0.202761 0.475706C0.227901 0.414258 0.265028 0.358432 0.311974 0.311486C0.35892 0.264539 0.414746 0.227413 0.476194 0.202272C0.537643 0.177132 0.603482 0.164481 0.669872 0.165058C0.736262 0.165635 0.801872 0.179428 0.862874 0.205632C0.923876 0.231837 0.979048 0.269928 1.02517 0.317683L3.50017 2.79268L5.97517 0.317683C6.06947 0.226604 6.19577 0.176207 6.32687 0.177346C6.45797 0.178485 6.58338 0.23107 6.67608 0.323774C6.76878 0.416478 6.82137 0.541884 6.82251 0.672983C6.82365 0.804081 6.77325 0.930382 6.68217 1.02468L3.85367 3.85318Z");
};

//============================================================================
//============================================================================
class MultiIntervalBox : public Component, public juce::DragAndDropTarget
{
public:
    MultiIntervalBox(CommonGUIState& cgsToUse, int setIdxToUse, int intervalIdxToUse)
        : cgs(cgsToUse)
        , setIdx(setIdxToUse)
        , intervalIdx(intervalIdxToUse)
    {
    }
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cH = bounds.getHeight();

        if (cgs.fromGUI.multiNoteInputs[setIdx][intervalIdx].mute)
        {
            g.setColour(Colour(46, 43, 25));
            g.fillRoundedRectangle(bounds.reduced(1.f), 3.f / figmaHeight * cH);

            g.setColour(Colours::white.withAlpha(0.6f));
            g.setFont(Custom::Fonts::satoshiRegular().withHeight(11.f / figmaHeight * cH));
            g.drawFittedText(String(cgs.fromGUI.multiNoteInputs[setIdx][intervalIdx].interval), bounds.toNearestInt(), Justification::centred, 1);
        }
        else {
            g.setColour(Colour(46, 43, 25).withAlpha(0.5f));
            g.fillRoundedRectangle(bounds.reduced(1.f), 3.f / figmaHeight * cH);

            g.setColour(Colours::white.withAlpha(0.2f));
            g.setFont(Custom::Fonts::satoshiRegular().withHeight(11.f / figmaHeight * cH));
            g.drawFittedText(String(cgs.fromGUI.multiNoteInputs[setIdx][intervalIdx].interval), bounds.toNearestInt(), Justification::centred, 1);
        }
    }
    void mouseUp(const MouseEvent& me) override
    {
        if (me.mouseWasDraggedSinceMouseDown()) return;
        cgs.fromGUI.multiNoteInputs[setIdx][intervalIdx].mute = !cgs.fromGUI.multiNoteInputs[setIdx][intervalIdx].mute;
        cgs.pushFromGUItoProcessor();
        cgs.updateHistory++;
        repaint();
    }

    void mouseDrag(const MouseEvent&) override
    {
        auto parent = juce::DragAndDropContainer::findParentDragContainerFor(this);
        var srcDetails;
        srcDetails.insert(0, setIdx);
        srcDetails.insert(1, intervalIdx);
        if (parent != nullptr)
            parent->startDragging(srcDetails, this, ScaledImage{}, false);
    }

    void itemDropped(const SourceDetails& src) override
    {
        int srcSetIdx = src.description[0];
        if (srcSetIdx != setIdx) return;

        int srcIntervalIdx = src.description[1];
        if (srcIntervalIdx == intervalIdx) return;

        //swap
        Input temp;
        temp << cgs.fromGUI.multiNoteInputs[srcSetIdx][srcIntervalIdx];
        cgs.fromGUI.multiNoteInputs[srcSetIdx][srcIntervalIdx] << cgs.fromGUI.multiNoteInputs[setIdx][intervalIdx];
        cgs.fromGUI.multiNoteInputs[setIdx][intervalIdx] << temp;

        cgs.pushFromGUItoProcessor();
        cgs.updateHistory++;
        getParentComponent()->repaint();
    }

    void itemDragEnter(const SourceDetails&) override {}
    void itemDragMove(const SourceDetails&) override {}
    void itemDragExit(const SourceDetails&) override {}
    bool isInterestedInDragSource(const SourceDetails&) override { return true; }
    bool shouldDrawDragImageWhenOver() override { return true; }

    constexpr static float figmaWidth = 15.f;
    constexpr static float figmaHeight = 14.f;

private:
    CommonGUIState& cgs;
    int setIdx;
    int intervalIdx;
};

//============================================================================
class MultiNotePresetSlot : public Component, public juce::DragAndDropTarget
{
public:
    MultiNotePresetSlot(CommonGUIState& cgsToUse, int idxToSet)
        : cgs(cgsToUse)
        , idx(idxToSet)
    {

    }
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto thickness = 1.f / figmaHeight * cH;
        float x, y, h, w;

        if(idx < cgs.fromGUI.multiInputPresets.size() && cgs.fromGUI.multiInputPresets[idx].uniqueId > 1)
        {
            g.setColour(Colour(255, 224, 101).withAlpha(0.7f));
            g.fillEllipse(bounds.reduced(thickness));

            //Miniature visualizer
            g.setColour(Colours::black);
            int size = cgs.fromGUI.multiInputPresets[idx].notesCount.getIntValue();
            auto r = (cW / size) / 4.f;

            h = w = (r * 2);

            auto visualizerHeight = cH / 2.f;
            auto visualizerYOffset = visualizerHeight / 2.f;
            for (int j = 0; j < size; j++)
            {
                x = r + (j * (r + w));
                y = visualizerYOffset + (cgs.fromGUI.multiInputPresets[idx].getPpq(j) * visualizerHeight);
                g.fillEllipse(x, y, w, h);
            }
        }
        else {
            g.setFont(Custom::Fonts::jetBrainsBold().withHeight(cH * 0.75f));
            g.setColour(Colours::white.withAlpha(0.3f));
            g.drawEllipse(bounds.reduced(thickness), thickness);

            g.setColour(Colour(255, 224, 101).withAlpha(0.7f));
            g.drawFittedText("+", bounds.toNearestInt(), Justification::centred, 1);
        }
    }

    void mouseUp(const MouseEvent& me) override
    {
        if (!me.mouseWasDraggedSinceMouseDown())
        {
            if (me.mods.isRightButtonDown())
                cgs.fromGUI.multiInputPresets[idx].uniqueId = -1;
            else
            {
                if (cgs.fromGUI.multiInputPresets[idx].uniqueId < 1) //selecting this preset
                {
                    if (cgs.selRing > -1 && cgs.selRing < cgs.state.oasis.size()) {
                        cgs.fromGUI.canUpdateOffsetsFromPreset = true;
                        cgs.fromGUI.multiInputPresets[idx] = cgs.state.oasis[cgs.selRing];
                    }
                }
            }
            cgs.pushFromGUItoProcessor();
            cgs.updateHistory++;
        }
        getParentComponent()->repaint();
    }

    void itemDropped(const SourceDetails& src) override
    {
        int srcId = src.description[0];  // 100::Preset browser, 101::FavTab, 102::PresetMaker
        int srcIdx = src.description[1];

        if (srcId == 100)
        {
            if (srcIdx < cgs.state.oasis.size())
            {
                cgs.fromGUI.multiInputPresets[idx] = cgs.state.oasis[srcIdx];
                cgs.pushFromGUItoProcessor();
                cgs.updateHistory++;
            }
            
            getParentComponent()->repaint();
        }
    }

    void itemDragEnter(const SourceDetails&) override {}
    void itemDragMove(const SourceDetails&) override {}
    void itemDragExit(const SourceDetails&) override {}
    bool isInterestedInDragSource(const SourceDetails&) override { return true; }
    bool shouldDrawDragImageWhenOver() override { return true; }

    constexpr static float figmaWidth = 30.f;
    constexpr static float figmaHeight = 30.f;
private:
    CommonGUIState& cgs;
    int idx;
};

//============================================================================
class MultiNoteRowMenu : public ComboBox
{
public:
    MultiNoteRowMenu()
    {
    }
    
    void paint(Graphics &g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float cW = bounds.getWidth();
        float cH = bounds.getHeight();
        
        //bg fill
        g.setColour(Colour(180, 159, 76).withAlpha(0.06f));
        g.fillRoundedRectangle(bounds, 11.f / figmaWidth * cW);
        
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        
        //left arrow icon
        float x = 8.f / figmaWidth * cW;;
        float y = 8.f / figmaHeight * cH;
        float w = 5.f / figmaWidth * cW;
        float h = 8.f / figmaHeight * cH;
        auto affineTransformPath = leftArrowIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(leftArrowIcon, affineTransformPath);

        //right arrow icon
        x = 99.f / figmaWidth * cW;
        affineTransformPath = rightArrowIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(rightArrowIcon, affineTransformPath);

        //text
        x = 17.f / figmaWidth * cW;
        w = 78.f / figmaWidth * cW;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(13.f / figmaWidth * cW).withExtraKerningFactor(0.01f));
        g.drawFittedText(getText(), (int)x, 0, (int)w, int(cH), Justification::centred, 1);
    }
    
    void mouseDown(const MouseEvent& me) override
    {
        auto cW = (float)getWidth();
        
        if (me.x < 17.f / figmaWidth * cW)
            setPrev();
        else if (me.x > 95.f / figmaWidth * cW)
            setNext();
        else
            ComboBox::mouseDown(me);
    }
    void setPrev()
    {
        int prevIdx = getSelectedItemIndex() - 1;
        if (prevIdx < 0)
            prevIdx = getNumItems() - 1;

        setSelectedItemIndex(prevIdx);
    }
    void setNext()
    {
        int nextIdx = getSelectedItemIndex() + 1;
        if (nextIdx == getNumItems())
            nextIdx = 0;

        setSelectedItemIndex(nextIdx);
    }
    constexpr static float figmaWidth = 112.f;
    constexpr static float figmaHeight = 24.f;
private:
    Path leftArrowIcon = Drawable::parseSVGPath("M0.220225 5.53124C0.079622 5.39059 0.000635624 5.19986 0.000635624 5.00099C0.000635624 4.80212 0.079622 4.61139 0.220225 4.47074L4.46298 0.22799C4.53216 0.156357 4.61492 0.0992203 4.70642 0.0599136C4.79792 0.0206068 4.89634 -8.2883e-05 4.99592 -0.000948245C5.09551 -0.00181361 5.19427 0.0171629 5.28644 0.0548735C5.37861 0.0925842 5.46235 0.148274 5.53277 0.218694C5.60319 0.289113 5.65888 0.372852 5.69659 0.465024C5.7343 0.557196 5.75328 0.655956 5.75241 0.755541C5.75155 0.855125 5.73086 0.95354 5.69155 1.04504C5.65224 1.13655 5.59511 1.2193 5.52348 1.28849L1.81098 5.00099L5.52348 8.71349C5.66009 8.85494 5.73569 9.04439 5.73398 9.24104C5.73227 9.43769 5.6534 9.6258 5.51434 9.76485C5.37528 9.90391 5.18717 9.98279 4.99053 9.9845C4.79388 9.9862 4.60443 9.91061 4.46298 9.77399L0.220225 5.53124Z");

    Path rightArrowIcon = Drawable::parseSVGPath("M5.77977 5.53124C5.92038 5.39059 5.99936 5.19986 5.99936 5.00099C5.99936 4.80212 5.92038 4.61139 5.77977 4.47074L1.53702 0.22799C1.46784 0.156357 1.38508 0.0992203 1.29358 0.0599136C1.20208 0.0206068 1.10366 -8.2883e-05 1.00408 -0.000948245C0.904491 -0.00181361 0.805732 0.0171629 0.71356 0.0548735C0.621387 0.0925842 0.537648 0.148274 0.467228 0.218694C0.396809 0.289113 0.341119 0.372852 0.303408 0.465024C0.265698 0.557196 0.246722 0.655956 0.247587 0.755541C0.248452 0.855125 0.269142 0.95354 0.308449 1.04504C0.347755 1.13655 0.404892 1.2193 0.476525 1.28849L4.18902 5.00099L0.476525 8.71349C0.339906 8.85494 0.26431 9.04439 0.266019 9.24104C0.267728 9.43769 0.346604 9.6258 0.48566 9.76485C0.624717 9.90391 0.812826 9.98279 1.00947 9.9845C1.20612 9.9862 1.39557 9.91061 1.53702 9.77399L5.77977 5.53124Z");
};

//============================================================================
//============================================================================
class MultiNoteInputRow : public Component
{
public:
    MultiNoteInputRow(CommonGUIState& cgsToUse, int idxToUse)
        : cgs(cgsToUse)
        , idx(idxToUse)
        
    {
        setupComps();
    }

    void setupComps()
    {
        noteInputMenu.reset();
        intervalBoxes.clear();
        presetSlot.reset();

        if (idx < cgs.fromGUI.multiNoteInputs.size())
        {
            //1. Menu
            noteInputMenu = new MultiNoteRowMenu();
            auto menu = noteInputMenu.get();

            for (int i = 0; i < cgs.inputIntervalSets.size(); i++)
            {
                menu->addItem(cgs.inputIntervalSets[i].first, i + 1);
                if (i > 0 && ((i + 1) % 20 == 0))
                    menu->getRootMenu()->addColumnBreak();
            }

            menu->onChange = [&]
                {
                    int selIdx = noteInputMenu->getSelectedItemIndex();
                    NoteInputSet tempSet;
                    intervalBoxes.clear();

                    for (int i = 0; i < cgs.inputIntervalSets[selIdx].second.size(); i++)
                    {
                        tempSet.push_back({ cgs.inputIntervalSets[selIdx].second[i], true }); //updating State
                        auto& interval = intervalBoxes.createNew(cgs, idx, i); //updating GUI
                        addAndMakeVisible(interval);
                    }

                    cgs.fromGUI.multiNoteInputs[idx] = tempSet;
                    cgs.pushFromGUItoProcessor();
                    cgs.updateHistory++;
                    resized();
                };

            menu->setSelectedItemIndex(findIndexOfSelNoteInputs(), dontSendNotification);
            addAndMakeVisible(menu);

            //2. Boxes
            for (int i = 0; i < cgs.fromGUI.multiNoteInputs[idx].size(); i++) {
                auto& interval = intervalBoxes.createNew(cgs, idx, i);
                addAndMakeVisible(interval);
            }

            //3. Preset Slot
            presetSlot = new MultiNotePresetSlot(cgs, idx);
            addAndMakeVisible(presetSlot);
        }

    }
    
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();   
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto w = 10.f / figmaWidth * cW;

        float corner = 18.f / figmaWidth * cW;

        //background fill
        g.setColour(Colour(255, 224, 101).withAlpha(0.03f));
        g.fillRoundedRectangle(bounds.reduced(1.f), corner);

        //border line
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRoundedRectangle(bounds.reduced(1.f), corner, 1.f / figmaWidth * cW);

        //idx
        g.setColour(Colours::white.withAlpha(0.3f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(18.f / figmaHeight * cH));
        g.drawFittedText(String(idx + 1), int(9.f / figmaWidth * cW), 0, (int)w, (int)cH, Justification::centred, 1);

        if (idx >= cgs.fromGUI.multiNoteInputs.size())
        {
            //empty
            g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(36.f / figmaHeight * cH));
            g.drawFittedText("+", bounds.toNearestInt(), Justification::centred, 1);
        }
        else {
            //filled
            if (cgs.fromGUI.multiSeqEnabled && idx == cgs.state.noteInputIdx) {
                g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
                g.drawRoundedRectangle(bounds.reduced(1.f), corner, 2.f / figmaWidth * cW);
            }

            if (idx == cgs.selInputRowIdx) {
                g.setColour(Colour(255, 224, 101).withAlpha(0.5f));
                g.drawRoundedRectangle(bounds.reduced(1.f), corner, 2.f / figmaWidth * cW);
            }
        }
    }

    void resized() override
    {
        using namespace EA::GUI::Scaling;
        if (noteInputMenu != nullptr)
            figmaAutoScale(this, noteInputMenu, 26.f, 17.f, 112.f, 24.f);;

        for (int i = 0; i < intervalBoxes.size(); i++) 
        {
            float x = 156.f + ((i % 4) * (18.f + 6.f));
            float y = (i < 4) ? 10.f : 32.f;

            figmaAutoScale(this, intervalBoxes[i], x, y, 18.f, 16.f);
        }

        if(presetSlot != nullptr)
            figmaAutoScale(this, presetSlot, 257.f, 14.f, 30.f, 30.f);;
    }
    
    int findIndexOfSelNoteInputs()
    {
        for (int i = 0; i < cgs.inputIntervalSets.size(); i++)
        {
            if (cgs.inputIntervalSets[i].second.size() != cgs.fromGUI.multiNoteInputs[idx].size()) continue;

            int count = 0;
            for (int j = 0; j < cgs.inputIntervalSets[i].second.size(); j++)
            {
                if (cgs.inputIntervalSets[i].second.contains(cgs.fromGUI.multiNoteInputs[idx][j].interval))
                    count++;
                else
                    break;
            }

            if (count == cgs.inputIntervalSets[i].second.size())
                return i;
        }

        return -1;
    }

    void mouseDown(const MouseEvent&) override
    {
        if (idx < cgs.fromGUI.multiNoteInputs.size())
        {
            cgs.selInputRowIdx = idx;
            getParentComponent()->repaint();
        }
        else
            cgs.addNewInputsRow++;
    }
    constexpr static float figmaWidth = 296.f;
    constexpr static float figmaHeight = 58.f;

private:
    CommonGUIState& cgs;
    LookAndFeel_V3 lnf;

    int idx;
    EA::OwningPointer<MultiNoteRowMenu> noteInputMenu;
    EA::OwnedVector<MultiIntervalBox> intervalBoxes;
    EA::OwningPointer<MultiNotePresetSlot> presetSlot;
};

//============================================================================
//============================================================================
class ModeStateSwitch : public Component
{
public:
    ModeStateSwitch(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
    }
    
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();
        
        float x = 90.f / figmaWidth * cW;
        float y = 5.f / figmaHeight * cH;
        float w = 14.f / figmaWidth * cW;
        float h = 14.f / figmaHeight * cH;
        float corner = 10.f / figmaHeight * cH;
        float line = 1.f / figmaWidth * cW;
        
        g.setColour(Colour(180, 159, 76).withAlpha(0.09f));
        g.fillRoundedRectangle(getLocalBounds().toFloat(), corner);
        g.setColour(Colour(15, 19, 18));
        x = 65.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 35.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;
        corner = 7.f / figmaHeight * cH;
        g.fillRoundedRectangle(x, y, w, h, corner);
        g.setColour(Colour(255, 255, 255).withAlpha(0.25f));
        g.drawRoundedRectangle(x, y, w, h, corner, line);
        
        if (cgs.fromGUI.multiSeqEnabled)
        {
            x = 86.f / figmaWidth * cW;
            y = 7.f / figmaHeight * cH;
            w = 10.f / figmaWidth * cW;
            h = 10.f / figmaHeight * cH;
            g.setColour(Colour(180, 159, 76));
            g.fillEllipse(x, y, w, h);
            
            x = 73.f / figmaWidth * cW;
            y = 6.5f / figmaHeight * cH;
            w = 10.f / figmaWidth * cW;
            h = 11.5f / figmaHeight * cH;
            g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h));
            g.setColour(Colour(255, 255, 255).withAlpha(0.4f));
            g.drawFittedText("ON", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
        }
        else
        {
            g.setColour(Colour(255, 255, 255).withAlpha(0.4f));
            x = 69.f / figmaWidth * cW;
            y = 7.f / figmaHeight * cH;
            w = 10.f / figmaWidth * cW;
            h = 10.f / figmaHeight * cH;
            g.fillEllipse(x, y, w, h);
            
            x = 81.5f / figmaWidth * cW;
            y = 6.5f / figmaHeight * cH;
            w = 15.f / figmaWidth * cW;
            h = 11.5f / figmaHeight * cH;
            g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h));
            g.drawFittedText("OFF", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
        }
        
        x = 10.f / figmaWidth * cW;
        y = 5.f / figmaHeight * cH;
        w = 48.f / figmaWidth * cW;
        h = 15.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.72f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h));
        g.drawFittedText("SEQUENCE", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    }
    
    void mouseDown(const MouseEvent&) override
    {
        cgs.fromGUI.multiSeqEnabled = !cgs.fromGUI.multiSeqEnabled;

        if (cgs.fromGUI.multiSeqEnabled)
        {
            cgs.selRing = -1;
            cgs.fromGUI.canUpdateOffsetsFromPreset = true;
        }
        cgs.pushFromGUItoProcessor();

        getParentComponent()->repaint();
        cgs.repaintOasis++;
        
        repaint();
    }
    
    constexpr static float figmaWidth = 110.f;
    constexpr static float figmaHeight = 24.f;
private:
    CommonGUIState& cgs;

    Path playIcon = Drawable::parseSVGPath("M21.4086 9.35258C23.5305 10.5065 23.5305 13.4935 21.4086 14.6474L8.59662 21.6145C6.53435 22.736 4 21.2763 4 18.9671L4 5.0329C4 2.72368 6.53435 1.26402 8.59661 2.38548L21.4086 9.35258Z");
    Path stopIcon = Drawable::parseSVGPath("M5.92 24.096q0 0.832 0.576 1.408t1.44 0.608h16.128q0.832 0 1.44-0.608t0.576-1.408v-16.16q0-0.832-0.576-1.44t-1.44-0.576h-16.128q-0.832 0-1.44 0.576t-0.576 1.44v16.16z");
};
//============================================================================
//============================================================================

class MultiNoteInputsTab : public Component
{
public:
    MultiNoteInputsTab(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , modeStateSwitch(cgs)

        , selNoteInputListener(cgs.state.noteInputIdx, [&] { repaint();  }, false)
        , addRowListener(cgs.addNewInputsRow, [&] { addRow();  }, false)
    {
        addAndMakeVisible(modeStateSwitch);

        //Inputs Changer menu
        inputsChangerMenu.addItemList({ "play", "time" }, 1);
        inputsChangerMenu.onChange = [&]
            {
                cgs.fromGUI.changeInputsSource = inputsChangerMenu.getSelectedItemIndex();
                cgs.pushFromGUItoProcessor();

                setupLengthMenu();
                resized();
            };
        
        inputsChangerMenu.setSelectedItemIndex(cgs.fromGUI.changeInputsSource, dontSendNotification);
        EA::GUI::Utils::addAndMakeVisible(this, inputsChangerMenu);

        setupLengthMenu();

        //input cards
        for (int i = 0; i < 4; i++)
        {
            auto& item = rows.createNew(cgs, i);
            addAndMakeVisible(item);
        }
    }
    void setupLengthMenu()
    {
        if (cgs.fromGUI.changeInputsSource == 1)
        {
            inputsLengthMenu.create<InputsLengthMenu>();
            inputsLengthMenu->addItemList({ "1/4 BAR","1/2 BAR", "1 BAR", "2 BARS" }, 1);
            inputsLengthMenu->onChange = [&]
                {
                    int selIdx = inputsLengthMenu->getSelectedItemIndex();

                    if (selIdx == 0)
                        cgs.fromGUI.seqInputslength = 0.25f;
                    else if (selIdx == 1)
                        cgs.fromGUI.seqInputslength = 0.5f;
                    else if (selIdx == 2)
                        cgs.fromGUI.seqInputslength = 1.f;
                    else if (selIdx == 3)
                        cgs.fromGUI.seqInputslength = 2.f;
                    
                    cgs.pushFromGUItoProcessor();
                };
            addAndMakeVisible(inputsLengthMenu);
            inputsLengthMenu->setSelectedItemIndex(Vector<float>{0.25f, 0.5f, 1.f, 2.f}.getIndexOf(cgs.fromGUI.seqInputslength), dontSendNotification);
        }
        else
            inputsLengthMenu.reset();

    }
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto rescaled = [&](Rectangle<float> bound) {
                Rectangle<float> rect{ bound.getX() / figmaWidth * cW, bound.getY() / figmaHeight * cH, bound.getWidth() / figmaWidth * cW, bound.getHeight() / figmaHeight * cH };
                return rect;
            };
        
        //label
        g.setColour(Colours::white.withAlpha(0.42f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(14.f / figmaHeight * cH));
        g.drawFittedText("CHANGE ON", rescaled({ 27.f, 12.f, 96.f, 16.f }).toNearestInt(), Justification::centred, 1);

        //CLEAR BUTTON
        auto clearButtonBounds = rescaled(clearButton);
        g.setColour(Colour(255, 224, 101).withAlpha(0.6f));
        if (cgs.selInputRowIdx > -1)
            g.drawFittedText("CLEAR", clearButtonBounds.toNearestInt(), Justification::centred, 1);
        else
            g.drawFittedText("RESET", clearButtonBounds.toNearestInt(), Justification::centred, 1);
    }

    void mouseDown(const MouseEvent& m) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto mousePosition = m.getPosition();
        auto IsMouseInsideBounds = [&](Rectangle<float> boundsToCheck) {
            auto x = boundsToCheck.getX() / figmaWidth * cW;
            auto y = boundsToCheck.getY() / figmaHeight * cH;
            auto w = boundsToCheck.getWidth() / figmaWidth * cW;
            auto h = boundsToCheck.getHeight() / figmaHeight * cH;

            if (Rectangle<int>{ (int)x, (int)y, (int)w, (int)h }.contains(mousePosition))
                return true;
            return false;
            };
        
        if (IsMouseInsideBounds(clearButton)) 
        {
            //CLEAR
            if (cgs.selInputRowIdx > -1)
            {
                if ((cgs.fromGUI.multiNoteInputs.size() > 1) && cgs.fromGUI.multiNoteInputs.size() > cgs.selInputRowIdx)
                {
                    cgs.fromGUI.multiNoteInputs.removeAt(cgs.selInputRowIdx);

                    if (cgs.selInputRowIdx < cgs.fromGUI.multiInputPresets.size())
                        cgs.fromGUI.multiInputPresets.removeAt(cgs.selInputRowIdx);

                    cgs.pushFromGUItoProcessor();
                    cgs.updateHistory++;

                    for (auto& row : rows)
                    {
                        row->setupComps();
                        row->resized();
                    }
                }

                cgs.selInputRowIdx = -1;
                repaint();
            }
            else
            {
                //RESET
                bool reset = false;

                for (int i = cgs.fromGUI.multiNoteInputs.size(); i > 0; i--)
                {
                    reset = true;
                    cgs.fromGUI.multiNoteInputs.removeAt(i);
                    cgs.fromGUI.multiInputPresets.removeAt(i);

                    cgs.pushFromGUItoProcessor();
                    cgs.updateHistory++;
                }

                if (reset)
                    for (auto& row : rows)
                    {
                        row->setupComps();
                        row->resized();
                    }
                repaint();
            }
        }
        else
        {
            cgs.selInputRowIdx = -1;
            repaint();
        }
    }

    void addRow() {
        if (cgs.fromGUI.multiNoteInputs.size() < 4)
            cgs.fromGUI.multiNoteInputs.create(true);

        if (cgs.fromGUI.multiInputPresets.size() < 4)
            cgs.fromGUI.multiInputPresets.create();
        
        cgs.pushFromGUItoProcessor();
        cgs.updateHistory++;

        for (auto& row : rows) 
        {
            row->setupComps();
            row->resized();
        }
        repaint();
    }
    void resized() override
    {
        using namespace EA::GUI::Scaling;
        figmaAutoScale(this, inputsChangerMenu, 141.f, 8.f, 146.f, 24.f);
        figmaAutoScale(this, modeStateSwitch, 10.f, 40.5f, 110.f, 24.f);

        if(inputsLengthMenu != nullptr)
            figmaAutoScale(this, inputsLengthMenu, 141.f, 40.5f, 83.f, 24.f);

        for (int i = 0; i < rows.size(); i++)
            figmaAutoScale(this, rows[i], 9.f, 75 + (i * (58.f + 18.f)), 296.f, 58.f);
    }

    constexpr static float figmaWidth = 314.f;
    constexpr static float figmaHeight = 400.f;

private:
    CommonGUIState& cgs;
    LookAndFeel_V3 lnf;

    InputTypeMenu inputsChangerMenu;
    ModeStateSwitch modeStateSwitch;
    OwningPointer<InputsLengthMenu> inputsLengthMenu;

    Rectangle<float> clearButton = { 246.f,50.f, 60.f, 13.f };

    OwnedVector<MultiNoteInputRow> rows;


    EA::ValueListener<int> selNoteInputListener;
    EA::ValueListener<int> addRowListener;
};
