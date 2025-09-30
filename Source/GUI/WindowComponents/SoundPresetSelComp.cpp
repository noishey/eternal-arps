/*
  ==============================================================================

    SoundPresetSelComp.cpp
    Created: 3 May 2023 4:15:57pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "SoundPresetSelComp.h"

//==============================================================================

OpenHostWindowSwitch::OpenHostWindowSwitch(EA::CallbackFunc normalOpenToUse, EA::CallbackFunc stayOpenToUse, Point<int>& savedPluginWindowPosToUse, CommonGUIState& cgsToUse, int idxToUse)
    : closeWhenFREditorCloses(std::move(normalOpenToUse))
    , stayOpenWhenFREditorCloses(std::move(stayOpenToUse))
    , savedPluginWindowPos(savedPluginWindowPosToUse)
    , cgs(cgsToUse)
    , idx(idxToUse)
{
}

void OpenHostWindowSwitch::mouseDown(const MouseEvent& e)
{
    if (!isEnabled()) return;
    
    if (e.mods.isAltDown())
    {
        savedPluginWindowPos.x = -1; // initSetPluginWindowPos() will reset the position
        closeWhenFREditorCloses();
    }
    else if (e.mods.isShiftDown())
        stayOpenWhenFREditorCloses();
    else
        closeWhenFREditorCloses();
    
    getParentComponent()->repaint();
}

void OpenHostWindowSwitch::paint(Graphics& g)
{
    float currWidth = getLocalBounds().toFloat().getWidth();
    float currHeight = getLocalBounds().toFloat().getHeight();
    
    float x = 12.f / figmaWidth * currWidth;
    float y = 12.f / figmaHeight * currHeight;
    float w = 130.f / figmaWidth * currWidth;
    float h = 16.f / figmaHeight * currHeight;
    float fontSize = 14.f / figmaHeight * currHeight;
    g.setColour(Colour(255, 255, 255));
    g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(fontSize).withExtraKerningFactor(0.01f));
    g.drawFittedText("Open Plugin Window", int(x), int(y), int(w), int(h), Justification::centredLeft, 1);
    
    g.setColour(Colour(255, 255, 255).withAlpha(0.5f));
    y = 30.f / figmaHeight * currHeight;
    g.drawFittedText("MIDI Channel " + String(idx + 1), int(x), int(y), int(w), int(h), Justification::centredLeft, 1);
    
    // Host Window Button
    g.setColour(Colour(255,255,255));
    x = 155.f / figmaWidth * currWidth;
    y = 23.f / figmaHeight * currHeight;
    w = 14.f / figmaWidth * currWidth;
    h = 14.f / figmaHeight * currHeight;
    auto affineTransformTemp = hostWindowButton.getTransformToScaleToFit(x, y, w, h, false, Justification::centred);
    g.fillPath(hostWindowButton, affineTransformTemp);
}

//=====================================================================================================================

SoundMenu::SoundMenu(const EA::CallbackFunc& onChangeToUse, CommonGUIState& cgsToUse, int idxToUse, int& numSamplerItemsToUse)
    : ComboBox(EASY_OBFUS("SoundMenu"))
    , cgs(cgsToUse)
    , idx(idxToUse)
    , numSamplerItems(numSamplerItemsToUse)
{
    setWantsKeyboardFocus(false);
    onChange = onChangeToUse;
    setTextWhenNoChoicesAvailable(EASY_OBFUS("Refreshing..."));
}

SoundMenu::~SoundMenu()
{
    hidePopup();
}

void SoundMenu::mouseDown(const MouseEvent& me)
{
    auto bounds = getLocalBounds().toFloat();
    float width = bounds.getWidth();
    float x1 = 10.f / figmaWidth * width;
    float x2 = 105.f / figmaWidth * width;
    
    if (me.getMouseDownX() < x1) setPrev();
    else if (me.getMouseDownX() > x2) setNext();
    else ComboBox::mouseDown(me);
}

void SoundMenu::setScreenText(const String& newText)
{
    setText(newText, dontSendNotification);
}

void SoundMenu::paint(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float currWidth = bounds.getWidth();
    float currHeight = bounds.getHeight();
    float x, y, w, h;
    
    // Arrows
    auto id = getItemId(getSelectedItemIndex());
    if (id < _initPresetsBaseID_ && id != -2)
    {
        x = 4.f / figmaWidth * currWidth;
        y = 7.f / figmaHeight * currHeight;
        w = 9.f / figmaWidth * currWidth;
        h = 9.f / figmaHeight * currHeight;
        AffineTransform transform = leftArrow.getTransformToScaleToFit(x, y, w, h, true);
        (idx == 0) ? g.setColour(Colour(243, 209, 82).withAlpha(0.6f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.6f));
        g.fillPath(leftArrow, transform);
        
        x = 107.f / figmaWidth * currWidth;
        transform = rightArrow.getTransformToScaleToFit(x, y, w, h, true);
        g.fillPath(rightArrow, transform);
    }
    
    // Text
    (idx == 0) ? g.setColour(Colour(243, 209, 82)) : g.setColour(Colour(243, 82, 82));
    float fontHeight = 14.f / figmaWidth * currWidth;
    x = 15.f / figmaWidth * currWidth;
    y = 7.f / figmaHeight * currHeight;
    w = 90.f / figmaWidth * currWidth;
    h = 11.f / figmaHeight * currHeight;
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontHeight));
    g.drawText(name, x, y, w, h, Justification::centred);
}

void SoundMenu::setNext()
{
    auto curr = getSelectedItemIndex();
    if (getItemId(curr) >= _initPresetsBaseID_ || getItemId(curr) == -2) return;
    
    ++curr;
    if (getItemId(curr) >= _initPresetsBaseID_)
        curr = 2;
    
    callAction(curr);
    setSelectedItemIndex(curr, sendNotification);
}

void SoundMenu::setPrev()
{
    auto curr = getSelectedItemIndex();
    if (getItemId(curr) >= _initPresetsBaseID_ || getItemId(curr) == -2) return;
    
    --curr;
    if (getItemId(curr) < 1)
        curr = numSamplerItems + 1;
    
    callAction(curr);
    setSelectedItemIndex(curr, sendNotification);
}

void SoundMenu::callAction(int val)
{
    auto* menu = getRootMenu();
    PopupMenu::MenuItemIterator iter(*menu, true);
    while(iter.next())
    {
        auto& item = iter.getItem();
        if (item.itemID == val - 1)
            if (item.action)
                juce::MessageManager::callAsync(item.action);
    }
}

//=================================================================================================================================

SoundPresetSelComp::SoundPresetSelComp(CommonGUIState& cgsToUse, size_t numIdxToUse, PI::dsp::Sampler& samplerToUse)
    : cgs(cgsToUse)
    , refresher(cgs.state.refresher)
    , numIdx(numIdxToUse)
    , soundSelComboBoxLnF(cgs.skinIdx, int(numIdx))
    , hostManager(cgs.state.hostManager)
    , soundPreset(refresher.soundPresets[numIdx])
    , props (hostManager.fpEditorProps[numIdx])
    , sampler(samplerToUse)
    , soundMenu([&] { onChange(); }, cgs, int(numIdx), numSamplerItems)

    , soundPresetListener(soundPreset.getInfo().giveUpdatesForGUI(), [&] { refresher.startPresetRefresh(); }, false)
    , refreshStateListener(refresher.stateChangeBroadcaster, [&] { refreshStateChanged(); }, false )
    , updateHostName(sampler.updateHostName, [&]{ refresher.startPresetRefresh(); }, false)
{
    setName(EASY_OBFUS("SoundPresetSelectionComp"));

    EA::GUI::Utils::addAndMakeVisible(this, soundMenu);

    setInterceptsMouseClicks(false, true);
    soundMenu.addMouseListener(this, true);
    soundMenu.setLookAndFeel(&soundSelComboBoxLnF);
    
    populateSamplerMenu();

    if (refresher.soundPresetRefreshState == TreeState::refreshComplete)
        PI::callAsyncIfCompExists(this, [&] { treeRefreshCompleted(); });
    
    PI::callAsyncIfCompExists(this,[&]
    {
        hostManager.forwardedProcessors.ForEachWithIdx([&](auto&, auto idx)
        {
            hostManager.showErrorMessageForProblematicPlugin(idx);
        });
    });
}

void SoundPresetSelComp::paint(juce::Graphics& g)
{
    float currWidth = getLocalBounds().toFloat().getWidth();
    float innerCorner = 13.f / figmaWidth * currWidth;
    
    // Rect Background Colour
    if (soundMenu.isPopupActive() || props.hostedPluginWindow)
        (numIdx == 0) ? g.setColour(Colour(180, 159, 76).withAlpha(0.3f)) : g.setColour(Colour(251, 123, 123).withAlpha(0.2f));
    else
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
       
    g.fillRoundedRectangle(getLocalBounds().toFloat(), innerCorner);
}

bool SoundPresetSelComp::hasBackgroundRefreshCompleted()
{
    return refresher.soundPresetRefreshState == TreeState::exchangeTrees || refresher.soundPresetRefreshState == TreeState::refreshComplete;
}

void SoundPresetSelComp::treeRefreshCompleted()
{
    // incase the refreshed preset list is updated with new files, this index value will have changed and we shall update
    // or if user has changed the by selecting a menu item, this will update the currentSelectedID
    populateMenu(refresher.getPresetTree());
    
    updateSelectedID();
    
    updateBoxName();
}

void SoundPresetSelComp::refreshStateChanged()
{
    if (refresher.soundPresetRefreshState == TreeState::shouldRefresh)
    {
        populateMenu(refresher.getPresetTree());
    }

    else if (refresher.soundPresetRefreshState == TreeState::refreshComplete)
    {
        EA::Threads::callAsync([&] { treeRefreshCompleted(); });
    }
}

void SoundPresetSelComp::lookAndFeelChanged()
{
    soundSelComboBoxLnF.themeChanged();
    soundMenu.setLookAndFeel(&soundSelComboBoxLnF);
}

void SoundPresetSelComp::resized()
{
    float static constexpr synthsHeight = 24.f;
    float static constexpr textSize = 14.f / synthsHeight;

    soundSelComboBoxLnF.setFontSize(textSize * getHeight());

    using namespace EA::GUI::Scaling;

    figmaAutoScale(this, soundMenu, 0, 0, 120, 24);
}

void SoundPresetSelComp::mouseDown(const MouseEvent&)
{
    if (!isEnabled())
        return;
    beginDragAutoRepeat(300);
}

void SoundPresetSelComp::updateSelectedID()
{
    switch (hostManager.getHostType(numIdx))
    {
    case HostType::InternalSampler: currentSelectedID = getIdFromPreset(); break;
    case HostType::ExternalSynth:   currentSelectedID = soundPreset.currentSelectedIdx; break;
    case HostType::NoSound:         currentSelectedID = -2; break;
    default:                        currentSelectedID = 1; break;
    }
}

void SoundPresetSelComp::populateMenu(SoundPresetTree& soundPresetTree)
{
    populateSamplerMenu();

    soundMenu.clear(juce::dontSendNotification);
    
    soundMenu.addItem(EASY_OBFUS("choose instrument"), -1);
    soundMenu.setItemEnabled(-1, false);

    soundMenu.addItem(EASY_OBFUS("No Sound"), -2);
    soundMenu.addSeparator();

    auto* menu = soundMenu.getRootMenu();
    
    PopupMenu::MenuItemIterator iter (samplerMenu, false);
    while (iter.next())
        menu->addItem(iter.getItem());

    menu->addSeparator();
    
    PopupMenu subMenu;
    copyFromMenuMapAndUpdateIdx(soundPresetTree.menu, subMenu);
    menu->addSubMenu("My Plugins", subMenu);

    menu->addSeparator();

    bool refreshCompleted = hasBackgroundRefreshCompleted();

    menu->addItem(EASY_OBFUS("ADD VST PLUGINS"), true, false, [&] { skipOnchange = true; addPlugin(); });

    menu->addSeparator();

    menu->addItem(refreshCompleted ? EASY_OBFUS("Refresh Sound Presets") : EASY_OBFUS("Refreshing...")
        , refreshCompleted, false, [&] { skipOnchange = true; refresher.startPresetRefresh(); });
}

void SoundPresetSelComp::updateBoxName()
{
    String name = soundPreset.getInfo().name;

    if (currentSelectedID == -4) // uid for not finding any selectable among the menu items
    {
        if (name != EASY_OBFUS("Default"))
            name = String(EASY_OBFUS("!")) + name;

        soundMenu.setScreenText(name);
    }

    else if (currentSelectedID == -5) // Temporarily display this until the preset refreshes
        soundMenu.setScreenText(name);
    else
        soundMenu.setSelectedId(currentSelectedID, juce::dontSendNotification);
    
    soundMenu.name = name;
}

void SoundPresetSelComp::populateSamplerMenu()
{
    samplerMenu.clear();

    PopupMenu subMenu;
    auto kits = sampler.factoryDir.findChildFiles(File::TypesOfFileToFind::findFiles, false, "*.sPreset");
    kits.sort();
    int i = 1;
    for (auto& kit : kits)
    {
        auto name = kit.getFileNameWithoutExtension().fromFirstOccurrenceOf("- ", false, true);
        
        if (int(numIdx) == 0)
        {
            if (name.containsIgnoreCase("PanFlute")) continue;
            else if (name.containsIgnoreCase("Guzheng")) continue;
        }
        else
        {
            if (name.containsIgnoreCase("HandPan")) continue;
            else if (name.containsIgnoreCase("BassSynth")) continue;
        }
        
        PopupMenu::Item item (kit.getFileNameWithoutExtension().fromFirstOccurrenceOf("- ", false, true));
        item.action = [&, kit]
        {
            kitToLoad = kit;
        };
        item.setID(i);
        subMenu.addItem(item);
        i++;
    }
    numSamplerItems = subMenu.getNumItems();
    samplerMenu.addSubMenu("Eternal Instruments", subMenu);
}

int SoundPresetSelComp::getIdFromPreset()
{
    int id = -4;
    PopupMenu::MenuItemIterator iter (samplerMenu, true);
    while (iter.next())
    {
        auto item = iter.getItem();
        if (sampler.preset.contains(item.text))
        {
            id = item.itemID;
            break;
        }
    }
    return id;
}

void SoundPresetSelComp::addPlugin()
{
    StringArray fileStrings;
    fileStrings.clear();

    File directory;
    
    #if JUCE_WINDOWS
        String formats = "*.vst3,*.dll";
        const auto programFilesDirectory = EA::Files::getCommonInstallationPath().getFullPathName();
        directory = (programFilesDirectory + "\\VstPlugins");
    #elif JUCE_MAC
        String formats = "*.vst,*.vst3,*.component";
        directory = ("/Library/Audio/Plug-Ins/Components");
    #endif

    FileChooser theFileChooser(EASY_OBFUS("Add plugins to host"), directory, formats);
    cgs.state.loadingPlugin.store(true);
    
    if (theFileChooser.browseForMultipleFilesToOpen())
    {
        auto files = theFileChooser.getResults();
        
        for (auto file : files)
            fileStrings.add(file.getFullPathName());
    }
    
    if (!fileStrings.isEmpty())
    {
        PI::callAsyncIfCompExists(this, [&, fileStrings]
        {
            if (cgs.state.pluginScannerThread != nullptr)
            {
                cgs.state.pluginScannerThread->stopThread(1000);
                delete cgs.state.pluginScannerThread;
                cgs.state.pluginScannerThread = nullptr;
            }
            cgs.state.pluginScannerThread = new PluginScannerThread(hostManager, cgs.state.loadingPlugin, fileStrings);
            cgs.state.pluginScannerThread->startThread(Thread::Priority::background);
        });
    }
    else
        cgs.state.loadingPlugin.store(false);
}

void SoundPresetSelComp::onChange()
{
    if (skipOnchange)
        skipOnchange = false;
    else
    {
        auto selected = soundMenu.getSelectedId();

        if (selected != -1)
        {
            String& name = soundPreset.getInfo().name;
            soundPreset.currentSelectedIdx = selected;
            soundPreset.isInitPreset = false;
            StaticInfo& loadedPreset = soundPreset.getInfo();
            loadedPreset.setLastSelectedFile(File());
            cgs.state.comboId = -1;

            if (selected == -2) // No Sound
            {
                cgs.state.volumeIndB[int(numIdx)] = 0.f;
                sampler.preset = "";
                hostManager.setHostType(HostType::NoSound, numIdx);
                cgs.hostChanged++;
                name = EASY_OBFUS("No Sound");
            }
            else if (1 <= selected && selected <= 1000) // Sampler instruments
            {
                hostManager.setHostType(HostType::InternalSampler, numIdx);
                cgs.hostChanged++;
                sampler.preset = kitToLoad.getFileNameWithoutExtension();
                sampler.usingCustomADSRPG = false;
                
                if (sampler.preset.containsIgnoreCase("Marimba"))
                    cgs.state.resetSound(int(numIdx), -26.f);
                else if (sampler.preset.containsIgnoreCase("ConcertHarp"))
                    cgs.state.resetSound(int(numIdx), -16.f);
                else if (sampler.preset.containsIgnoreCase("SynthPluck"))
                    cgs.state.resetSound(int(numIdx), -16.f);
                else
                    cgs.state.resetSound(int(numIdx), -20.f);
                
                sampler.loadMultiKit(kitToLoad);

                name = kitToLoad.getFileNameWithoutExtension().fromFirstOccurrenceOf("- ", false, true);
            }
            else if (_initPresetsBaseID_ <= selected) // Hosted Plugins
            {
                cgs.state.volumeIndB[int(numIdx)] = 0.f;
                sampler.preset = "";
                if (numIdx == 0) cgs.state.arpSoundLock = true;
                
                int const listIdx = selected - _initPresetsBaseID_;

                // This will update the lastCPD and will return if succeeded
                hostManager.setCPD(listIdx, numIdx);

                EA::Threads::callAsync([&]
                {
                    hostManager.setHostType(HostType::ExternalSynth, numIdx, true);
                    cgs.hostChanged++;
                    treeRefreshCompleted();
                    
                    soundPreset.isInitPreset = true;
                    
                    if (!props.hostedPluginWindow)
                        showHideHostedPluginEditor(numIdx, false);
                });
                
                name = props.lastCPD.name;
            }
        }
    }

    cgs.pushFromGUItoProcessor();
    giveAwayKeyboardFocus();
    treeRefreshCompleted();
    repaint();
}

void SoundPresetSelComp::showHideHostedPluginEditor(size_t idx, bool shouldEditorStayOpen)
{
    hostManager.showHidePluginEditor(idx, shouldEditorStayOpen);
}

void SoundPresetSelComp::copyFromMenuMapAndUpdateIdx(MenuMap& menuFrom, juce::PopupMenu& menuTo)
{
    for(auto& [resultID, p] : menuFrom)
    {
        auto& [str, desc] = p;
        auto& info = soundPreset.getInfo();
        auto& identifier = hostManager.fpEditorProps[numIdx].pluginFileOrIdentifier;
        
        String name = str;
        
        if (desc == identifier)
        {
            if(info.isDirty())
                name << "*";
            
            soundPreset.currentSelectedIdx = resultID;
        }
        
        menuTo.addItem(resultID, name, true, false, nullptr);
    }
    
    if (menuFrom.subMenu.size() != 0)
    {
        for(auto& [sbName, sbFrom] : menuFrom.subMenu)
        {
            juce::PopupMenu sbTo;
            copyFromMenuMapAndUpdateIdx(sbFrom, sbTo);
            menuTo.addSubMenu(sbName, sbTo);
        }
    }
}
