/*
  ==============================================================================

    PluginWindow.cpp
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "PluginWindow.h"

//==============================================================================

PluginWindow::PluginWindow(CommonGUIState& cgsToUse, Registration& infoToUse, std::function<void()> creditsCallbackToUse)
    : reg(infoToUse)
    , cgs(cgsToUse)
    , arpsHeader(cgs, creditsCallbackToUse)
    , pluginPresetSelComp(cgs)
#if !JucePlugin_IsMidiEffect
    , comboPresetSel(cgs)
    , soundPresetSelComp1(cgs, 0, cgs.state.sampler1)
    , soundPresetSelComp2(cgs, 1, cgs.state.sampler2)
    , hostChangeListener(cgs.hostChanged, [&] { setParams(); }, false)
#endif
    , creditsCallback(std::move(creditsCallbackToUse))
    , skinChangeListener(cgs.skinIdx, [&]() { setBackground(); }, false)
    , windowListener(cgs.window, [&]() { chooseMainWindow(); resized(); }, false)
    , historyListener(cgs.updateHistory, [&]() { updateHistoryForUndoRedo(); }, false)
    , undoRedoListener(cgs.recreateMainWindow, [&]() { chooseMainWindow(); resized(); }, false)
{
    setName(EASY_OBFUS("PluginWindow"));

    setBackground();
    EA::GUI::Utils::addAndMakeVisible(this, background, arpsHeader);

    chooseMainWindow();
}

void PluginWindow::lookAndFeelChanged()
{
    setLookAndFeel(&getLookAndFeel());
    resized();
}

void PluginWindow::resized()
{
    using namespace EA::GUI::Scaling;

    figmaAutoScale(this, background, 0.f, 0.f, figmaWidth, figmaHeight);

    figmaAutoScale(this, arpsHeader, 6.f, 6.f, 988.f, 49.f);
    
    if (mainWindow != nullptr)
        figmaAutoScale(this, mainWindow, 6.f, 55.f, 988.f, 579.f);
    
    if (footer != nullptr)
        figmaAutoScale(this, footer, 6.f, 634.f, 988.f, 115.f);
}

void PluginWindow::chooseMainWindow()
{
    if (cgs.window == 0)
        mainWindow.create<ArpsWindow>(cgs, pluginPresetSelComp);

#if !JucePlugin_IsMidiEffect
    else if (cgs.window == 1)
        mainWindow.create<SoundWindow>(cgs, comboPresetSel, soundPresetSelComp1, soundPresetSelComp2);
#endif

    else if (cgs.window == 2)
        mainWindow.create<FavouritesWindow>(cgs, pluginPresetSelComp);

    /*else if (cgs.window == 3)
        mainWindow.create<PoCWindow>(cgs, pluginPresetSelComp);*/

    else if (cgs.window == 4)
        mainWindow.create<SettingsWindow>(cgs);

    addAndMakeVisible(mainWindow);

    createFooter();
}

void PluginWindow::createFooter()
{
#if !JucePlugin_IsMidiEffect
    footer.create<Footer>(cgs, comboPresetSel, soundPresetSelComp1, soundPresetSelComp2);
#else
    footer.create<Footer>(cgs);
#endif
    addAndMakeVisible(footer);
}

void PluginWindow::updateHistoryForUndoRedo()
{
    History history = cgs.getCurrentStateAsHistory();

    // History max size is 20 (pop at front when size exceeds)
    if (cgs.historyVec.size() > 20)
    {
        cgs.historyVec.removeAt(0);
        cgs.historyIdx--;
    }

    cgs.historyIdx++;
    cgs.historyVec.insert(cgs.historyIdx, history);

    //When new change at middle, remove all history after its index
    while (true)
    {
        if ((cgs.historyVec.size() - 1) == cgs.historyIdx)
            break;

        int i = cgs.historyVec.size() - 1;
        if (i > cgs.historyIdx)
            cgs.historyVec.removeAt(i);
    }

    repaint();
}

void PluginWindow::setBackground()
{
    if (cgs.skinIdx == 1)
        background.updateImage(EASY_OBFUS("baseplate_1.png"));
    else
        background.updateImage(EASY_OBFUS("baseplate_2.png"));
}

#if !JucePlugin_IsMidiEffect
void PluginWindow::setParams()
{
    if (soundPresetSelComp1.getHostManager().getHostType(0) == HostType::ExternalSynth)
    {
        cgs.state.reverbToggle[0] = 0;
        cgs.state.params.gate.set(0.2f);
    }
    else
    {
        cgs.state.reverbToggle[0] = 1;
        cgs.state.params.gate.set(0.1f);
    }
    
    if (soundPresetSelComp1.getHostManager().getHostType(1) == HostType::ExternalSynth)
    {
        cgs.state.reverbToggle[1] = 0;
    }
    else
    {
        cgs.state.reverbToggle[1] = 1;
    }
}
#endif
