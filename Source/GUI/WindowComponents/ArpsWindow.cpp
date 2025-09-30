/*
  ==============================================================================

    ArpsWindow.cpp
    Created: 8 Oct 2024 4:16:16pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include <JuceHeader.h>
#include "ArpsWindow.h"

//==============================================================================
ArpsWindow::ArpsWindow(CommonGUIState& cgsToUse, PluginPresetSelComp& ppscToUse)
    : cgs(cgsToUse)
    , bypassButton(cgs)
    , visualizer(cgs)
    , pluginPresetSelComp(ppscToUse)
    , inputsModeSelector(cgs)

    , singleInputsCard(cgs)
    , multiInputsTab(cgs)
    , liveInputsCard(cgs)

    , noteOutputSettings(cgs)
    , arpSettings(cgs)

    , playmodeSwitch(cgs)
    , midiLearn(cgs)
    , modWheel(cgs)

#if !JucePlugin_IsMidiEffect
    , soundLock(cgs)
#endif

    , inputsModeListener(cgs.fromGUI.mode, [&] { reorgComps(); }, false)
    , friendlyMessageListener(cgs.state.friendlyMessageLoader, [&] { showFriendlyMessage(); }, false)
    , outputKeyboardListener(cgs.isFilterKeyboardVisible, [&] { outputKeyboardVisible(); }, false)
    , bypassListener(*cgs.state.params.sequencerBypass, [&] { setAlphaBasedOnBypass(); }, false)
    , midiLearnListener(cgs.state.midiLearnFor, [&]() { showHideMidiLearn(); resized(); }, false)
{
    EA::GUI::Utils::addAndMakeVisible(this
        , bypassButton
        , visualizer
        , pluginPresetSelComp
        , inputsModeSelector
        , singleInputsCard
        , multiInputsTab
        , liveInputsCard
        , noteOutputSettings
        , arpSettings
        , playmodeSwitch
        , midiLearn
        , modWheel
#if !JucePlugin_IsMidiEffect
        , soundLock
#endif
    );
    
    reorgComps();
    setAlphaBasedOnBypass();
    showHideMidiLearn();
    showHideModWheel();
}

ArpsWindow::~ArpsWindow()
{
    cgs.state.midiLearnFor.store(-1);
    if (cgs.state.midiLearning)
        cgs.state.midiLearning.store(false);
}

void ArpsWindow::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();

    float x = 119.5f / figmaWidth * cW;
    float y = 25.f / figmaHeight * cH;
    float w = 107.f / figmaWidth * cW;
    float h = 18.f / figmaHeight * cH;

    g.setFont(Custom::Fonts::jetBrainsLight().withHeight(h).withExtraKerningFactor(0.2f));
    float gradientY = cH / 2.f;
    g.setGradientFill(ColourGradient(Colour(255, 255, 255).withAlpha(0.6f), 0.f, gradientY, Colour(190, 190, 190).withAlpha(0.6f), cW, gradientY, false));
    g.drawFittedText("ARP ENGINE",(int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);

    x = 120.f / figmaWidth * cW;
    y = 491.f / figmaHeight * cH;
    w = 107.f / figmaWidth * cW;
    h = 15.8f / figmaHeight * cH;
    g.setFont(Custom::Fonts::jetBrainsLight().withHeight(h).withExtraKerningFactor(0.1f));
    g.setColour(Colour(255, 255, 255).withAlpha(0.36f));
    g.drawFittedText("PLAY MODE", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    
    x = 145.f / figmaWidth * cW;
    y = 207.f / figmaHeight * cH;
    w = 24.f / figmaWidth * cW;
    h = 12.5f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
    
    if(cgs.fromGUI.mode == 0 || cgs.fromGUI.mode == 2)
    {
        AffineTransform transform = dividerIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(dividerIcon, transform);
        y = 332.f / figmaHeight * cH;
        transform = dividerIcon.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(dividerIcon, transform);
    }

    if (cgs.state.friendlyMessageLoader == 1)
    {
        x = 320.f / figmaWidth * cW;
        y = 55.f / figmaHeight * cH;
        w = 200.f / figmaWidth * cW;
        h = 18.f / figmaHeight * cH;
        g.setColour(Colours::tomato);
        g.setFont(Custom::Fonts::satoshiMedium().withHeight(14.f / figmaHeight * cH));
        g.drawFittedText("<- Chord detected. Try the LIVE mode?", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    }
}

void ArpsWindow::resized()
{
    using namespace EA::GUI::Scaling;

    figmaAutoScale(this, bypassButton, 89.5f, 25.f, 18.f, 18.f);
    figmaAutoScale(this, visualizer, 315.f, 0.f, 673.f, 579.f);
    figmaAutoScale(this, pluginPresetSelComp, 514.f, 18.f, 275.f, 36.f);
    
#if !JucePlugin_IsMidiEffect
    figmaAutoScale(this, soundLock, 810.f, 30.f, 120.f, 50.f);
#endif

    figmaAutoScale(this, inputsModeSelector, 37.f, 55.f, 240.f, 20.f);

    figmaAutoScale(this, singleInputsCard, 17.f, 107.f, 281.f, 84.f);

    figmaAutoScale(this, multiInputsTab, 1.f, 81.f, 314.f, 400.f);
    figmaAutoScale(this, liveInputsCard, 17.f, 107.f, 281.f, 84.f);

    figmaAutoScale(this, noteOutputSettings, 17.f, 361.f, 281.f, 84.f);
    figmaAutoScale(this, arpSettings, 17.f, 235.5f, 281.f, 81.f);
        
    if(outputFilterKeyboard != nullptr)
        figmaAutoScale(this, outputFilterKeyboard, 72.f, 422.f, 164.f, 79.f);
    
    figmaAutoScale(this, playmodeSwitch, 53.f, 510.f, 210.f, 42.f);
    figmaAutoScale(this, modWheel, 326.f, 493.f, 31.f, 74.f);
    
    if (cgs.state.midiLearnFor == 0)        // Preset 0
        figmaAutoScale(this, midiLearn, 644.f, 145.f, 91, 21);
    else if (cgs.state.midiLearnFor == 1)   // Preset 1
        figmaAutoScale(this, midiLearn, 773.f, 208.f, 91, 21);
    else if (cgs.state.midiLearnFor == 2)   // Preset 2
        figmaAutoScale(this, midiLearn, 773.f, 348.f, 91, 21);
    else if (cgs.state.midiLearnFor == 3)   // Preset 3
        figmaAutoScale(this, midiLearn, 451.f, 348.f, 91, 21);
    else if (cgs.state.midiLearnFor == 4)   // Preset 4
        figmaAutoScale(this, midiLearn, 451.f, 208.f, 91, 21);
}

void ArpsWindow::reorgComps()
{
    if (cgs.fromGUI.mode == 0)
    {
        multiInputsTab.setEnabled(false);
        multiInputsTab.setVisible(false);
        
        liveInputsCard.setEnabled(false);
        liveInputsCard.setVisible(false);

        singleInputsCard.setEnabled(true);
        singleInputsCard.setVisible(true);

        noteOutputSettings.setEnabled(true);
        noteOutputSettings.setVisible(true);

        arpSettings.setEnabled(true);
        arpSettings.setVisible(true);
        
        playmodeSwitch.setEnabled(true);
        playmodeSwitch.setVisible(true);
    }
    else if (cgs.fromGUI.mode == 1)
    {
        singleInputsCard.setEnabled(false);
        singleInputsCard.setVisible(false);

        noteOutputSettings.setEnabled(false);
        noteOutputSettings.setVisible(false);

        arpSettings.setEnabled(false);
        arpSettings.setVisible(false);

        liveInputsCard.setEnabled(false);
        liveInputsCard.setVisible(false);

        multiInputsTab.setEnabled(true);
        multiInputsTab.setVisible(true);
        
        playmodeSwitch.setEnabled(true);
        playmodeSwitch.setVisible(true);
    }
    else if (cgs.fromGUI.mode == 2)
    {
        singleInputsCard.setEnabled(false);
        singleInputsCard.setVisible(false);

        multiInputsTab.setEnabled(false);
        multiInputsTab.setVisible(false);
     
        liveInputsCard.setEnabled(true);
        liveInputsCard.setVisible(true);

        noteOutputSettings.setEnabled(true);
        noteOutputSettings.setVisible(true);

        arpSettings.setEnabled(true);
        arpSettings.setVisible(true);
        
        playmodeSwitch.setEnabled(true);
        playmodeSwitch.setVisible(true);
    }

    noteOutputSettings.rootNoteMenu.setGUI();
    noteOutputSettings.scaleQuantizeMenu.setGUI();
    noteOutputSettings.repaint();
    resized();
}

void ArpsWindow::mouseEnter(const MouseEvent &m)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();
    
    float x1 = 64 / figmaWidth * cW;
    float y = 55.f / figmaHeight * cH;
    float w1 = 48.f / figmaWidth * cW;
    float h = 64.f / figmaHeight * cH;
    float x2 = 53.f / figmaWidth * cW;
    float w2 = 82.f / figmaWidth * cW;
    float x3 = 142.f / figmaWidth * cW;
    float w3 = 41.f / figmaWidth * cW;
    
    if(m.y > y && m.y < (y + h))
    {
        if(m.x > x1 && m.x < (x1 + w1))
            isChordHover = true;
        else
            isChordHover = false;
            
        if(m.x > x2 && m.x < (x2 + w2))
            isSeqHover = true;
        else
            isSeqHover = false;
        
        if(m.x > x3 && m.x < (x3 + w3))
            isLiveHover = true;
        else
            isLiveHover = false;
    }
    repaint();
}

void ArpsWindow::mouseDown(const MouseEvent&)
{
    cgs.state.midiLearnFor.store(-1);
    if (cgs.state.midiLearning)
        cgs.state.midiLearning.store(false);
}

void ArpsWindow::setAlphaBasedOnBypass()
{
    float alpha;
    bool enabled;

    if (cgs.state.params.sequencerBypass)
    {
        alpha = 0.5f;
        enabled = false;
    }
    else
    {
        alpha = 1.f;
        enabled = true;
    }
    
    inputsModeSelector.setAlpha(alpha);
    inputsModeSelector.setInterceptsMouseClicks(enabled, enabled);
    
    singleInputsCard.setAlpha(alpha);
    singleInputsCard.setInterceptsMouseClicks(enabled, enabled);
    
    arpSettings.setAlpha(alpha);
    arpSettings.setInterceptsMouseClicks(enabled, enabled);
    
    multiInputsTab.setAlpha(alpha);
    multiInputsTab.setInterceptsMouseClicks(enabled, enabled);
    
    noteOutputSettings.setAlpha(alpha);
    noteOutputSettings.setInterceptsMouseClicks(enabled, enabled);
    
    playmodeSwitch.setAlpha(alpha);
    playmodeSwitch.setInterceptsMouseClicks(enabled, enabled);
    
    repaint();
}

void ArpsWindow::outputKeyboardVisible()
{
    if (cgs.isFilterKeyboardVisible)
    {
        outputFilterKeyboard.create<OutputFilterKeyboard>(cgs);
        addAndMakeVisible(outputFilterKeyboard);
    }
    else
        outputFilterKeyboard.reset();

    resized();
}

void ArpsWindow::showFriendlyMessage()
{
    if (cgs.state.friendlyMessageLoader == 1)
    {
        repaint();
        PI::callAfterDelayIfCompExists(this, 5000, [&] { cgs.state.friendlyMessageLoader++; repaint(); });
    }
}

void ArpsWindow::showHideMidiLearn()
{
    (cgs.state.midiLearnFor != -1) ? midiLearn.setVisible(true) : midiLearn.setVisible(false);
}

void ArpsWindow::showHideModWheel()
{
    (cgs.state.modCCAssign == 0) ? modWheel.setVisible(false) : modWheel.setVisible(true);
}
