/*
  ==============================================================================

    PoCWindow.cpp
    Created: 19 Aug 2024 3:33:15pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include <JuceHeader.h>
#include "PoCWindow.h"

//==============================================================================
PoCWindow::PoCWindow(CommonGUIState& cgsToUse, PluginPresetSelComp& ppscToUse)
    : cgs(cgsToUse)
    , pluginPresetSelComp(ppscToUse)

    , controlButtons(cgs)

    , subWindowChooser(cgs)
    , xyPad(cgs)
    , xyPadHelperButtons(cgs)
    , visualizer(cgs)

    , subWindowChangesListener(cgs.state.subWindow, [&] { setSubWindow(); resized(); }, false)
{
    //initializations
    setupComboBoxes();
    setupSliders();

    EA::GUI::Utils::addAndMakeVisible(this
        , transportSourceMenu, controlButtons
        , visualizer
        , pluginPresetSelComp
        , subWindowChooser
        , xParameter, yParameter, xyPadHelperButtons, xyPad
    );

    setSubWindow();
    handleTransportControlChange();
}

void PoCWindow::setupComboBoxes()
{
    //6. Transport Source Menu
    transportSourceMenu.setLookAndFeel(&lnf);
    transportSourceMenu.setColour(ComboBox::ColourIds::backgroundColourId, Colour(217, 217, 217));
    transportSourceMenu.setColour(ComboBox::ColourIds::textColourId, Colours::black);
    transportSourceMenu.addItemList({ "DAW", "MIDI", "SELF" }, 1);
    if (JUCEApplication::isStandaloneApp())
        transportSourceMenu.setItemEnabled(1, false);
    transportSourceMenu.onChange = [&] 
        {
            if (cgs.fromGUI.mode == 2 && cgs.state.transportSource == 1) {
                cgs.fromGUI.mode = 0;
                cgs.pushFromGUItoProcessor();
            }
            cgs.state.transportSource = transportSourceMenu.getSelectedItemIndex();
            handleTransportControlChange();

            //reset live mode ?
            /*cgs.fromGUI.liveRootNote = -1;
            cgs.fromGUI.liveNotes.clear();
            cgs.pushFromGUItoProcessor();*/

            //stop playhead
            cgs.state.playheadPlaying.store(false);
            cgs.state.playheadPaused.store(false);
            cgs.state.playHeadPos.store(0.f);
        };
    transportSourceMenu.setSelectedItemIndex(cgs.state.transportSource, dontSendNotification);

    // X Y Pads
    //X parameter
    xParameter.setLookAndFeel(&lnf);
    xParameter.setColour(ComboBox::ColourIds::backgroundColourId, Colour(217, 217, 217));
    xParameter.setColour(ComboBox::ColourIds::textColourId, Colours::black);
    xParameter.addItemList({ "F.Offset", "Even.Offset", "Global Offset" }, 1);
    xParameter.onChange = [&] {
        cgs.selXParamsIdx = xParameter.getSelectedItemIndex();
        repaint();
        };
    xParameter.setSelectedItemIndex(cgs.selXParamsIdx);

    //Y parameter
    yParameter.setLookAndFeel(&lnf);
    yParameter.setColour(ComboBox::ColourIds::backgroundColourId, Colour(217, 217, 217));
    yParameter.setColour(ComboBox::ColourIds::textColourId, Colours::black);
    yParameter.addItemList({ "F.Offset", "Even.Offset", "Global Offset" }, 1);
    yParameter.onChange = [&] {
        cgs.selYParamsIdx = yParameter.getSelectedItemIndex();
        repaint();
        };
    yParameter.setSelectedItemIndex(cgs.selYParamsIdx);
}

void PoCWindow::setupSliders()
{
}

void PoCWindow::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();

    float x, y, w, h;

    //bg
    if (cgs.state.subWindow == 1/*xy pad*/)
    {
        g.setColour(Colour(170, 170, 170));
        x = 315.f / figmaWidth * cW;
        w = 673.f / figmaWidth * cW;
        g.fillRect(x, 0.f, w, cH);
    }

    x = int(223.f / figmaWidth * cW);
    y = int(487.f / figmaHeight * cH);
    w = int(100.f / figmaWidth * cW);
    h = int(11.f / figmaHeight * cH);
    g.setFont(PI::Fonts::getRobotoRegular().withHeight(h));
    g.setColour(Colours::white);
    g.drawFittedText("Transport Control", x, y, w, h, Justification::centredLeft, 1);

    h = int(16.f / figmaHeight * cH);
    g.setFont(PI::Fonts::getRobotoRegular().withHeight(h).boldened());

    if (cgs.state.subWindow == 1) {
        g.setColour(Colours::black);
        x = int(430.f / figmaWidth * cW);
        y = int(2.5f / figmaHeight * cH);
        w = int(10.f / figmaWidth * cW);
        g.drawFittedText("X", x, y, w, h, Justification::centredLeft, 1);

        x = int(610.f / figmaWidth * cW);
        g.drawFittedText("Y", x, y, w, h, Justification::centredLeft, 1);
    }
}

void PoCWindow::resized()
{
    using namespace EA::GUI::Scaling;
    auto currentHeight = getLocalBounds().toFloat().getHeight();

    figmaAutoScale(this, transportSourceMenu, 233.f, 501.f, 60.f, 20.f);
    figmaAutoScale(this, controlButtons, 243.f, 527.f, 41.f, 20.f);

    figmaAutoScale(this, xParameter, 445.f, 2.5f, 100.f, 15.f);
    figmaAutoScale(this, yParameter, 625.f, 2.5f, 100.f, 15.f);
    figmaAutoScale(this, xyPad, 315.f, 20.f, 500.f, 500.f);
    figmaAutoScale(this, xyPadHelperButtons, 315.f, 525.f, 500.f, 50.f);
    
    if (cgs.state.subWindow == 0/*Visualizer*/)
        figmaAutoScale(this, visualizer, 315.f, 0.f, 673.f, 579.f);

    figmaAutoScale(this, pluginPresetSelComp, 514.f, 18.f, 275.f, 36.f);

    figmaAutoScale(this, subWindowChooser, 0.f, 0.f, 50.f, 20.f);
}

void PoCWindow::handleTransportControlChange()
{
    if (cgs.state.transportSource == 0)
    {
        controlButtons.setEnabled(false);
        controlButtons.setVisible(false);
    }
    else
    {
        controlButtons.setEnabled(true);
        controlButtons.setVisible(true);
    }

    controlButtons.repaint();
}

void PoCWindow::setSubWindow()
{
    if (cgs.state.subWindow == 0/*Visualizer*/)
    {
        xParameter.setEnabled(false);
        xParameter.setVisible(false);
        yParameter.setEnabled(false);
        yParameter.setVisible(false);
        xyPad.setEnabled(false);
        xyPad.setVisible(false);
        xyPadHelperButtons.setEnabled(false);
        xyPadHelperButtons.setVisible(false);

        visualizer.setVisible(true);
        visualizer.setEnabled(true);
    }
    else if (cgs.state.subWindow == 1)/*XY Pad*/
    {
        xParameter.setEnabled(true);
        xParameter.setVisible(true);
        yParameter.setEnabled(true);
        yParameter.setVisible(true);
        xyPad.setEnabled(true);
        xyPad.setVisible(true);
        xyPadHelperButtons.setEnabled(true);
        xyPadHelperButtons.setVisible(true);

        visualizer.setVisible(false);
        visualizer.setEnabled(false);
    }

    repaint();
}
