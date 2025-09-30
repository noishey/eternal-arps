/*
  ==============================================================================

    MIDIRecButton.cpp
    Created: 9 May 2024 1:43:09pm
    Author:  Ananthakrishnan

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MIDIRecButton.h"

//==============================================================================
MIDIRecButton::MIDIRecButton(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    , midiCaptureListener(cgs.state.updateMidiCapture, [&]
    {
        if (cgs.state.triggerMidiCapture && !cgs.fromGUI.isMidiCapturing)
            midiCaptureTrigger();
        else if (!cgs.state.triggerMidiCapture && cgs.fromGUI.isMidiCapturing)
            midiCaptureTrigger();        
    }, false)
{
    setRepaintsOnMouseActivity(true);
}

void MIDIRecButton::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();
    float thickness = 1.f / figmaWidth * cW;
    
    float x, y, w, h;
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(17.f / figmaHeight * cH));

    //MIDI file present
    if (cgs.recordedMidiFile.existsAsFile())
    {
        x = 110.f / figmaWidth * cW;
        y = 4.f / figmaHeight * cH;
        w = 24.f / figmaWidth * cW;
        h = 24.f / figmaHeight * cH;

        g.setColour(Colour(255, 224, 101).withAlpha(0.9f));
        g.fillEllipse(x, y, w, h);
        g.drawEllipse(x, y, w, h, thickness);

        x = 115.f / figmaWidth * cW;
        y = 9.f / figmaHeight * cH;
        w = 14.f / figmaWidth * cW;
        h = 14.f / figmaHeight * cH;
        g.setColour(Colour(13, 16, 17));
        auto affineTransformPath = dragIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
        g.fillPath(dragIcon, affineTransformPath);

        x = 141.f / figmaWidth * cW;
        y = 10.f / figmaHeight * cH;
        w = 10.f / figmaWidth * cW;
        h = 10.f / figmaHeight * cH;
        g.setColour(Colours::white);
        affineTransformPath = retryIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
        g.strokePath(retryIcon, PathStrokeType(thickness, PathStrokeType::curved, PathStrokeType::rounded), affineTransformPath);

        if (isHovered)
        {
            x = 2.f / figmaWidth * cW;
            y = 7.f / figmaHeight * cH;
            w = 100.f / figmaWidth * cW;
            h = 19.f / figmaHeight * cH;

            g.setColour(Colour(251, 230, 123));
            g.drawFittedText("Drag & Drop MIDI", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
        }
    }
    else //Midi Capture ON/OFF
    {
        if (cgs.fromGUI.isMidiCapturing) //ON STATE
        {     
            x = 110.f / figmaWidth * cW;
            y = 4.f / figmaHeight * cH;
            w = 24.f / figmaWidth * cW;
            h = 24.f / figmaHeight * cH;
            g.setColour(Colours::white);
            g.fillEllipse(Rectangle<float>{x, y, w, h}.reduced(3.f / figmaWidth * cW)); //white bg fill

            g.setColour(Colour(255, 101, 101)); //red
            thickness = 3.f / figmaWidth * cW;
            g.drawEllipse(Rectangle<float>{x, y, w, h}.reduced(3.f / figmaWidth * cW), thickness);
            g.fillRoundedRectangle(Rectangle<float>{x, y, w, h}.reduced(8.f / figmaWidth * cW), 2.f / figmaWidth * cW);

            x = 2.f / figmaWidth * cW;
            y = 7.f / figmaHeight * cH;
            w = 100.f / figmaWidth * cW;
            h = 19.f / figmaHeight * cH;
            g.drawFittedText("Recording MIDI..", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
        }
        else //DEFAULT OFF STATE
        {
            x = 114.f / figmaWidth * cW;
            y = 8.f / figmaHeight * cH;
            w = 16.f / figmaWidth * cW;
            h = 16.f / figmaHeight * cH;
            thickness = 1.2f / figmaWidth * cW;
            
            g.setColour(Colour(255, 101, 101)); //red
            g.fillEllipse(Rectangle<float>{ x, y, w, h }.reduced(4.f / figmaWidth * cW));
            g.drawEllipse(x, y, w, h, thickness);
            
            if (isHovered)
            {
                x = 12.f / figmaWidth * cW;
                y = 7.f / figmaHeight * cH;
                w = 100.f / figmaWidth * cW;
                h = 19.f / figmaHeight * cH;
                g.setColour(Colour(255, 255, 255).withAlpha(0.7f));
                g.drawFittedText("Record MIDI", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
            }
        }
    }
}

void MIDIRecButton::midiCaptureTrigger()
{
    if (!isEnabled()) return;

    if (!cgs.recordedMidiFile.existsAsFile() || cgs.state.triggerMidiCapture)
    {
        if (!cgs.fromGUI.isMidiCapturing)
        {
            cgs.recordedMidiFile.deleteFile();
        }
        cgs.fromGUI.isMidiCapturing = !cgs.fromGUI.isMidiCapturing;
        cgs.pushFromGUItoProcessor();
        cgs.midiFileChanged++;
    }
}

void MIDIRecButton::mouseDown(const MouseEvent& m)
{
    float cW = getLocalBounds().toFloat().getWidth();
    float x1, x2;
    
    if (!cgs.recordedMidiFile.existsAsFile())
    {
        x1 = 107.f / figmaWidth * cW;
        x2 = 137.f / figmaWidth * cW;
        
        if (m.x > x1 && m.x < x2) 
            midiCaptureTrigger();
    }
    else if (cgs.recordedMidiFile.existsAsFile())
    {
        x1 = 137.f / figmaWidth * cW;

        if (m.x > x1)
        {
            cgs.recordedMidiFile.deleteFile();
            cgs.midiFileChanged++;
        }
    }
}

void MIDIRecButton::mouseDrag(const MouseEvent& m)
{
    if (!isEnabled()) return;

    float cW = getLocalBounds().toFloat().getWidth();

    float x1 = 107.f / figmaWidth * cW;
    float x2 = 137.f / figmaWidth * cW;

    if (m.x > x1 && m.x < x2)
        if (cgs.recordedMidiFile.existsAsFile())
            DragAndDropContainer::performExternalDragDropOfFiles(cgs.recordedMidiFile.getFullPathName(), false, this);
}

void MIDIRecButton::mouseEnter(const MouseEvent&) { isHovered = true; }
void MIDIRecButton::mouseExit(const MouseEvent&) { isHovered = false; }
