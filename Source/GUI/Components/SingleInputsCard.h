/*
  ==============================================================================

    SingleInputsCard.h
    Created: 15 Oct 2024 10:18:45am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include "JuceHeader.h"
#include "../../Shared/CommonGUIState.h"

class NoteInputsMenu : public ComboBox
{
public:
    NoteInputsMenu()
    {
    }
    
    void paint(Graphics& g) override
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

        //right arrow Icon
        x = 125.f / figmaWidth * cW;
        affineTransformPath = rightArrowIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(rightArrowIcon, affineTransformPath);

        //text
        x = 21.f / figmaWidth * cW;
        w = 96.f / figmaWidth * cW;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(16.f / figmaHeight * cH).withExtraKerningFactor(0.01f));
        g.drawFittedText(getText(), (int)x, 0, (int)w, (int)cH, Justification::centred, 1);
    }
    
    void mouseDown(const MouseEvent& me) override
    {
        auto cW = (float)getWidth();

        if (me.x < 21.f / figmaWidth * cW)
            setPrev();
        else if (me.x > 117.f / figmaWidth * cW)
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
    constexpr static float figmaWidth = 138.f;
    constexpr static float figmaHeight = 24.f;
private:
    Path leftArrowIcon = Drawable::parseSVGPath("M0.220225 5.53124C0.079622 5.39059 0.000635624 5.19986 0.000635624 5.00099C0.000635624 4.80212 0.079622 4.61139 0.220225 4.47074L4.46298 0.22799C4.53216 0.156357 4.61492 0.0992203 4.70642 0.0599136C4.79792 0.0206068 4.89634 -8.2883e-05 4.99592 -0.000948245C5.09551 -0.00181361 5.19427 0.0171629 5.28644 0.0548735C5.37861 0.0925842 5.46235 0.148274 5.53277 0.218694C5.60319 0.289113 5.65888 0.372852 5.69659 0.465024C5.7343 0.557196 5.75328 0.655956 5.75241 0.755541C5.75155 0.855125 5.73086 0.95354 5.69155 1.04504C5.65224 1.13655 5.59511 1.2193 5.52348 1.28849L1.81098 5.00099L5.52348 8.71349C5.66009 8.85494 5.73569 9.04439 5.73398 9.24104C5.73227 9.43769 5.6534 9.6258 5.51434 9.76485C5.37528 9.90391 5.18717 9.98279 4.99053 9.9845C4.79388 9.9862 4.60443 9.91061 4.46298 9.77399L0.220225 5.53124Z");

    Path rightArrowIcon = Drawable::parseSVGPath("M5.77977 5.53124C5.92038 5.39059 5.99936 5.19986 5.99936 5.00099C5.99936 4.80212 5.92038 4.61139 5.77977 4.47074L1.53702 0.22799C1.46784 0.156357 1.38508 0.0992203 1.29358 0.0599136C1.20208 0.0206068 1.10366 -8.2883e-05 1.00408 -0.000948245C0.904491 -0.00181361 0.805732 0.0171629 0.71356 0.0548735C0.621387 0.0925842 0.537648 0.148274 0.467228 0.218694C0.396809 0.289113 0.341119 0.372852 0.303408 0.465024C0.265698 0.557196 0.246722 0.655956 0.247587 0.755541C0.248452 0.855125 0.269142 0.95354 0.308449 1.04504C0.347755 1.13655 0.404892 1.2193 0.476525 1.28849L4.18902 5.00099L0.476525 8.71349C0.339906 8.85494 0.26431 9.04439 0.266019 9.24104C0.267728 9.43769 0.346604 9.6258 0.48566 9.76485C0.624717 9.90391 0.812826 9.98279 1.00947 9.9845C1.20612 9.9862 1.39557 9.91061 1.53702 9.77399L5.77977 5.53124Z");
};

class SingleIntervalBox : public Component, public juce::DragAndDropTarget
{
public:
    SingleIntervalBox(CommonGUIState& cgsToUse, int intervalIdxToUse)
        : cgs(cgsToUse)
        , intervalIdx(intervalIdxToUse)
    {
    }
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cH = bounds.getHeight();

        String label = "";

        if (cgs.state.playheadPlaying.load())
        {
            int interval = 0;
            if (cgs.state.rootNotes.size() > 0)
                interval = cgs.state.rootNotes[cgs.state.rootNotes.size() - 1];

            auto noteInterval = (interval + cgs.fromGUI.singleNoteInputs[intervalIdx].interval) % 12;

            label = StringArray{ "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }[noteInterval];
        }
        else
            label = String(cgs.fromGUI.singleNoteInputs[intervalIdx].interval);

        if (cgs.fromGUI.singleNoteInputs[intervalIdx].mute)
        {
            g.setColour(Colour(46, 43, 25));
            g.fillRoundedRectangle(bounds.reduced(1.f), 3.f / figmaHeight * cH);

            g.setColour(Colours::white.withAlpha(0.6f));
            g.setFont(Custom::Fonts::satoshiRegular().withHeight(11.f / figmaHeight * cH));
            g.drawFittedText(label, bounds.toNearestInt(), Justification::centred, 1);
        }
        else {
            g.setColour(Colour(46, 43, 25).withAlpha(0.5f));
            g.fillRoundedRectangle(bounds.reduced(1.f), 3.f / figmaHeight * cH);

            g.setColour(Colours::white.withAlpha(0.2f));
            g.setFont(Custom::Fonts::satoshiRegular().withHeight(11.f / figmaHeight * cH));
            g.drawFittedText(label, bounds.toNearestInt(), Justification::centred, 1);
        }
    }
    
    void mouseUp(const MouseEvent& me) override
    {
        if (me.mouseWasDraggedSinceMouseDown()) return;

        cgs.fromGUI.singleNoteInputs[intervalIdx].mute = !cgs.fromGUI.singleNoteInputs[intervalIdx].mute;
        cgs.pushFromGUItoProcessor();
        cgs.state.eaPreset.setDirty(true);
        cgs.updateHistory++;
        repaint();
    }
    void mouseDrag(const MouseEvent&) override
    {
        auto parent = juce::DragAndDropContainer::findParentDragContainerFor(this);
        var srcDetails;
        srcDetails.insert(0, intervalIdx);
        if (parent != nullptr)
            parent->startDragging(srcDetails, this, ScaledImage{}, false);
    }
    void itemDropped(const SourceDetails& src) override
    {
        int srcIntervalIdx = src.description[0];
        if (srcIntervalIdx == intervalIdx) return;

        //swap
        Input temp{};
        temp << cgs.fromGUI.singleNoteInputs[srcIntervalIdx];
        cgs.fromGUI.singleNoteInputs[srcIntervalIdx] << cgs.fromGUI.singleNoteInputs[intervalIdx];
        cgs.fromGUI.singleNoteInputs[intervalIdx] << temp;

        cgs.pushFromGUItoProcessor();
        cgs.state.eaPreset.setDirty(true);
        cgs.updateHistory++;
        getParentComponent()->repaint();
    }

    void itemDragEnter(const SourceDetails&) override {}
    void itemDragMove(const SourceDetails&) override {}
    void itemDragExit(const SourceDetails&) override {}
    bool isInterestedInDragSource(const SourceDetails&) override { return true; }
    bool shouldDrawDragImageWhenOver() override { return true; }

    constexpr static float figmaWidth = 30.f;
    constexpr static float figmaHeight = 16.f;

private:
    CommonGUIState& cgs;
    int intervalIdx;
};


class SingleInputsCard : public Component
{
public:
    SingleInputsCard(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
        , pointPresetChangesListener(cgs.pointPresetLoaded, [&] { updateGUI(); }, false)
        , playHeadListener(cgs.state.playHeadPos, [&] { for(auto& interval : intervalBoxes) interval->repaint(); }, false)

    {
        for (int i = 0; i < cgs.inputIntervalSets.size(); i++)
        {
            noteInputMenu.addItem(cgs.inputIntervalSets[i].first, i + 1);
            if (i > 0 && ((i + 1) % 20 == 0))
                noteInputMenu.getRootMenu()->addColumnBreak();
        }

        noteInputMenu.onChange = [&]
            {
                int selIdx = noteInputMenu.getSelectedItemIndex();
                NoteInputSet tempSet;
                intervalBoxes.clear();

                for (int i = 0; i < cgs.inputIntervalSets[selIdx].second.size(); i++)
                {
                    tempSet.push_back({ cgs.inputIntervalSets[selIdx].second[i], true }); //updating State
                    auto& interval = intervalBoxes.createNew(cgs, i); //updating GUI
                    addAndMakeVisible(interval);
                }

                cgs.fromGUI.singleNoteInputs = tempSet;
                cgs.pushFromGUItoProcessor();
                cgs.state.eaPreset.setDirty(true);
                cgs.updateHistory++;
                resized();
            };

        noteInputMenu.setSelectedItemIndex(cgs.findIndexOfSelNoteInputs(), dontSendNotification);
        addAndMakeVisible(noteInputMenu);

        intervalBoxes.clear();
        for (int i = 0; i < cgs.fromGUI.singleNoteInputs.size(); i++)
        {
            auto& interval = intervalBoxes.createNew(cgs, i);
            addAndMakeVisible(interval);
        }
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

        float corner = 18.f / figmaWidth * cW;
        float thickness = 1.f / figmaWidth * cW;

        //background fill
        g.setColour(Colour(255, 224, 101).withAlpha(0.03f));
        g.fillRoundedRectangle(bounds, corner);
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRoundedRectangle(bounds, corner, thickness);

        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(15.f / figmaHeight * cH).withExtraKerningFactor(0.01f));
        
        float x = 24.f / figmaWidth * cW;
        float y = 0.f / figmaHeight * cH;
        float w = 1.f / figmaWidth * cW;
        float h = 84.f / figmaHeight * cH;
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRect(x, y, w, h);
        
        x = -12.f / figmaWidth * cW;
        y = 33.f / figmaHeight * cH;
        w = 50.f / figmaWidth * cW;
        h = 16.f / figmaHeight * cH;

        DropShadow glowShadow;
        glowShadow.colour = Colour(255, 224, 101).withAlpha(0.1f);
        glowShadow.radius = int(12 / figmaWidth * cW);
        glowShadow.offset = {0, 0};
        g.saveState();
        
        AffineTransform rotation = juce::AffineTransform::rotation(-juce::MathConstants<float>::pi * 0.5f, x + w * 0.5f, y + h * 0.5f);
        g.addTransform(rotation);
        glowShadow.drawForRectangle(g, Rectangle<int>((int)x, (int)y, (int)w, (int)h).reduced(int(3.f / figmaWidth * cW)));
        g.setColour(Colour(255, 224, 101).withAlpha(0.72f));
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText("INPUT", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
        g.restoreState(); // restore defaults


        g.setFont(Custom::Fonts::satoshiRegular().withHeight(9.f / figmaWidth * cW).boldened());
        
        //DICE BOUNDS
        auto diceRBounds = rescaled(diceBounds);
        g.setColour(Colours::white.withAlpha(0.4f));
        AffineTransform transform = diceIcon.getTransformToScaleToFit(diceRBounds, true, Justification::centred);
        g.fillPath(diceIcon, transform);

        /*
        //SET BUTTON
        auto setRBounds = rescaled(setBounds);
        g.setColour(Colours::greenyellow.withAlpha(0.2f));
        g.fillRoundedRectangle(setRBounds, 2.f);
        g.setColour(Colours::white);
        g.drawFittedText("SET", setRBounds.toNearestInt(), Justification::centred, 1);

        //Lock BUTTON
        auto lockRBounds = rescaled(lockBounds);

        g.setColour(Colour(46, 43, 25));
        g.fillRoundedRectangle(lockRBounds, 3.f);
        
        g.setColour(Colours::white.withAlpha(0.6f));
        if (cgs.fromGUI.singleInputsLocked)
        {
            transform = lockIcon.getTransformToScaleToFit(lockRBounds.reduced(3.5f / figmaHeight * cH), true, Justification::centred);
            g.strokePath(lockIcon, PathStrokeType(1.f), transform);
        }
        else
        {
            transform = unLockIcon.getTransformToScaleToFit(lockRBounds.reduced(3.5f / figmaHeight * cH), true, Justification::centred);
            g.strokePath(unLockIcon, PathStrokeType(1.f), transform);
        }
        */
    }

    void resized() override
    {
        using namespace EA::GUI::Scaling;
        figmaAutoScale(this, noteInputMenu, 71.5f, 16.f, 138.f, 24.f);

        const float boxWidth = 30.f;
        const float gap = 3.f;
        float totalBoxesWidth = intervalBoxes.size() * boxWidth + (intervalBoxes.size() - 1) * gap;

        float startX = (figmaWidth - totalBoxesWidth) / 2.f;

        for (int i = 0; i < intervalBoxes.size(); i++)
        {
            float xPosition = startX + i * (boxWidth + gap);
            figmaAutoScale(this, intervalBoxes[i], xPosition, 52.f, boxWidth, 16.f);
        }
    }

    void updateGUI()
    {
        noteInputMenu.setSelectedItemIndex(cgs.findIndexOfSelNoteInputs(), dontSendNotification);

        intervalBoxes.clear();
        for (int i = 0; i < cgs.fromGUI.singleNoteInputs.size(); i++)
        {
            auto& interval = intervalBoxes.createNew(cgs, i);
            addAndMakeVisible(interval);
        }

        resized();
        repaint();
    }

    void mouseDown(const MouseEvent& me) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto mousePosition = me.getPosition().toFloat();

        auto rescaled = [&](Rectangle<float> bound)
            {
                Rectangle<float> rect{ bound.getX() / figmaWidth * cW, bound.getY() / figmaHeight * cH, bound.getWidth() / figmaWidth * cW, bound.getHeight() / figmaHeight * cH };
                return rect;
            };
        auto IsMouseInsideBounds = [&](Rectangle<float> boundsToCheck)
            {
                if (rescaled(boundsToCheck).contains(mousePosition))
                    return true;
                return false;
            };

        if (IsMouseInsideBounds(diceBounds))
            noteInputMenu.setSelectedItemIndex(cgs.fromGUI.randomBetween(0, noteInputMenu.getNumItems() - 1));
        /*
        else if (IsMouseInsideBounds(lockBounds))
        {
            cgs.fromGUI.singleInputsLocked = !cgs.fromGUI.singleInputsLocked;
            cgs.pushFromGUItoProcessor();
            repaint();
        }
        else if (IsMouseInsideBounds(setBounds))
        {
            if (cgs.selRing > -1 && cgs.selRing < cgs.state.oasis.size())
            {
                String intervals = "", mutes = "";
                for (auto& input : cgs.fromGUI.singleNoteInputs)
                {
                    intervals += String(input.interval) + ",";
                    mutes += input.mute ? '1' : '0';
                }
                intervals = intervals.trimCharactersAtEnd(",");

                auto& presetToTweak = cgs.state.oasis[cgs.selRing];
                presetToTweak.intervals = intervals;
                presetToTweak.mutes = mutes;
                cgs.savePreset++;
            }
        }
        */
    }

    constexpr static float figmaWidth = 281.f;
    constexpr static float figmaHeight = 84.f;
private:
    CommonGUIState& cgs;

    NoteInputsMenu noteInputMenu;
    EA::OwnedVector<SingleIntervalBox> intervalBoxes;

    //Rectangle<float> setBounds = { 247.f, 50.f, 30.f, 20.f };
    //Rectangle<float> lockBounds = { 247.f, 19.f, 18.f, 18.f };
    Rectangle<float> diceBounds = { 221.f, 21.f, 14.f, 14.f };

    Path unLockIcon = Drawable::parseSVGPath(EASY_OBFUS("M2 5V2.5C2 1.96957 2.21071 1.46086 2.58579 1.08579C2.96086 0.710714 3.46957 0.5 4 0.5C4.53043 0.5 5.03914 0.710714 5.41421 1.08579C5.78929 1.46086 6 1.96957 6 2.5M0.5 6C0.5 5.73478 0.605357 5.48043 0.792893 5.29289C0.98043 5.10536 1.23478 5 1.5 5H6.5C6.76522 5 7.01957 5.10536 7.20711 5.29289C7.39464 5.48043 7.5 5.73478 7.5 6V9C7.5 9.26522 7.39464 9.51957 7.20711 9.70711C7.01957 9.89464 6.76522 10 6.5 10H1.5C1.23478 10 0.98043 9.89464 0.792893 9.70711C0.605357 9.51957 0.5 9.26522 0.5 9V6ZM3.5 7.5C3.5 7.63261 3.55268 7.75979 3.64645 7.85355C3.74021 7.94732 3.86739 8 4 8C4.13261 8 4.25979 7.94732 4.35355 7.85355C4.44732 7.75979 4.5 7.63261 4.5 7.5C4.5 7.36739 4.44732 7.24021 4.35355 7.14645C4.25979 7.05268 4.13261 7 4 7C3.86739 7 3.74021 7.05268 3.64645 7.14645C3.55268 7.24021 3.5 7.36739 3.5 7.5Z"));
    Path lockIcon = Drawable::parseSVGPath(EASY_OBFUS("M2 5V3C2 2.46957 2.21071 1.96086 2.58579 1.58579C2.96086 1.21071 3.46957 1 4 1C4.53043 1 5.03914 1.21071 5.41421 1.58579C5.78929 1.96086 6 2.46957 6 3V5M0.5 6C0.5 5.73478 0.605357 5.48043 0.792893 5.29289C0.98043 5.10536 1.23478 5 1.5 5H6.5C6.76522 5 7.01957 5.10536 7.20711 5.29289C7.39464 5.48043 7.5 5.73478 7.5 6V9C7.5 9.26522 7.39464 9.51957 7.20711 9.70711C7.01957 9.89464 6.76522 10 6.5 10H1.5C1.23478 10 0.98043 9.89464 0.792893 9.70711C0.605357 9.51957 0.5 9.26522 0.5 9V6ZM3.5 7.5C3.5 7.63261 3.55268 7.75979 3.64645 7.85355C3.74021 7.94732 3.86739 8 4 8C4.13261 8 4.25979 7.94732 4.35355 7.85355C4.44732 7.75979 4.5 7.63261 4.5 7.5C4.5 7.36739 4.44732 7.24021 4.35355 7.14645C4.25979 7.05268 4.13261 7 4 7C3.86739 7 3.74021 7.05268 3.64645 7.14645C3.55268 7.24021 3.5 7.36739 3.5 7.5Z"));
    Path diceIcon = Drawable::parseSVGPath("M8.1665 0C9.1465 0 9.9465 0.7685 9.9975 1.736L10 1.8335V8.1665C10 9.1465 9.2315 9.9465 8.264 9.9975L8.1665 10H1.8335C1.36409 10 0.912546 9.82001 0.571902 9.49704C0.231258 9.17407 0.027462 8.73275 0.00250006 8.264L0 8.1665V1.8335C0 0.8535 0.7685 0.0535001 1.736 0.00250006L1.8335 0H8.1665ZM6.75 6C6.55109 6 6.36032 6.07902 6.21967 6.21967C6.07902 6.36032 6 6.55109 6 6.75C6 6.94891 6.07902 7.13968 6.21967 7.28033C6.36032 7.42098 6.55109 7.5 6.75 7.5C6.94891 7.5 7.13968 7.42098 7.28033 7.28033C7.42098 7.13968 7.5 6.94891 7.5 6.75C7.5 6.55109 7.42098 6.36032 7.28033 6.21967C7.13968 6.07902 6.94891 6 6.75 6ZM3.25 6C3.05109 6 2.86032 6.07902 2.71967 6.21967C2.57902 6.36032 2.5 6.55109 2.5 6.75C2.5 6.94891 2.57902 7.13968 2.71967 7.28033C2.86032 7.42098 3.05109 7.5 3.25 7.5C3.44891 7.5 3.63968 7.42098 3.78033 7.28033C3.92098 7.13968 4 6.94891 4 6.75C4 6.55109 3.92098 6.36032 3.78033 6.21967C3.63968 6.07902 3.44891 6 3.25 6ZM5 4.25C4.80109 4.25 4.61032 4.32902 4.46967 4.46967C4.32902 4.61032 4.25 4.80109 4.25 5C4.25 5.19891 4.32902 5.38968 4.46967 5.53033C4.61032 5.67098 4.80109 5.75 5 5.75C5.19891 5.75 5.38968 5.67098 5.53033 5.53033C5.67098 5.38968 5.75 5.19891 5.75 5C5.75 4.80109 5.67098 4.61032 5.53033 4.46967C5.38968 4.32902 5.19891 4.25 5 4.25ZM3.25 2.5C3.05109 2.5 2.86032 2.57902 2.71967 2.71967C2.57902 2.86032 2.5 3.05109 2.5 3.25C2.5 3.44891 2.57902 3.63968 2.71967 3.78033C2.86032 3.92098 3.05109 4 3.25 4C3.44891 4 3.63968 3.92098 3.78033 3.78033C3.92098 3.63968 4 3.44891 4 3.25C4 3.05109 3.92098 2.86032 3.78033 2.71967C3.63968 2.57902 3.44891 2.5 3.25 2.5ZM6.75 2.5C6.55109 2.5 6.36032 2.57902 6.21967 2.71967C6.07902 2.86032 6 3.05109 6 3.25C6 3.44891 6.07902 3.63968 6.21967 3.78033C6.36032 3.92098 6.55109 4 6.75 4C6.94891 4 7.13968 3.92098 7.28033 3.78033C7.42098 3.63968 7.5 3.44891 7.5 3.25C7.5 3.05109 7.42098 2.86032 7.28033 2.71967C7.13968 2.57902 6.94891 2.5 6.75 2.5Z");

    EA::ValueListener<int> pointPresetChangesListener;
    EA::AtomicListener<double> playHeadListener;
};
