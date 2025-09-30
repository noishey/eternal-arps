#include "PluginPresetSelComp.h"


PluginPresetSelComp::PluginPresetSelComp(CommonGUIState& cgsToUse) 
    : Thread ("pluginPresetBackgroundRefresh")
    , cgs        ( cgsToUse )
    , lnf        ( cgs.skinIdx, 0)

    , eaPreset          ( cgs.state.eaPreset )
    , eaPresetTreeA     ( cgs.state.eaPresetTreeA )
    , eaPresetTreeB     ( cgs.state.eaPresetTreeB )
    , eaPresetRefreshState ( cgs.state.eaPresetRefreshState)
    , guiShouldUseTreeA   ( cgs.state.guiShouldUseTreeA)

    , leftClickMenu    ( [&] { onChange(); }, rightClickMenuSize)
    , leftArrow        ( [&] (const MouseEvent&) { leftClickMenu.setPrev(); } )
    , rightArrow       ( [&] (const MouseEvent&) { leftClickMenu.setNext(); } )

    , eaPresetListener  ( eaPreset.getInfo().giveUpdatesForGUI(),   [&] { startPresetRefresh(); }, false)
    , favTabListener(cgs.triggerSaveAsPreset, [&] { savePresetFromFavTab(); }, false)
    , savePresetListener(cgs.savePreset, [&] { savePreset(); treeRefreshCompleted(); }, false)
{
    setName("PluginPresetSelComp");

    EA::GUI::Utils::addAndMakeVisible(this, leftClickMenu, rightArrow, leftArrow);

    setInterceptsMouseClicks(false, true);
    leftClickMenu.addMouseListener(this, false);

    leftClickMenu.setHasFocusOutline(false);
    leftClickMenu.setLookAndFeel(&lnf);
    
    if(eaPresetRefreshState == TreeState::refreshComplete)
        treeRefreshCompleted();
    else
        startPresetRefresh();
}

void PluginPresetSelComp::startPresetRefresh()
{
    eaPresetRefreshState = TreeState::shouldRefresh;
    updateBoxName();

    triggerAsyncUpdate();
}

EAPresetTree& PluginPresetSelComp::getPresetTree(bool forBackgroundRefresh)
{
    // if the alternate tree is used for main usage, the other tree will be used for background refreshing
    bool result = guiShouldUseTreeA.load();

    if(forBackgroundRefresh)
        result = !result;

    if(result)
        return eaPresetTreeA;

    return eaPresetTreeB;
}

void PluginPresetSelComp::handleAsyncUpdate()
{
    checkUserDirectory();
    
    if(eaPresetRefreshState == TreeState::shouldRefresh)
    {
        populateMenu(getPresetTree());
        
        startThread(Priority::normal);
        notify();
    }

    if(eaPresetRefreshState == TreeState::exchangeTrees)
    {
        guiShouldUseTreeA = !guiShouldUseTreeA;

        if (eaPreset.getInfo().name == "Default")
        {
            if (cgs.state.oasis.size() == 0)
            {
                auto& cPresetTree = getPresetTree();

                if (cPresetTree.treeSize > 0) 
                {
                    cPresetTree.currentSelectedId = 1;
                    cPresetTree.loadIndex(1);
                    cgs.loadFirstOasisPreset();
                    cgs.fixOasisSize();
                    cgs.repaintOasis++;
                    cgs.updateHistory++;
                }
                else { //randomise at the start if no preset is present
                    cgs.loadTimeSignBasedOasis();
                    eaPreset.getInfo().name = "Randomised";
                    cPresetTree.currentSelectedId = -5;
                    cgs.updateHistory++;
                }
                
                if (cgs.fromGUI.multiInputPresets[0].uniqueId < 1 && cgs.state.oasis.size() > 0)
                    cgs.fromGUI.multiInputPresets[0] = cgs.state.oasis[0];
            }
        }
        
        treeRefreshCompleted();
 
        eaPresetRefreshState = TreeState::refreshComplete; 
    }
}

void PluginPresetSelComp::treeRefreshCompleted()
{
    // incase the refreshed preset list is updated with new files, this index value will have changed and we shall update
    // or if user has changed the by selecting a menu item, this will update the currentSelectedID
    updateSelectedID();

    populateMenu(getPresetTree());
    
    if (leftClickMenu.isPopupActive())
        leftClickMenu.showPopup();
}

PluginPresetSelComp::~PluginPresetSelComp()
{
    stopThread(1000);
}

void PluginPresetSelComp::run()
{
    while(!threadShouldExit())
    {
        if (eaPresetRefreshState == TreeState::shouldRefresh)
        {
            eaPresetRefreshState = TreeState::refreshing;

            getPresetTree(true).refreshAllPresetDirs([&]()->bool { return refreshingShouldStop(); });

            if(! refreshingShouldStop())
            {
                eaPresetRefreshState = TreeState::exchangeTrees;
                triggerAsyncUpdate();
            }
        }
        else 
            wait(-1);
    }
}

bool PluginPresetSelComp::hasBackgroundRefreshCompleted()
{
    return eaPresetRefreshState == TreeState::exchangeTrees || eaPresetRefreshState == TreeState::refreshComplete;
}

bool PluginPresetSelComp::refreshingShouldStop()
{
    wait(9); // Wait for some time to see if some one tells this thread should stop or a new refresh request has been given
    return threadShouldExit() || eaPresetRefreshState != TreeState::refreshing;
}

void PluginPresetSelComp::lookAndFeelChanged()
{
    leftClickMenu.setLookAndFeel(&getLookAndFeel());
    rightClickMenu.setLookAndFeel(&getLookAndFeel());
}

void PluginPresetSelComp::resized()
{
    using namespace EA::GUI::Scaling;

    figmaAutoScale(this, leftClickMenu, 0.f, 0.f, 209.f, figmaHeight);
    figmaAutoScale(this, leftArrow, 209.f, 0.f, 24.f, figmaHeight);
    figmaAutoScale(this, rightArrow, 233.f, 0.f, 24.f, figmaHeight);
}

void PluginPresetSelComp::mouseDown(const MouseEvent& e)
{
    beginDragAutoRepeat(300);

    if (e.mods.isPopupMenu())
    {
        rightClickMenu.showMenuAsync(

            PopupMenu::Options().withTargetComponent(this)
            .withItemThatMustBeVisible(0)
            .withInitiallySelectedItem(0)
            .withMinimumWidth(getWidth())
            .withMaximumNumColumns(1)
            .withStandardItemHeight(int(getHeight() * 0.8f))        
        );
    }
}

void PluginPresetSelComp::paint(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();
    
    g.setColour(Colour(255, 224, 101));

    //hamburger icon
    float x = 23.f / figmaWidth * cW;
    float y = 13.f / figmaHeight * cH;
    float w = 14.f / figmaWidth * cW;
    float h = 10.f / figmaHeight * cH;
    AffineTransform transform = hamburgerIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
    g.strokePath(hamburgerIcon, PathStrokeType(2.f / figmaWidth * cW, PathStrokeType::beveled, PathStrokeType::rounded), transform);

    //Left Arrow
    x = 215.f / figmaWidth * cW;
    y = 13.f / figmaHeight * cH;
    w = 6.f / figmaWidth * cW;
    h = 10.f / figmaHeight * cH;
    transform = leftArrowIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
    g.fillPath(leftArrowIcon, transform);

    //Right Arrow
    x = 245.25f / figmaWidth * cW;
    transform = rightArrowIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
    g.fillPath(rightArrowIcon, transform);

    //Text/Name
    x = 60.f / figmaWidth * cW;
    w = 137.f / figmaWidth * cW;
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(15.f / figmaHeight * cH));
    g.drawFittedText(boxName.toUpperCase(), int(x), 0, int(w), int(cH), Justification::centred, 1);
}

void PluginPresetSelComp::updateSelectedID()
{
    currentSelectedID = getPresetTree().currentSelectedId;
}

void PluginPresetSelComp::populateMenu(EAPresetTree& cPresetTree)
{
    populateRightClickMenu();

    leftClickMenu.clear(juce::dontSendNotification);

    auto* menu = leftClickMenu.getRootMenu();

    PopupMenu::MenuItemIterator iterator(cPresetTree.menu, false);
    while (iterator.next())
    {
        auto& folder = iterator.getItem();
        if (folder.text.equalsIgnoreCase("Presets"))
        {
            PopupMenu::MenuItemIterator folderItr(*folder.subMenu, false);
            while (folderItr.next())
            {
                auto item = folderItr.getItem();
                item.text = item.text.fromFirstOccurrenceOf("-", false, false);
                menu->addItem(item);
            }

            menu->addSeparator();
        }
        else if (folder.text.equalsIgnoreCase("User Presets"))
        {
            menu->addItem(folder);
            menu->addItem(EASY_OBFUS("Open User Presets Folder"), true, false, [&] {skipOnchange = true; openUserPresetsFolder(); });
            menu->addSeparator();
        }
        else
            menu->addItem(folder);
    }
    
    // Appends the right click menu to this left click menu
    
    bool savePresetShouldBeEnabled = !eaPreset.getInfo().factory;
    menu->addItem(EASY_OBFUS("Save")          , savePresetShouldBeEnabled, false, [&] {skipOnchange = true; savePreset(); treeRefreshCompleted(); });
    menu->addItem(EASY_OBFUS("Save as a new Arp Preset")         , true, false, [&] {skipOnchange = true; savePresetAs(); startPresetRefresh(); });
    menu->addItem(EASY_OBFUS("Import Arp Preset")                , true, false, [&] {skipOnchange = true; loadPreset(); startPresetRefresh();  });
    bool refreshCompleted = hasBackgroundRefreshCompleted();
    menu->addItem(refreshCompleted ? "Refresh List" : "Refreshing ...", refreshCompleted, false, [&] {skipOnchange = true; startPresetRefresh(); });

    menu->addSeparator();
    menu->addItem(EASY_OBFUS("Init Preset")                        , true, false, [&] {skipOnchange = true; initPreset(); startPresetRefresh();  });


    updateBoxName();
}

void PluginPresetSelComp::updateBoxName()
{
    boxName = eaPreset.getInfo().name;
    
    if(eaPreset.getInfo().isDirty() && !boxName.endsWithChar('*'))
        boxName << '*';

    if (currentSelectedID == -4) // uid for not finding any selectable among the menu items
    {
        if (boxName != "Default" && (boxName != "Default*") && (boxName != "Init") && (boxName != "Init*"))
                boxName = "!" + boxName;

        leftClickMenu.setScreenText(boxName);
    }
    else if (currentSelectedID == -5) // Init/Unnamed
        leftClickMenu.setScreenText(boxName);

    else 
        leftClickMenu.setSelectedId(currentSelectedID, juce::dontSendNotification);
}

void PluginPresetSelComp::populateRightClickMenu()
{
    rightClickMenu.clear(); //if num items changed here, update the number in PresetMenu::setNext(), setPrev()

    bool savePresetShouldBeEnabled = !eaPreset.getInfo().factory;
    bool refreshCompleted = hasBackgroundRefreshCompleted();

    rightClickMenu.addItem(refreshCompleted ? "Refresh Arp Presets" : "Refreshing..."
                                                    , refreshCompleted, false, [&] { startPresetRefresh(); });
    rightClickMenu.addSeparator();

    rightClickMenu.addItem(EASY_OBFUS("Open User Presets Folder")           , true, false, [&] { openUserPresetsFolder(); });
    rightClickMenu.addItem(EASY_OBFUS("Save")          , savePresetShouldBeEnabled, false, [&] { savePreset(); treeRefreshCompleted(); });
    rightClickMenu.addItem(EASY_OBFUS("Save as a new Arp Preset")         , true, false, [&] { savePresetAs(); startPresetRefresh(); });
    rightClickMenu.addItem(EASY_OBFUS("Import Arp Preset")                , true, false, [&] { loadPreset(); startPresetRefresh();  });

    rightClickMenu.addSeparator();
    rightClickMenu.addItem(EASY_OBFUS("Init Preset")                        , true, false, [&] { initPreset(); startPresetRefresh();  });
    
    rightClickMenuSize = rightClickMenu.getNumItems();
}

void PluginPresetSelComp::onChange()
{
    if(skipOnchange)
        skipOnchange = false;
    else
    {
        int selected = leftClickMenu.getSelectedId();
        auto& cPresetTree = getPresetTree();

        // responsible for loading the data from the cPreset file to plugin
        if (1 <= selected && selected <= cPresetTree.treeSize)
        {
            cPresetTree.currentSelectedId = selected;
            cPresetTree.loadIndex(selected);
            
            //Update GUI after loading Preset
            cgs.loadFirstOasisPreset();
            cgs.fixOasisSize();
            cgs.updateHistory++;
            getParentComponent()->repaint();
            
#if !JucePlugin_IsMidiEffect
            // Update other state vars
            if (!cgs.state.arpSoundLock)
            {
                if (cgs.state.sampler1.preset.containsIgnoreCase("Marimba"))
                    cgs.state.resetSound(0, -26.f);
                else if (cgs.state.sampler1.preset.containsIgnoreCase("ConcertHarp"))
                    cgs.state.resetSound(0, -16.f);
                else if (cgs.state.sampler1.preset.containsIgnoreCase("SynthPluck"))
                    cgs.state.resetSound(0, -16.f);
                else
                    cgs.state.resetSound(0, -20.f);
            }
#endif
        }
    }

    treeRefreshCompleted();
}

void PluginPresetSelComp::openUserPresetsFolder() {  userDir.revealToUser(); }

void PluginPresetSelComp::openFactoryPresetsFolder() {  factoryDir.revealToUser(); }

void PluginPresetSelComp::savePreset()
{    
    File lastSelectedFile = eaPreset.getInfo().getLastSelectedFile();
    bool nameCheckResult = lastSelectedFile.getFileNameWithoutExtension() == eaPreset.getInfo().name;

    if (lastSelectedFile.existsAsFile() && nameCheckResult)
    {
        Description desc(lastSelectedFile);

        if(eaPreset.isCompatible(desc.info))
            EA::Presets::Helpers::saveFile(eaPreset, lastSelectedFile);
    }
    else
        savePresetAs();
}

void PluginPresetSelComp::savePresetAs()
{
    checkUserDirectory(); 

    FileChooser theFileChooser("Save as a new Arp Preset", userDir, "*." + eaPreset.getPresetExtension());

    if (theFileChooser.browseForFileToSave(true))    
    {
        File fileToBeSaved = theFileChooser.getResult();
        EA::Presets::Helpers::saveFile(eaPreset, fileToBeSaved);
    }
}

void PluginPresetSelComp::savePresetFromFavTab()
{
    Vector<ArpPreset>oasis;

    for (int i = 0; i < cgs.favTabPresetsToSave.size(); i++)
            oasis.push_back(cgs.favTabPresetsToSave[i]);

    if ((oasis.size() == 0)) jassertfalse;

#if !JucePlugin_IsMidiEffect
    EternalArpsPreset eaFavPreset{ oasis, cgs.state.refresher, cgs.state.sampler1, cgs.state.arpSoundLock };
#else
    EternalArpsPreset eaFavPreset{ oasis };
#endif

    checkUserDirectory();
    FileChooser theFileChooser("Save as a new Arp Preset", userDir, "*." + eaFavPreset.getPresetExtension());

    if (theFileChooser.browseForFileToSave(true))
    {
        File fileToBeSaved = theFileChooser.getResult();
        EA::Presets::Helpers::saveFile(eaFavPreset, fileToBeSaved);
        startPresetRefresh();
        cgs.triggerClearAllPresets++;
    }
}

void PluginPresetSelComp::initPreset() 
{    
    eaPreset.initPreset();

    cgs.state.params.notesCount->beginChangeGesture();
    cgs.state.params.notesCount.set(7);
    cgs.state.params.notesCount->endChangeGesture();

    cgs.state.params.fOffset->beginChangeGesture();
    cgs.state.params.fOffset.set(0.f);
    cgs.state.params.fOffset->endChangeGesture();

    cgs.state.params.evenOffset->beginChangeGesture();
    cgs.state.params.evenOffset.set(0.f);
    cgs.state.params.evenOffset->endChangeGesture();

    cgs.state.params.globalOffset->beginChangeGesture();
    cgs.state.params.globalOffset.set(0.f);
    cgs.state.params.globalOffset->endChangeGesture();

    cgs.state.params.gate->beginChangeGesture();
    cgs.state.params.gate.set(0.1f);
    cgs.state.params.gate->endChangeGesture();

    cgs.state.oasis.clear();
    cgs.fixOasisSize();

    cgs.selRing = -1;
    cgs.selFavIdx = -1;
    cgs.selPresetMakerIdx = -1;

    cgs.state.loopLength.store(4);

    cgs.recreateMainWindow++;
}

void PluginPresetSelComp::loadPreset()
{
    checkUserDirectory();

    FileChooser theFileChooser("Import Arp Preset", userDir, "*." + eaPreset.getPresetExtension());

    if (theFileChooser.browseForFileToOpen())
    {
        File fileToLoad = theFileChooser.getResult();
        Description desc(fileToLoad);

        if (eaPreset.isCompatible(desc.info))
        {
            EA::Presets::Helpers::loadFile(eaPreset, fileToLoad);
            importPresetToPresetFolder();
        }
    }
}

void PluginPresetSelComp::checkUserDirectory()
{
    if(! userDir.hasWriteAccess())
    {
        File presetsDir = EA::Files::getAppsUserDocumentsDir();
        presetsDir.setReadOnly(false, true);
    }
    
    if(userDir.exists())
    {
        if(! userDir.isDirectory())
        {
            userDir.moveFileTo(userDir.getNonexistentSibling());
            userDir.createDirectory();
        }
    }
    else
        userDir.createDirectory();
}

File PluginPresetSelComp::getPresetFileInUserFolder()
{
    return userDir
        .getChildFile(eaPreset.getInfo().name)
        .withFileExtension(eaPreset.getPresetExtension());
}

void PluginPresetSelComp::importPresetToPresetFolder()
{
    auto eaPresetFile = getPresetFileInUserFolder();
    String nameToCheck = eaPreset.getInfo().name;

    for (int i = 1; eaPresetFile.existsAsFile(); i++)
    {
        eaPreset.getInfo().name = nameToCheck + "(" + String(i) + ")";
        eaPresetFile = getPresetFileInUserFolder();
    }

    EA::Presets::Helpers::saveFile(eaPreset, eaPresetFile);
}

void PluginPresetSelComp::setMenuID()
{
    PopupMenu::MenuItemIterator iterator(*leftClickMenu.getRootMenu(), false);
    while (iterator.next())
    {
        auto& menuItem = iterator.getItem();

        if (menuItem.subMenu)
        {
            PopupMenu::MenuItemIterator subMenuIter(*menuItem.subMenu.get(), false);
            while (subMenuIter.next())
            {
                auto& subMenu = subMenuIter.getItem();

                if (subMenu.subMenu)
                {
                    PopupMenu::MenuItemIterator subSubMenuIter(*subMenu.subMenu.get(), false);
                    while (subSubMenuIter.next())
                    {
                        auto& menuName = subSubMenuIter.getItem().text;
                        auto& presetName = eaPreset.getInfo().name;
                        if (menuName == presetName)
                        {
                            leftClickMenu.setSelectedId(subSubMenuIter.getItem().itemID);
                            break;
                        }
                    }
                }
            }
        }
    }
}
