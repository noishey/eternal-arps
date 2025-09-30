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
#include "UI/MainHostWindow.h"
#include "UI/Colors.h"

#if ! (JUCE_PLUGINHOST_VST || JUCE_PLUGINHOST_VST3 || JUCE_PLUGINHOST_AU)
 #error "If you're building the audio plugin host, you probably want to enable VST and/or AU support"
#endif

class PluginScannerSubprocess : private ChildProcessWorker,
                                private AsyncUpdater
{
public:
    PluginScannerSubprocess()
    {
        PILOG("PluginScannerSubprocess::PluginScannerSubprocess()", this);

#if JUCE_PLUGINHOST_AU && (JUCE_MAC || JUCE_IOS)
        formatManager.addFormat (new AudioUnitPluginFormat());
#endif

#if JUCE_PLUGINHOST_VST && (JUCE_MAC || JUCE_WINDOWS || JUCE_LINUX || JUCE_BSD || JUCE_IOS)
        formatManager.addFormat (new VSTPluginFormat());
#endif

#if JUCE_PLUGINHOST_VST3 && (JUCE_MAC || JUCE_WINDOWS || JUCE_LINUX || JUCE_BSD)
        formatManager.addFormat (new VST3PluginFormat());
#endif
    }

    void setScanner(bool isScannerProcess)
    {
        isScanningProcess = isScannerProcess;
    }

    using ChildProcessWorker::initialiseFromCommandLine;

private:
    void handleMessageFromCoordinator (const MemoryBlock& mb) override
    {
        PILOG("PluginScannerSubprocess::handleMessageFromCoordinator()", this);
        
        if (mb.isEmpty())
        {
            PILOG("PluginScannerSubprocess::handleMessageFromCoordinator() returning empty", this);
            return;
        }

        PILOG("PluginScannerSubprocess::handleMessageFromCoordinator() waiting for mutex if(!doscan(mb)", this);
        {
            PILOG("PluginScannerSubprocess::handleMessageFromCoordinator() got the mutex for if(!doscan(mb)", this);

            const std::lock_guard<std::mutex> lock(mutex);
            pendingBlocks.emplace(mb);
        }

        PILOG("PluginScannerSubprocess::handleMessageFromCoordinator() calling triggerAsyncUpdate()", this);
        triggerAsyncUpdate();
        PILOG("PluginScannerSubprocess::handleMessageFromCoordinator() called triggerAsyncUpdate()", this);
    }

    void handleConnectionLost() override
    {        
        PILOG("PluginScannerSubprocess::handleConnectionLost()", this);
        JUCEApplicationBase::quit();
    }

    // It's important to run the plugin scan on the main thread!
    void handleAsyncUpdate() override
    {

#if JUCE_DEBUG
        if (init)
        {
            //while(! Process::isRunningUnderDebugger())
                //Time::waitForMillisecondCounter(Time::getMillisecondCounter() + 1000);

            init = false;
        }
#endif

        PILOG("PluginScannerSubprocess::handleAsyncUpdate()", this);
        
        for (;;)
        {
            const auto block = [&]() -> MemoryBlock
            {
                PILOG("PluginScannerSubprocess::handleAsyncUpdate() waiting for mutex", this);

                const std::lock_guard<std::mutex> lock(mutex);

                PILOG("PluginScannerSubprocess::handleAsyncUpdate() got the mutex successfully", this);
                
                if (pendingBlocks.empty())
                    return {};

                auto out = std::move(pendingBlocks.front());
                pendingBlocks.pop();

                PILOG("PluginScannerSubprocess::handleAsyncUpdate() returning block out", this);

                return out;
            }();

            if (block.isEmpty())
            {
                PILOG("PluginScannerSubprocess::handleAsyncUpdate() block is empty, returning", this);
                return;
            }

            PILOG("PluginScannerSubprocess::handleAsyncUpdate() calling doScan(block)", this);

            doScan(block);
        }

        PILOG("PluginScannerSubprocess::handleAsyncUpdate() END completed, returning ", this);
    }

    bool doScan(const MemoryBlock& block)
    {
        PILOG("PluginScannerSubprocess::doScan()", this);

        MemoryInputStream stream{ block, false };
        PILOG("MemoryInputStream stream{ block, false };", this);
        const auto formatName = stream.readString();
        PILOG("const auto formatName = stream.readString();", this);
        const auto identifier = stream.readString();
        PILOG("const auto identifier = stream.readString();", this);

        PILOG_UNOBFUS("[Subprocess Scanning] " + identifier + " [" + formatName + "]", this);

        PluginDescription pd;
        pd.fileOrIdentifier = identifier;
        pd.uniqueId = pd.deprecatedUid = 0;

        const auto matchingFormat = [&]() -> AudioPluginFormat*
        {
            for (auto* format : formatManager.getFormats())
                if (format->getName() == formatName)
                    return format;

            return nullptr;
        }();

        if (matchingFormat == nullptr
            || (!MessageManager::getInstance()->isThisTheMessageThread()
                && !matchingFormat->requiresUnblockedMessageThreadDuringCreation(pd)))
        {
            PILOG("PluginScannerSubprocess::doScan() returning false if(matchingFormat == ...", this);
            return false;
        }

        OwnedArray<PluginDescription> results;
        PILOG_UNOBFUS("PluginScannerSubprocess::doScan() formatName: " + formatName + " | identifier: " + identifier, this);
        matchingFormat->findAllTypesForFile(results, identifier);
        String resul = results.isEmpty() ? "empty" : "available";
        PILOG_UNOBFUS("[150 for]Results " + resul, this);
        sendPluginDescriptions(results);

        PILOG("PluginScannerSubprocess::doScan() returning true", this);
        return true;
    }

    void sendPluginDescriptions(const OwnedArray<PluginDescription>& results)
    {
        PILOG("PluginScannerSubprocess::sendPluginDescriptions(const OwnedArray<PluginDescription>& results)", this);

        XmlElement xml("LIST");

        for (const auto& desc : results)
            xml.addChildElement(desc->createXml().release());

        const auto str = xml.toString();
        
        PILOG_UNOBFUS(str, this);
        
        if (sendMessageToCoordinator({ str.toRawUTF8(), str.getNumBytesAsUTF8() }))
        {
            PILOG("PluginScannerSubprocess::sendPluginDescriptions(const OwnedArray<PluginDescription>& results) successfully sent the message To coordinator", this);
        }
        else
        {
            PILOG("PluginScannerSubprocess::sendPluginDescriptions(const OwnedArray<PluginDescription>& results) message not sent", this);
        }
    }

    std::mutex mutex;
    std::queue<MemoryBlock> pendingBlocks;

    // After construction, this will only be accessed by doScan so there's no need
    // to worry about synchronisation.
    AudioPluginFormatManager formatManager;

#if JUCE_WINDOWS || JUCE_DEBUG
    bool init = true;
#endif
    std::atomic<bool> isScanningProcess = false;
};

class LatoLNF: public LookAndFeel_V4
{
public:
    
    LatoLNF()
    {
        getCurrentColourScheme().setUIColour(ColourScheme::widgetBackground, Colors::titlebarBlack());
        setColour(ResizableWindow::backgroundColourId, Colors::titlebarBlack());
        setColour(DocumentWindow::ColourIds::textColourId, Colors::pureWhite());

        //setColour(PopupMenu::backgroundColourId, Colors::backgroundWhite());
        setColour(PopupMenu::highlightedTextColourId, Colors::black());
        setColour(PopupMenu::highlightedBackgroundColourId, Colors::yellow().withSaturation(0.60f));
        //setColour(PopupMenu::highlightedTextColourId, Colors::black());

        Typeface::Ptr tface = Typeface::createSystemTypefaceFor(BinaryData::Lato_ttf, BinaryData::Lato_ttfSize);
        setDefaultSansSerifTypeface(tface);

        setUsingNativeAlertWindows(false);
    }
};

//==============================================================================
class PluginHostApp  : public JUCEApplication,
                       private AsyncUpdater
{
public:
    PluginHostApp() = default;
    /** A handy tool for converting a boolean to a string

        @param state
        @param useYesNo For a state of "true"; the result will be either "Yes" or "True".
                            For a state of "false"; the result will be either "No" or "False".
    */
    inline String booleanToString (bool state, bool useYesNo = false)
    {
        return state ? (useYesNo ? TRANS ("Yes") : TRANS ("True"))
                     : (useYesNo ? TRANS ("No") : TRANS ("False"));
    }

    void initialise (const String& commandLine) override
    {
        LookAndFeel::setDefaultLookAndFeel(&lnf);        

        auto scannerSubprocess = std::make_unique<PluginScannerSubprocess>();

        if (scannerSubprocess->initialiseFromCommandLine (commandLine, processUID))
        {            
            scannerSubprocess->setScanner(true);
            storedScannerSubprocess = std::move (scannerSubprocess);
            PILOG("SCANNER STARTED....", this);
            return;
        }

        PILOG("APP STARTED....", this);

        // initialise our settings file..

        PropertiesFile::Options options;
        options.commonToAllUsers    = true;
        options.applicationName     = "Plugin Scanner";
        options.filenameSuffix      = "settings";
        options.osxLibrarySubFolder = "Application Support";
#if JUCE_LINUX || JUCE_BSD
        options.folderName = "~/.config";
#else
        options.folderName = "Pitch Innovations/Eternal Arps";
#endif

        appProperties.reset (new ApplicationProperties());
        appProperties->setStorageParameters (options);

        bool shouldScanOnStartup = commandLine == "STARTSCAN"; DBG(commandLine);

        mainWindow.reset (new MainHostWindow(shouldScanOnStartup));

        commandManager.registerAllCommandsForTarget (this);
        commandManager.registerAllCommandsForTarget (mainWindow.get());

        mainWindow->menuItemsChanged();
    }

    void handleAsyncUpdate() override
    {
    }

    void shutdown() override
    {        
        mainWindow = nullptr;
        appProperties = nullptr;
        LookAndFeel::setDefaultLookAndFeel (nullptr);
    }

    void suspended() override
    {
        PILOG("PluginHostApp::suspended()", this);
        #if JUCE_ANDROID || JUCE_IOS
                if (auto graph = mainWindow->graphHolder.get())
                    if (auto ioGraph = graph->graph.get())
                        ioGraph->saveDocument(PluginGraph::getDefaultGraphDocumentOnMobile());
        #endif
    }

    void systemRequestedQuit() override
    {
        PILOG("PluginHostApp::systemRequestedQuit()", this);

        if (mainWindow != nullptr)
            mainWindow->tryToQuitApplication();
        else
            JUCEApplicationBase::quit();
    }

    bool backButtonPressed() override
    {
        return true;
    }

    const String getApplicationName() override       { return ProjectInfo::projectName; }
    const String getCompanyName()                    { return ProjectInfo::companyName; }
    const String getApplicationVersion() override    { return ProjectInfo::versionString; }
    bool moreThanOneInstanceAllowed() override       { return true; }

    ApplicationCommandManager commandManager;
    std::unique_ptr<ApplicationProperties> appProperties;
    PILog setCustomLogger {"Standalone"};
    LatoLNF lnf;
private:
    std::unique_ptr<MainHostWindow> mainWindow;
    std::unique_ptr<PluginScannerSubprocess> storedScannerSubprocess;
};

static PluginHostApp& getApp()                    { return *dynamic_cast<PluginHostApp*>(JUCEApplication::getInstance()); }
ApplicationProperties& getAppProperties()         { return *getApp().appProperties; }
ApplicationCommandManager& getCommandManager()    { return getApp().commandManager; }

bool isOnTouchDevice()
{
    static bool isTouch = Desktop::getInstance().getMainMouseSource().isTouch();
    return isTouch;
}

// This kicks the whole thing off..
START_JUCE_APPLICATION (PluginHostApp)
