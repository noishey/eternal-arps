/*
  ==============================================================================

   This file is part of the JUCE library.
   Copyright (c) 2020 - Raw Material Software Limited

   JUCE is an open source library subject to commercial or open-source
   licensing.

   By using JUCE, you agree to the terms of both the JUCE 6 End-User License
   Agreement and JUCE Privacy Policy (both effective as of the 16th June 2020).

   End User License Agreement: www.juce.com/juce-6-licence
   Privacy Policy: www.juce.com/juce-privacy-policy

   Or: You may also use this code under the terms of the GPL v3 (see
   www.gnu.org/licenses).

   JUCE IS PROVIDED "AS IS" WITHOUT ANY WARRANTY, AND ALL WARRANTIES, WHETHER
   EXPRESSED OR IMPLIED, INCLUDING MERCHANTABILITY AND FITNESS FOR PURPOSE, ARE
   DISCLAIMED.

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MainHostWindow.h"

class Superprocess : private ChildProcessCoordinator
{
public:
    explicit Superprocess()
    {

#if JUCE_DEBUG
        int timeMs = 0;
#else
        int timeMs = 0;
#endif
        launchWorkerProcess(File::getSpecialLocation(File::currentExecutableFile), processUID, timeMs, 0);
        PILOG("Superprocess::Superprocess() launchWorkerProcess launched...", this);
    }

    enum class State
    {
        timeout,
        gotResult,
        connectionLost,
    };

    struct Response
    {
        State state;
        std::unique_ptr<XmlElement> xml;
    };

    Response getResponse()
    {
        std::unique_lock<std::mutex> lock{ mutex };

        if (!condvar.wait_for(lock, std::chrono::milliseconds{ 50 }, [&] { return gotResult || connectionLost; }))
            return { State::timeout, nullptr };

        const auto state = connectionLost ? State::connectionLost : State::gotResult;
        connectionLost = false;
        gotResult = false;

        return { state, std::move(pluginDescription) };
    }

    using ChildProcessCoordinator::sendMessageToWorker;

private:
    void handleMessageFromWorker(const MemoryBlock& mb) override
    {
        const std::lock_guard<std::mutex> lock{ mutex };
        PILOG("Superprocess::handleMessageFromWorker()", this);      
        pluginDescription = parseXML(mb.toString());
        gotResult = true;
        condvar.notify_one();

    }

    void handleConnectionLost() override
    {
        const std::lock_guard<std::mutex> lock{ mutex };
        PILOG("Superprocess::handleConnectionLost()", this);
        connectionLost = true;
        condvar.notify_one();
    }

    std::mutex mutex;
    std::condition_variable condvar;

    std::unique_ptr<XmlElement> pluginDescription;
    bool connectionLost = false;
    bool gotResult = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Superprocess)
};

class CustomPluginScanner  : public CustomKnownPluginList::CustomScanner,
                             private ChangeListener
{
public:
    CustomPluginScanner()
    {
        PILOG("CustomPluginScanner::CustomPluginScanner()", this);

        if (auto* file = getAppProperties().getCommonSettings(true))
            file->addChangeListener (this);

        changeListenerCallback (nullptr);
    }

    ~CustomPluginScanner() override
    {
        PILOG("CustomPluginScanner::~CustomPluginScanner()", this);

        if (auto* file = getAppProperties().getCommonSettings(true))
            file->removeChangeListener (this);
    }

    bool findPluginTypesFor (AudioPluginFormat& format,
                             OwnedArray<CustomPluginDescription>& result,
                             const String& fileOrIdentifier, bool customScan = false) override
    {
        String message;
        message << "CustomPluginScanner::findPluginTypesFor()" << " Sending message to scan: " << fileOrIdentifier;
        PILOG_UNOBFUS(message, this);

        if (addPluginDescriptions (format.getName(), fileOrIdentifier, result))
            return true;

        superprocess = nullptr;
        return false;
    }

    void scanFinished() override
    {
        PILOG("CustomPluginScanner::scanFinished()", this);
        superprocess = nullptr;
    }

private:    

    /*  Scans for a plugin with format 'formatName' and ID 'fileOrIdentifier' using a subprocess,
        and adds discovered plugin descriptions to 'result'.

        Returns true on success.

        Failure indicates that the subprocess is unrecoverable and should be terminated.
    */
    bool addPluginDescriptions(const String& formatName,
        const String& fileOrIdentifier,
        OwnedArray<CustomPluginDescription>& result)
    {
        if (superprocess == nullptr)
            superprocess = std::make_unique<Superprocess>();

        MemoryBlock block;
        MemoryOutputStream stream{ block, true };
        stream.writeString(formatName);
        stream.writeString(fileOrIdentifier);

        if (!superprocess->sendMessageToWorker(block))
            return false;

        for (;;)
        {
            if (shouldExit())
                return true;

            const auto response = superprocess->getResponse();

            if (response.state == Superprocess::State::timeout)
                continue;

            if (response.xml != nullptr)
            {
                for (const auto* item : response.xml->getChildIterator())
                {
                    auto desc = std::make_unique<CustomPluginDescription>();

                    if (desc->loadFromXml(*item))
                        result.add(std::move(desc));
                }
            }

            return (response.state == Superprocess::State::gotResult);
        }
    }

    void changeListenerCallback (ChangeBroadcaster*) override
    {
    }

    std::unique_ptr<Superprocess> superprocess;

    bool gotResponse = false;
    bool connectionLost = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CustomPluginScanner)
};

//==============================================================================
class MainHostWindow::PluginListWindow  : public DocumentWindow
{
public:
    PluginListWindow (MainHostWindow& mw, AudioPluginFormatManager& pluginFormatManager, bool shouldScanOnStartup)
        : DocumentWindow ("",
                          LookAndFeel::getDefaultLookAndFeel().findColour (ResizableWindow::backgroundColourId),
                          0),
          owner (mw)
    {
        PILOG("PluginListWindow::PluginListWindow()", this);

        auto deadMansPedalFile = getAppProperties().getCommonSettings(true)
                                   ->getFile().getSiblingFile ("BlackListedPlugins").withFileExtension("txt");

        setContentOwned (new CustomPluginListComponent (pluginFormatManager,
                                                        owner.knownPluginList,
                                                        deadMansPedalFile,
                                                        getAppProperties().getCommonSettings(true),
            true, shouldScanOnStartup), true);

        setResizable (false, false);
        setTitleBarHeight(0);
        setVisible (true);
    }

    ~PluginListWindow() override
    {
        PILOG("PluginListWindow::~PluginListWindow()", this);

        clearContentComponent();
    }

    void closeButtonPressed() override
    {
        owner.pluginListWindow = nullptr;
    }

private:
    MainHostWindow& owner;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginListWindow)
};

//==============================================================================
MainHostWindow::MainHostWindow(bool shouldScanOnStartup)
    : DocumentWindow ("Eternal Arps - Plugin Scanner",
                      LookAndFeel::getDefaultLookAndFeel().findColour (ResizableWindow::backgroundColourId),
                      DocumentWindow::allButtons)
{
    PILOG("MainHostWindow::MainHostWindow()", this);

#if JUCE_PLUGINHOST_AU && (JUCE_MAC || JUCE_IOS)
    formatManager.addFormat (new AudioUnitPluginFormat());
#endif

#if JUCE_PLUGINHOST_VST && (JUCE_MAC || JUCE_WINDOWS || JUCE_LINUX || JUCE_BSD || JUCE_IOS)
    formatManager.addFormat (new VSTPluginFormat());
#endif

#if JUCE_PLUGINHOST_VST3 && (JUCE_MAC || JUCE_WINDOWS || JUCE_LINUX || JUCE_BSD)
    formatManager.addFormat (new VST3PluginFormat());
#endif

    auto safeThis = SafePointer<MainHostWindow> (this);
    RuntimePermissions::request (RuntimePermissions::recordAudio,
                                 [safeThis] (bool granted) mutable
                                 {
                                     auto savedState = getAppProperties().getCommonSettings(true)->getXmlValue ("audioDeviceState");
                                     safeThis->deviceManager.initialise (granted ? 256 : 0, 256, savedState.get(), true);
                                 });

   #if JUCE_IOS || JUCE_ANDROID
    setFullScreen (true);
   #else
    setResizable (true, true);
    setResizeLimits (500, 400, 950, 600);
    centreWithSize (1000, 700);
   #endif

    knownPluginList.setCustomScanner (std::make_unique<CustomPluginScanner>());

    pluginListWindow.reset(new PluginListWindow(*this, formatManager, shouldScanOnStartup));

    openPluginList();

    restoreWindowStateFromString (getAppProperties().getCommonSettings(true)->getValue ("mainWindowPos"));

    setVisible (true);

    if (auto savedPluginList = getAppProperties().getCommonSettings(true)->getXmlValue ("pluginList"))
        knownPluginList.recreateFromXml (*savedPluginList);

    for (auto& t : internalTypes)
        knownPluginList.addType(t);

    pluginSortMethod = CustomKnownPluginList::sortAlphabetically;

    knownPluginList.addChangeListener (this);

    addKeyListener (getCommandManager().getKeyMappings());

    Process::setPriority (Process::RealtimePriority);

   #if JUCE_MAC
    setMacMainMenu (this);
   #else
    setMenuBar (this);
   #endif

    getCommandManager().setFirstCommandTarget (this);
}

MainHostWindow::~MainHostWindow()
{
    PILOG("MainHostWindow::~MainHostWindow()", this);

    pluginListWindow = nullptr;
    knownPluginList.removeChangeListener (this);

    getAppProperties().getCommonSettings(true)->setValue ("mainWindowPos", getWindowStateAsString());
    clearContentComponent();

  #if ! (JUCE_ANDROID || JUCE_IOS)
   #if JUCE_MAC
    setMacMainMenu (nullptr);
   #else
    setMenuBar (nullptr);
   #endif
  #endif
}

void MainHostWindow::openPluginList()
{
    setContentNonOwned(pluginListWindow.get(), false);
}

void MainHostWindow::closeButtonPressed()
{
    tryToQuitApplication();
}

struct AsyncQuitRetrier  : private Timer
{
    AsyncQuitRetrier()   { startTimer (500); }

    void timerCallback() override
    {
        stopTimer();
        delete this;

        if (auto app = JUCEApplicationBase::getInstance())
            app->systemRequestedQuit();
    }
};

void MainHostWindow::tryToQuitApplication()
{
    PILOG("MainHostWindow::tryToQuitApplication()", this);

    if (ModalComponentManager::getInstance()->cancelAllModalComponents())
    {
        PILOG("creating AsyncQuitRetrier()", this);
        new AsyncQuitRetrier();
        return;
    }

    JUCEApplication::quit();
}

void MainHostWindow::changeListenerCallback (ChangeBroadcaster* changed)
{
    if (changed == &knownPluginList)
    {
        menuItemsChanged();

        // save the plugin list every time it gets changed, so that if we're scanning
        // and it crashes, we've still saved the previous ones
        if (auto savedPluginList = std::unique_ptr<XmlElement> (knownPluginList.createXml()))
        {
            getAppProperties().getCommonSettings(true)->setValue ("pluginList", savedPluginList.get());
            getAppProperties().saveIfNeeded();
        }
    }
}

StringArray MainHostWindow::getMenuBarNames()
{
    StringArray names;
    names.add ("File");
    return names;
}

PopupMenu MainHostWindow::getMenuForIndex (int topLevelMenuIndex, const String& /*menuName*/)
{
    PopupMenu menu;

    if (topLevelMenuIndex == 0)
    {
        // "File" menu
       #if ! (JUCE_IOS || JUCE_ANDROID)
        menu.addCommandItem (&getCommandManager(), CommandIDs::exportDevFile);
       #endif
    }

    return menu;
}

void MainHostWindow::menuItemSelected (int menuItemID, int /*topLevelMenuIndex*/)
{
    if (menuItemID >= 200 && menuItemID < 210)
    {
             if (menuItemID == 200)     pluginSortMethod = CustomKnownPluginList::defaultOrder;
        else if (menuItemID == 201)     pluginSortMethod = CustomKnownPluginList::sortAlphabetically;
        else if (menuItemID == 202)     pluginSortMethod = CustomKnownPluginList::sortByCategory;
        else if (menuItemID == 203)     pluginSortMethod = CustomKnownPluginList::sortByManufacturer;
        else if (menuItemID == 204)     pluginSortMethod = CustomKnownPluginList::sortByFileSystemLocation;

        getAppProperties().getCommonSettings(true)->setValue ("pluginSortMethod", (int) pluginSortMethod);

        menuItemsChanged();
    }
}

void MainHostWindow::addPluginsToMenu (PopupMenu& m)
{
    m.addSeparator();

    pluginDescriptions = knownPluginList.getTypes();
    CustomKnownPluginList::addToMenu (m, pluginDescriptions, pluginSortMethod);
}

CustomPluginDescription MainHostWindow::getChosenType (const int menuID) const
{
    if (menuID >= 1 && menuID < (int)(1 + internalTypes.size()))
        return internalTypes[(size_t)(menuID - 1)];

    return pluginDescriptions[CustomKnownPluginList::getIndexChosenByMenu (pluginDescriptions, menuID)];
}

//==============================================================================
ApplicationCommandTarget* MainHostWindow::getNextCommandTarget()
{
    return findFirstTargetParentComponent();
}

void MainHostWindow::getAllCommands (Array<CommandID>& commands)
{
    // this returns the set of all commands that this target can perform..
    const CommandID ids[] = {  CommandIDs::exportDevFile, };
    commands.addArray (ids, numElementsInArray (ids));
}

void MainHostWindow::getCommandInfo (const CommandID commandID, ApplicationCommandInfo& result)
{
    const String category ("General");

    switch (commandID)
    {
    case CommandIDs::exportDevFile:
        result.setInfo("Export log files",
            "Compresses and exports the report files",
            category, 0);
        result.defaultKeypresses.add(KeyPress('s', ModifierKeys::altModifier | ModifierKeys::commandModifier, 0));
        break;

    default:
        break;
    }
}

void MainHostWindow::exportDevCompressedFile()
{
    PILOG("Exporting Eternal Arps log report.zip", this);
    File dir = FileUtils::getAppFolder();
    auto fileList = dir.findChildFiles(File::findFiles, true);

    ZipFile::Builder zipBuilder;

    for (auto& item : fileList)
        zipBuilder.addFile(item, 0);

    auto compressedOut = File::getSpecialLocation(File::userDesktopDirectory).getChildFile("Eternal Arps log report").withFileExtension("zip");

    if (!compressedOut.existsAsFile() || compressedOut.deleteFile())
    {
        juce::FileOutputStream outStream(compressedOut);
        double progress;

        zipBuilder.writeToStream(outStream, &progress);

        PILOG("Finished exporting...", this);

        AlertWindow::showMessageBoxAsync(MessageBoxIconType::InfoIcon,
            TRANS("Sucess"),
            "Finshed Exporting the \"Eternal Arps log report.zip\" to the desktop. Send it to support@pitchinnovations.com");
    }
    else
    {
        PILOG("Export failed, file in use?", this);
        AlertWindow::showMessageBoxAsync(MessageBoxIconType::WarningIcon,
            TRANS("Couldn't create plugin"),
            "Close any other programs that might be using it and try again");
    }
}

bool MainHostWindow::perform (const InvocationInfo& info)
{
    switch (info.commandID)
    {
    
    case CommandIDs::exportDevFile:
        exportDevCompressedFile();
        break;
  
    default:
        return false;
    }

    return true;
}

bool MainHostWindow::isInterestedInFileDrag (const StringArray&)
{
    return true;
}

void MainHostWindow::fileDragEnter (const StringArray&, int, int)
{
}

void MainHostWindow::fileDragMove (const StringArray&, int, int)
{
}

void MainHostWindow::fileDragExit (const StringArray&)
{
}

void MainHostWindow::filesDropped (const StringArray& files, int, int)
{
    OwnedArray<CustomPluginDescription> typesFound;
    knownPluginList.scanAndAddDragAndDroppedFiles (formatManager, files, typesFound);
}
