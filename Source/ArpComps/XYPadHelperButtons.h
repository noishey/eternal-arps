/*
  ==============================================================================

    XYPadHelperButtons.h
    Created: 3 Sep 2024 6:29:53pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../Shared/CommonGUIState.h"
#include "../UserManagement/Security/FileManager.h"

//==============================================================================
/*
*/
class XYPadHelperButtons : public juce::Component
{
public:
    XYPadHelperButtons(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
        addAndMakeVisible(bubble);
        bubble.setLookAndFeel(&lnf);
        cgs.updatePresetsList();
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

        auto corner = 4.f / figmaHeight * cH;
        auto thickness = 1.5f / figmaHeight * cH;


        //WRITE BUTTON
        auto writeModeBounds = rescaled(writeMode);
        g.setColour((cgs.xyPadMode == 0) ? Colours::black : Colours::grey);
        g.drawRoundedRectangle(writeModeBounds.reduced(thickness), corner, thickness);
        g.drawFittedText("Write\nMode", writeModeBounds.toNearestInt(), Justification::centred, 1);

        //READ BUTTON
        auto readModeBounds = rescaled(readMode);
        g.setColour((cgs.xyPadMode == 1) ? Colours::black : Colours::grey);
        g.drawRoundedRectangle(readModeBounds.reduced(thickness), corner, thickness);
        g.drawFittedText("Read/ Edit\nMode", readModeBounds.toNearestInt(), Justification::centred, 1);


        if (cgs.xyPadMode == 1 && cgs.selectedPreset.uniqueId <= 0)
            g.drawFittedText("Select any \'Captured Point\' to edit", rescaled({ 125.f, 0.f, 200.f, 20.f }).toNearestInt(), Justification::centredLeft, 1);

        //Colour buttons
        for (int i = 0; i < colourButtons.size(); i++) 
        {
            auto buttonBounds = rescaled(colourButtons[i]);

            if(cgs.clrBtnState[i])
                g.setColour(cgs.xyPadColors[i]);
            else
                g.setColour(cgs.xyPadColors[i].withAlpha(0.15f));
            
            if (cgs.xyPadMode == 0)
            {
                g.drawRoundedRectangle(buttonBounds.reduced(thickness), corner, thickness);
                g.drawFittedText("+", buttonBounds.toNearestInt(), Justification::centred, 1);
            }
            else if (cgs.selectedPreset.uniqueId > 0)
                g.fillRoundedRectangle(buttonBounds.reduced(thickness), corner);
        }
        
        if (cgs.xyPadMode == 1) /*READ*/
        {
            if (cgs.selectedPreset.uniqueId > 0)
            {
                //update button
                auto updateButtonBounds = rescaled(updateButton);
                g.setColour(Colours::black);
                g.drawRoundedRectangle(updateButtonBounds.reduced(thickness), corner, thickness);
                g.drawFittedText("Update", updateButtonBounds.toNearestInt(), Justification::centred, 1);

                //delete button
                auto deleteButtonBounds = rescaled(deleteButton);
                g.setColour(Colours::black);
                g.drawRoundedRectangle(deleteButtonBounds.reduced(thickness), corner, thickness);
                g.drawFittedText("Delete", deleteButtonBounds.toNearestInt(), Justification::centred, 1);

                //invert button
                auto invertButtonBounds = rescaled(invertButton);
                g.setColour(Colours::black);
                g.drawRoundedRectangle(invertButtonBounds.reduced(thickness), corner, thickness);
                g.drawFittedText("Invert", invertButtonBounds.toNearestInt(), Justification::centred, 1);

                //fav button
                /*auto favButtonBounds = rescaled(favButton);
                g.setColour(Colours::black);
                g.drawRoundedRectangle(favButtonBounds.reduced(thickness), corner, thickness);
                g.drawFittedText("Add To Fav", favButtonBounds.toNearestInt(), Justification::centred, 1);*/
            }
        }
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

        //Mode Switch
        if (me.mods.isLeftButtonDown())
        {
            if (IsMouseInsideBounds(writeMode))
                cgs.xyPadMode = 0;
            else if (IsMouseInsideBounds(readMode))
                cgs.xyPadMode = 1;
            else
            {
                if (me.mods.isCommandDown())
                {
                    int buttonIndex = 0;
                    for (auto& buttonBounds : colourButtons)
                    {
                        if (IsMouseInsideBounds(buttonBounds))
                        {
                            showPopup(rescaled(buttonBounds), buttonIndex);
                            break;
                        }
                        buttonIndex++;
                    }
                }
                else if (cgs.xyPadMode == 0) //write
                {
                    ValueTree preset{ "Preset" };
                    
                    bool capture = false;
                    for (int i = 0; i < colourButtons.size(); i++)
                    {
                        if (IsMouseInsideBounds(colourButtons[i])) {
                            preset.setProperty("groupId", (i + 1), nullptr);
                            capture = true;
                            break;
                        }
                    }
                    
                    if (capture)
                        capturePresetTo(preset);
                }
                else //write
                {
                    if (cgs.selectedPreset.uniqueId > 0)
                    {
                        bool colourButtonHit = false;
                        for (int i = 0; i < colourButtons.size(); i++)
                            if (IsMouseInsideBounds(colourButtons[i])) 
                            {
                                cgs.selectedPreset.groupId = (i + 1);
                                colourButtonHit = true;
                                break;
                            }
                        
                        if (!colourButtonHit && cgs.selectedPreset.uniqueId > 0)
                        {
                            if (IsMouseInsideBounds(updateButton)) {
                                if (auto existingData = juce::XmlDocument::parse(cgs.getArpPresetFile()))
                                {
                                    auto presets = ValueTree::fromXml(*existingData);
                                    
                                    for (int i = 0; i < presets.getNumChildren(); i++)
                                    {
                                        auto& id = presets.getChild(i).getProperty("id");
                                        if (String(cgs.selectedPreset.uniqueId).equalsIgnoreCase(id.toString()))
                                        {
                                            presets.removeChild(i, nullptr);
                                            
                                            ValueTree selPreset{ "Preset" };
                                            selPreset.setProperty("groupId", cgs.selectedPreset.groupId, nullptr);
                                            selPreset.setProperty("id", cgs.selectedPreset.uniqueId, nullptr);
                                            
                                            selPreset.setProperty("fOffset", cgs.selectedPreset.fOffset, nullptr);
                                            selPreset.setProperty("evenOffset", cgs.selectedPreset.evenOffset, nullptr);
                                            selPreset.setProperty("globalOffset", cgs.selectedPreset.globalOffset, nullptr);
                                            selPreset.setProperty("notesCount", cgs.selectedPreset.notesCount, nullptr);
                                            selPreset.setProperty("loopLength", cgs.selectedPreset.loopLength, nullptr);
                                            selPreset.setProperty("triggers", cgs.selectedPreset.triggers, nullptr);
                                            selPreset.setProperty("mutes", cgs.selectedPreset.mutes, nullptr);
                                            selPreset.setProperty("intervals", cgs.selectedPreset.intervals, nullptr);
                                            selPreset.setProperty("xName", cgs.selectedPreset.xName, nullptr);
                                            selPreset.setProperty("yName", cgs.selectedPreset.yName, nullptr);
                                            
                                            presets.addChild(selPreset, i, nullptr);
                                        }
                                    }
                                    
                                    if (auto newData = presets.createXml())
                                    {
                                        auto content = newData->toString();
                                        cgs.getArpPresetFile().replaceWithText(content);
                                        cgs.updatePresetsList();
                                    }
                                }
                            }
                            else if (IsMouseInsideBounds(deleteButton)) {
                                if (auto existingData = juce::XmlDocument::parse(cgs.getArpPresetFile()))
                                {
                                    auto presets = ValueTree::fromXml(*existingData);
                                    
                                    for (int i = 0; i < presets.getNumChildren(); i++)
                                    {
                                        auto& id = presets.getChild(i).getProperty("id");
                                        if (String(cgs.selectedPreset.uniqueId).equalsIgnoreCase(id.toString()))
                                            presets.removeChild(i, nullptr);
                                    }
                                    
                                    if (auto newData = presets.createXml())
                                    {
                                        auto content = newData->toString();
                                        cgs.getArpPresetFile().replaceWithText(content);
                                        cgs.updatePresetsList();
                                    }
                                }
                            }
                            else if (IsMouseInsideBounds(invertButton)) {
                                cgs.selectedPreset.fOffset = String(State::round_to<float>(1.f - cgs.selectedPreset.fOffset.getFloatValue()));
                                
                                cgs.state.params.fOffset->beginChangeGesture();
                                cgs.state.params.fOffset.set(cgs.selectedPreset.fOffset.getFloatValue());
                                cgs.state.params.fOffset->endChangeGesture();
                            }
                            else if (IsMouseInsideBounds(favButton)) {
                                /*cgs.favPresetToBeAdded = cgs.selectedPreset;
                                cgs.favPresetToBeAdded.updatePpq();
                                cgs.makeFav++;*/
                            }
                        }
                    }
                }
            }
        }
        else if(me.mods.isRightButtonDown())
        {
            if (cgs.xyPadMode == 0 || cgs.selectedPreset.uniqueId > 0)
                for (int i = 0; i < colourButtons.size(); i++)
                    if (IsMouseInsideBounds(colourButtons[i]))
                        cgs.clrBtnState[i] = !cgs.clrBtnState[i];
        }
        
        getParentComponent()->repaint();
    }
    
    void mouseMove(const MouseEvent& me) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto mousePosition = me.getPosition();
        auto IsMouseInsideBounds = [&](Rectangle<float> boundsToCheck) {
            auto x = boundsToCheck.getX() / figmaWidth * cW;
            auto y = boundsToCheck.getY() / figmaHeight * cH;
            auto w = boundsToCheck.getWidth() / figmaWidth * cW;
            auto h = boundsToCheck.getHeight() / figmaHeight * cH;

            if (Rectangle<int>{ (int)x, (int)y, (int)w, (int)h }.contains(mousePosition))
                return true;
            return false;
        };

        int buttonIndex = 0;

        if(cgs.xyPadMode == 0 || cgs.selectedPreset.uniqueId > 0)
            for (auto& buttonBounds : colourButtons)
            {
                if (IsMouseInsideBounds(buttonBounds))
                {
                    showBubble(Rectangle<int>(roundToInt(buttonBounds.getX() / figmaWidth * cW), roundToInt(buttonBounds.getY() / figmaHeight * cH), roundToInt(buttonBounds.getWidth() / figmaWidth * cW), roundToInt(buttonBounds.getHeight() / figmaHeight * cH)), cgs.colourButtonCustomTexts[buttonIndex]);
                    break;
                }
                buttonIndex++;
            }
    }

    void capturePresetTo(ValueTree& preset)
    {
        int uniqueId = cgs.fromGUI.randomBetween(10000000, 99999999);
        preset.setProperty("id", uniqueId, nullptr);

        preset.setProperty("fOffset", String(State::round_to<float>(cgs.state.params.fOffset)), nullptr);
        preset.setProperty("evenOffset", String(State::round_to<float>(cgs.state.params.evenOffset)), nullptr);
        preset.setProperty("globalOffset", String(State::round_to<float>(cgs.state.params.globalOffset)), nullptr);

        preset.setProperty("notesCount", cgs.state.params.notesCount.get(), nullptr);
        preset.setProperty("loopLength", int(cgs.state.loopLength.load()), nullptr);

        String triggers = "";
        for (auto& trigger : cgs.state.triggers)
            triggers += (trigger.enabled) ? '1' : '0';
        preset.setProperty("triggers", triggers, nullptr);

        String intervals = "", mutes = "";
        for (auto& input : cgs.fromGUI.singleNoteInputs)
        {
            intervals += String(input.interval) + ",";
            mutes += input.mute ? '1' : '0';
        }
        intervals = intervals.trimCharactersAtEnd(",");

        preset.setProperty("intervals", intervals, nullptr);
        preset.setProperty("mutes", mutes, nullptr);

        preset.setProperty("xName", cgs.xyPadMenuItemNames[cgs.selXParamsIdx], nullptr);
        preset.setProperty("yName", cgs.xyPadMenuItemNames[cgs.selYParamsIdx], nullptr);

        //add & write to file
        if (auto existingData = juce::XmlDocument::parse(cgs.getArpPresetFile()))
        {
            auto presets = ValueTree::fromXml(*existingData);
            presets.addChild(preset, -1, nullptr);

            if (auto newData = presets.createXml())
            {
                auto content = newData->toString();
                cgs.getArpPresetFile().replaceWithText(content);
                cgs.updatePresetsList();
            }
        }
    }
    
    void showBubble(Rectangle<int> bounds, String message)
    {
        if (message.isEmpty()) return;
        AttributedString str{ message };
        bubble.setAllowedPlacement(2);
        bubble.showAt(Rectangle<int>(bounds), str, 1000, true);
    }

    void showPopup(Rectangle<float> bounds, int buttonIndex) {
        AlertWindow window("Enter Custom Description", "Please enter new Description:", AlertWindow::InfoIcon);
        window.addTextEditor("text", "", "", false);
        window.addButton("OK", 1, KeyPress(KeyPress::returnKey));
        window.addButton("Cancel", 2, KeyPress(KeyPress::escapeKey));

        int result = window.runModalLoop();

        if (result == 1)
        {
            // Get the input string from the text editor
            String input = window.getTextEditorContents("text");
            // Save the input string to the corresponding index in the array
            cgs.colourButtonCustomTexts[buttonIndex] = input;
            // Pass the input string to the corresponding component's bubble message
            showBubble(bounds.toNearestInt(), input);
        }
    }

    constexpr static float figmaWidth = 500.f;
    constexpr static float figmaHeight = 50.f;
private:
    CommonGUIState& cgs;
    LookAndFeel_V3 lnf;
    
    BubbleMessageComponent bubble;

    Rectangle<float> writeMode = { 0.f, 0.f, 50.f, 50.f };
    Rectangle<float> readMode = { 55.f, 0.f, 50.f, 50.f };

    Vector<Rectangle<float>> colourButtons = { 
        { 125.f, 0.f, 30.f, 20.f },
        { 160.f, 0.f, 30.f, 20.f },
        { 195.f, 0.f, 30.f, 20.f },
        { 230.f, 0.f, 30.f, 20.f },

        { 265.f, 0.f, 30.f, 20.f },
        { 300.f, 0.f, 30.f, 20.f },
        { 335.f, 0.f, 30.f, 20.f },
        { 370.f, 0.f, 30.f, 20.f }
    };

    Rectangle<float> updateButton = { 125.f, 25.f, 50.f, 20.f };
    Rectangle<float> deleteButton = { 180.f, 25.f, 50.f, 20.f };
    Rectangle<float> invertButton = { 235.f, 25.f, 50.f, 20.f };

    Rectangle<float> favButton = { 290.f, 25.f, 80.f, 20.f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(XYPadHelperButtons)
};
