/*
  ==============================================================================

    CustomPluginListComponent.cpp
    Created: 29 Dec 2021 12:51:48pm
    Author:  Suganthan

  ==============================================================================
*/

#include "CustomPluginListComponent.h"
#include "CustomPluginDirectoryScanner.h"
#include <UI/Colors.h>

//==============================================================================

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

class CustomPluginListComponent::TableModel : public TableListBoxModel
{
public:
    TableModel(CustomPluginListComponent& c, CustomKnownPluginList& l) : owner(c), list(l) {}

    int getNumRows() override
    {
        return list.getNumTypes() + list.getBlacklistedFiles().size();
    }

    void paintRowBackground(Graphics& g, int /*rowNumber*/, int /*width*/, int /*height*/, bool rowIsSelected) override
    {
        const auto defaultColour = owner.findColour(ListBox::backgroundColourId);
        const auto c = rowIsSelected ? defaultColour.interpolatedWith(owner.findColour(ListBox::textColourId), 0.5f)
            : defaultColour;

        g.fillAll(c);
    }

    enum
    {
        nameCol = 1,
        typeCol = 2,
        categoryCol = 3,
        manufacturerCol = 4,
        descCol = 5,
    };

    void paintCell(Graphics& g, int row, int columnId, int width, int height, bool /*rowIsSelected*/) override
    {
        String text;
        bool isBlacklisted = row >= list.getNumTypes();

        if (isBlacklisted)
        {
            if (columnId == nameCol)
                text = list.getBlacklistedFiles()[row - list.getNumTypes()];
            else if (columnId == descCol)
                text = TRANS("Failed to initialise correctly. Scan again.");
        }
        else
        {
            auto desc = list.getTypeForIndex(row);
            switch (columnId)
            {
            case nameCol:         text = desc->name; break;
            case typeCol:         text = desc->pluginFormatName; break;
            case manufacturerCol: text = desc->manufacturerName; break;
            case categoryCol:     text = desc->category.isNotEmpty() ? desc->category : "-"; break;
            case descCol:         text = getCustomPluginDescription(*desc); break;

            default: jassertfalse; break;
            }
        }

        if (text.isNotEmpty())
        {
            const auto defaultTextColour = owner.findColour(ListBox::textColourId);
            g.setColour(isBlacklisted ? Colours::red
                : columnId == nameCol ? defaultTextColour
                : defaultTextColour.interpolatedWith(Colours::transparentBlack, 0.3f));
            g.setFont(Font((float)height * 0.7f, Font::bold));
            g.drawFittedText(text, 4, 0, width - 6, height, Justification::centredLeft, 1, 0.9f);
        }
    }

    void cellClicked(int rowNumber, int columnId, const juce::MouseEvent& e) override
    {
        TableListBoxModel::cellClicked(rowNumber, columnId, e);

        if (rowNumber >= 0 && rowNumber < getNumRows() && e.mods.isPopupMenu())
            owner.createMenuForRow(rowNumber).showMenuAsync(PopupMenu::Options().withDeletionCheck(owner));
    }

    void deleteKeyPressed(int) override
    {
        owner.removeSelectedPlugins();
    }

    void sortOrderChanged(int newSortColumnId, bool isForwards) override
    {
        switch (newSortColumnId)
        {
        case nameCol:         list.sort(CustomKnownPluginList::sortAlphabetically, isForwards); break;
        case typeCol:         list.sort(CustomKnownPluginList::sortByFormat, isForwards); break;
        case categoryCol:     list.sort(CustomKnownPluginList::sortByCategory, isForwards); break;
        case manufacturerCol: list.sort(CustomKnownPluginList::sortByManufacturer, isForwards); break;
        case descCol:         break;

        default: jassertfalse; break;
        }
    }

    static String getCustomPluginDescription(const CustomPluginDescription& desc)
    {
        StringArray items;

        if (desc.descriptiveName != desc.name)
            items.add(desc.descriptiveName);

        items.add(desc.version);

        items.removeEmptyStrings();
        return items.joinIntoString(" - ");
    }

    CustomPluginListComponent& owner;
    CustomKnownPluginList& list;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TableModel)
};

//==============================================================================
CustomPluginListComponent::CustomPluginListComponent(AudioPluginFormatManager& manager, CustomKnownPluginList& listToEdit,
    const File& deadMansPedal, PropertiesFile* const props,
    bool allowPluginsWhichRequireAsynchronousInstantiation, bool shouldScanOnStartup)
    : scanButton([&] { customScan = false; resetBlacklist(list); scanAllPluginsAllFormats(true); }),
    customScanButton([&] { customScan = true; resetBlacklist(list); scanAllPluginsAllFormats(true); }),
    formatManager(manager),
    list(listToEdit),
    deadMansPedalFile(deadMansPedal),
    optionsButton("Options..."),
    propertiesToUse(props),
    allowAsync(allowPluginsWhichRequireAsynchronousInstantiation),
    numThreads(allowAsync ? 1 : 0)
{
    tableModel.reset(new TableModel(*this, listToEdit));

    TableHeaderComponent& header = table.getHeader();

    header.addColumn(TRANS("Name"), TableModel::nameCol, 200, 100, 700, TableHeaderComponent::defaultFlags | TableHeaderComponent::sortedForwards);
    header.addColumn(TRANS("Format"), TableModel::typeCol, 150, 80, 80, TableHeaderComponent::notResizable);
    header.addColumn(TRANS("Manufacturer"), TableModel::manufacturerCol, 200, 100, 300);
    header.addColumn(TRANS("Category"), TableModel::categoryCol, 100, 100, 200);
    header.addColumn(TRANS("Description"), TableModel::descCol, 250, 100, 500, TableHeaderComponent::notSortable);

    table.setHeaderHeight(22);
    table.setRowHeight(20);
    table.setModel(tableModel.get());
    table.setMultipleSelectionEnabled(true);
    addAndMakeVisible(table);

    addAndMakeVisible(optionsButton);
    optionsButton.onClick = [this]
    {
        createOptionsMenu().showMenuAsync(PopupMenu::Options()
            .withDeletionCheck(*this)
            .withTargetComponent(optionsButton));
    };

    optionsButton.setTriggeredOnMouseDown(true);

    addChildComponent(scanButton);
    addChildComponent(customScanButton);
    scanButton.setVisible(! shouldScanOnStartup);
    customScanButton.setVisible(! shouldScanOnStartup);
    
    scanButton.setColour(TextButton::buttonColourId, Colors::buttonBackYellow());
    scanButton.setColour(TextButton::buttonOnColourId, Colors::yellow());
    scanButton.setColour(TextButton::textColourOffId, Colors::titlebarBlack());
    scanButton.setColour(TextButton::textColourOnId, Colors::titlebarBlack());

    // setting the size here is just for internal purpose, this is not final
    setSize(400, 600);
    list.addChangeListener(this);
    updateList();
    table.getHeader().reSortTable();

    list.applyBlacklistingsFromDeadMansPedal();

    if(shouldScanOnStartup)
        triggerAsyncUpdate();
}

CustomPluginListComponent::~CustomPluginListComponent()
{
    list.removeChangeListener(this);
}

void CustomPluginListComponent::handleAsyncUpdate()
{
    scanAllPluginsAllFormats(true);
}

void CustomPluginListComponent::setOptionsButtonText(const String& newText)
{
    optionsButton.setButtonText(newText);
    resized();
}

void CustomPluginListComponent::resetBlacklist(CustomKnownPluginList& list)
{
    list.clearBlacklistedFiles();

    auto deadMansPedalFile = FileUtils::getAppFolder().getChildFile("BlackListedPlugins").withFileExtension("txt");

    if (deadMansPedalFile.existsAsFile())
        deadMansPedalFile.deleteFile();
}

void CustomPluginListComponent::setScanDialogText(const String& title, const String& content)
{
    dialogTitle = title;
    dialogText = content;
}

void CustomPluginListComponent::setNumberOfThreadsForScanning(int num)
{
    numThreads = num;
}

void CustomPluginListComponent::resized()
{
    auto r = getLocalBounds().reduced(2);
    auto bottom = r.removeFromBottom(24);

    if (optionsButton.isVisible())
    {
        optionsButton.setBounds(bottom.removeFromLeft(80));
        optionsButton.changeWidthToFitText(24);
    }

    if (scanButton.isVisible())
    {
        scanButton.setBounds(bottom.removeFromLeft(67));
        scanButton.setSize(getLookAndFeel().getTextButtonWidthToFitText(optionsButton, 20), 24);
    }
    
    if (customScanButton.isVisible())
    {
        customScanButton.setBounds(bottom.removeFromLeft(200));
    }

    r.removeFromBottom(3);
    table.setBounds(r);
}

void CustomPluginListComponent::changeListenerCallback(ChangeBroadcaster*)
{
    table.getHeader().reSortTable();
    updateList();
}

void CustomPluginListComponent::updateList()
{
    table.updateContent();
    table.repaint();
}

void CustomPluginListComponent::removeSelectedPlugins()
{
    auto selected = table.getSelectedRows();

    for (int i = table.getNumRows(); --i >= 0;)
        if (selected.contains(i))
            removePluginItem(i);
}

bool CustomPluginListComponent::isBlacklisted(int index)
{
    auto& blackList = list.getBlacklistedFiles();
    auto pluginListSize = list.getNumTypes();
    auto blackListIndex = index - pluginListSize;

    if (blackListIndex > -1)
        return list.doesExistInBlacklist(blackList[blackListIndex]);

    return false;
}

void CustomPluginListComponent::setTableModel(TableListBoxModel* model)
{
    table.setModel(nullptr);
    tableModel.reset(model);
    table.setModel(tableModel.get());

    table.getHeader().reSortTable();
    table.updateContent();
    table.repaint();
}

static bool canShowFolderForPlugin(CustomKnownPluginList& list, int index)
{
    return File::createFileWithoutCheckingPath(list.getTypes()[index].fileOrIdentifier).exists();
}

static void showFolderForPlugin(CustomKnownPluginList& list, int index)
{
    if (canShowFolderForPlugin(list, index))
        File(list.getTypes()[index].fileOrIdentifier).revealToUser();
}

void CustomPluginListComponent::removeMissingPlugins()
{
    auto types = list.getTypes();

    for (int i = types.size(); --i >= 0;)
    {
        auto type = types.getUnchecked(i);

        if (!formatManager.doesPluginStillExist(type))
            list.removeType(type);
    }
}

void CustomPluginListComponent::removePluginItem(int index)
{
    if (index < list.getNumTypes())
        list.removeType(list.getTypes()[index]);
    else
    {
        auto fileOrIdentifier = list.getBlacklistedFiles()[index - list.getNumTypes()];
        list.removeFromBlacklist(fileOrIdentifier);
    }
}

PopupMenu CustomPluginListComponent::createOptionsMenu()
{
    PopupMenu menu;
    
    auto selectedRow = table.getSelectedRow();

    menu.addItem(PopupMenu::Item("Scan for a custom plug-in")
        .setAction([this] { scanCustomPlugin(); }));

    menu.addSeparator();

    menu.addItem(PopupMenu::Item(TRANS("Clear list"))
        .setAction([this] { list.clear(); resetBlacklist(list); }));

    menu.addItem(PopupMenu::Item(TRANS("Reset Plugin Blacklist"))
        .setAction([this] { resetBlacklist(list); }));

    menu.addSeparator();

    for (auto format : formatManager.getFormats())
        if (format->canScanForPlugins())
            menu.addItem(PopupMenu::Item("Remove all " + format->getName() + " plug-ins")
                .setEnabled(!list.getTypesForFormat(*format).isEmpty())
                .setAction([this, format]
                    {
                        for (auto& pd : list.getTypesForFormat(*format))
                            list.removeType(pd);
                    }));

    menu.addSeparator();

    menu.addItem(PopupMenu::Item(TRANS("Remove selected plug-ins from list"))
        .setEnabled(table.getNumSelectedRows() > 0)
        .setAction([this] { removeSelectedPlugins(); }));


    menu.addItem(PopupMenu::Item(TRANS("Remove any plug-ins whose files no longer exist"))
        .setAction([this] { removeMissingPlugins(); }));

    menu.addSeparator();


    menu.addItem(PopupMenu::Item(TRANS("Show folder containing selected plug-in"))
        .setEnabled(canShowFolderForPlugin(list, selectedRow))
        .setAction([this, selectedRow] { showFolderForPlugin(list, selectedRow); }));

    return menu;
}

void CustomPluginListComponent::scanAllPluginsAllFormats(bool quickSearch)
{
    for (auto format : formatManager.getFormats())
        if (format->canScanForPlugins())
        {
            scanFor(*format, &formatManager, quickSearch);

            // we are sending the formatManager, which the scanner would take as a "scanAll" and would scan for all the formats, so it is enough to call scanFor() once
            break;
        }
}
    

PopupMenu CustomPluginListComponent::createMenuForRow(int rowNumber)
{
    PopupMenu menu;

    if (rowNumber >= 0 && rowNumber < tableModel->getNumRows())
    {
        menu.addItem(PopupMenu::Item(TRANS("Remove plug-in from list"))
            .setAction([this, rowNumber] { removePluginItem(rowNumber); }));

        menu.addItem(PopupMenu::Item(TRANS("Show folder containing plug-in"))
            .setEnabled(canShowFolderForPlugin(list, rowNumber))
            .setAction([this, rowNumber] { showFolderForPlugin(list, rowNumber); }));
    }

    return menu;
}

bool CustomPluginListComponent::isInterestedInFileDrag(const StringArray& /*files*/)
{
    return true;
}

void CustomPluginListComponent::filesDropped(const StringArray& files, int, int)
{
    OwnedArray<CustomPluginDescription> typesFound;
    list.scanAndAddDragAndDroppedFiles(formatManager, files, typesFound);
}

void CustomPluginListComponent::getLastSearchPath(PropertiesFile& properties, AudioPluginFormat& format, FileSearchPath& searchPath)
{
    auto key = "lastPluginScanPath_" + format.getName();

    if (properties.containsKey(key) && properties.getValue(key, {}).trim().isEmpty())
        properties.removeValue(key);

    auto newPaths = FileSearchPath(properties.getValue(key, format.getDefaultLocationsToSearch().toString()));
    searchPath.addPath(newPaths);
}

void CustomPluginListComponent::setLastSearchPath(PropertiesFile& properties, AudioPluginFormat& format,
    const FileSearchPath& newPath)
{
    auto key = "lastPluginScanPath_" + format.getName();

    if (newPath.getNumPaths() == 0)
        properties.removeValue(key);
    else
        properties.setValue(key, newPath.toString());
}

//==============================================================================
class CustomPluginListComponent::Scanner : private Timer
{
public:
    Scanner(CustomPluginListComponent& plc, AudioPluginFormat& format, const StringArray& filesOrIdentifiers,
        PropertiesFile* properties, bool allowPluginsWhichRequireAsynchronousInstantiation, int threads,
        const String& title, const String& text, AudioPluginFormatManager* scanAllToUse = nullptr, bool shouldScanQuick = false)
        : owner(plc),
        formatToScan(format),
        filesOrIdentifiersToScan(filesOrIdentifiers),
        propertiesToUse(properties),
        pathChooserWindow(TRANS("Select Plugin Locations to Scan..."), String(), MessageBoxIconType::NoIcon),
        progressWindow(title, text, MessageBoxIconType::NoIcon),
        numThreads(threads),
        allowAsync(allowPluginsWhichRequireAsynchronousInstantiation),
        scanAll(scanAllToUse),
        quickScan(shouldScanQuick)
    {
        PILOG("CustomPluginListComponent::Scanner::Scanner()", this);

        const auto blacklisted = owner.list.getBlacklistedFiles();
        initiallyBlacklistedFiles = std::set<String>(blacklisted.begin(), blacklisted.end());

        // You need to use at least one thread when scanning plug-ins asynchronously
        jassert(!allowAsync || (numThreads > 0));

        FileSearchPath path;

        if (scanAll)
        {
            for (auto pluginFormat : scanAll->getFormats())
                if (pluginFormat->canScanForPlugins())
                    path.addPath(pluginFormat->getDefaultLocationsToSearch());            
        }
        else
            path.addPath(formatToScan.getDefaultLocationsToSearch());            

        // If the filesOrIdentifiersToScan argument isn't empty, we should only scan these
        // If the path is empty, then paths aren't used for this format.
        if (filesOrIdentifiersToScan.isEmpty() && path.getNumPaths() > 0)
        {
#if ! JUCE_IOS
            if (propertiesToUse != nullptr)
                getLastSearchPath(*propertiesToUse, formatToScan, path);
#endif

            pathList.setSize(500, 300);
            pathList.setPath(path);

            pathChooserWindow.addCustomComponent(&pathList);
            pathChooserWindow.addButton(TRANS("Scan"), 1, KeyPress(KeyPress::returnKey));
            pathChooserWindow.addButton(TRANS("Cancel"), 0, KeyPress(KeyPress::escapeKey));

            if (!owner.customScan)
                startScan();
            else
                pathChooserWindow.enterModalState(true, ModalCallbackFunction::forComponent(startScanCallback, &pathChooserWindow, this), false);
        }
        else
            startScan();        
    }

    ~Scanner() override
    {
        PILOG("CustomPluginListComponent::Scanner::~Scanner()", this);

        if (pool != nullptr)
        {
            PILOG("CustomPluginListComponent::Scanner::~Scanner() calling pool->removeAllJobs(true, 60000);", this);
            pool->removeAllJobs(true, 60000);
            pool.reset();
        }
    }

private:
    CustomPluginListComponent& owner;
    AudioPluginFormat& formatToScan;
    StringArray filesOrIdentifiersToScan;
    PropertiesFile* propertiesToUse;
    std::unique_ptr<CustomPluginDirectoryScanner> scanner;
    AlertWindow pathChooserWindow, progressWindow;
    FileSearchPathListComponent pathList;
    String pluginBeingScanned;
    double progress = 0;
    const int numThreads;
    bool allowAsync, finished = false, timerReentrancyCheck = false;
    std::unique_ptr<ThreadPool> pool;
    std::set<String> initiallyBlacklistedFiles;
    AudioPluginFormatManager* scanAll;
    std::atomic<bool> quickScan = false;

    static void startScanCallback(int result, AlertWindow* alert, Scanner* scanner)
    {
        PILOG("CustomPluginListComponent::Scanner::startScanCallback()", scanner);

        if (alert != nullptr && scanner != nullptr)
        {
            if (result != 0)
                scanner->warnUserAboutStupidPaths();
            else
                scanner->finishedScan();
        }
    }

    // Try to dissuade people from to scanning their entire C: drive, or other system folders.
    void warnUserAboutStupidPaths()
    {
        for (int i = 0; i < pathList.getPath().getNumPaths(); ++i)
        {
            auto f = pathList.getPath()[i];

            if (isStupidPath(f))
            {
                AlertWindow::showOkCancelBox(MessageBoxIconType::WarningIcon,
                    TRANS("Plugin Scanning"),
                    TRANS("If you choose to scan folders that contain non-plugin files, "
                        "then scanning may take a long time, and can cause crashes when "
                        "attempting to load unsuitable files.")
                    + newLine
                    + TRANS("Are you sure you want to scan the folder \"XYZ\"?")
                    .replace("XYZ", f.getFullPathName()),
                    TRANS("Scan"),
                    String(),
                    nullptr,
                    ModalCallbackFunction::create(warnAboutStupidPathsCallback, this));
                return;
            }
        }

        startScan();
    }

    static bool isStupidPath(const File& f)
    {
        Array<File> roots;
        File::findFileSystemRoots(roots);

        if (roots.contains(f))
            return true;

        File::SpecialLocationType pathsThatWouldBeStupidToScan[]
            = { File::globalApplicationsDirectory,
                File::userHomeDirectory,
                File::userDocumentsDirectory,
                File::userDesktopDirectory,
                File::tempDirectory,
                File::userMusicDirectory,
                File::userMoviesDirectory,
                File::userPicturesDirectory };

        for (auto location : pathsThatWouldBeStupidToScan)
        {
            auto sillyFolder = File::getSpecialLocation(location);

            if (f == sillyFolder || sillyFolder.isAChildOf(f))
                return true;
        }

        return false;
    }

    static void warnAboutStupidPathsCallback(int result, Scanner* scanner)
    {
        if (result != 0)
            scanner->startScan();
        else
            scanner->finishedScan();
    }

    void startScan()
    {
        PILOG("CustomPluginListComponent::Scanner::startScan()", this);

        pathChooserWindow.setVisible(false);

        scanner.reset(new CustomPluginDirectoryScanner(owner.list, formatToScan, pathList.getPath(),
            true, owner.deadMansPedalFile, allowAsync, scanAll));

        if (!filesOrIdentifiersToScan.isEmpty())
        {
            scanner->setFilesOrIdentifiersToScan(filesOrIdentifiersToScan);
        }
        else if (propertiesToUse != nullptr)
        {
            setLastSearchPath(*propertiesToUse, formatToScan, pathList.getPath());
            propertiesToUse->saveIfNeeded();
        }

        progressWindow.addButton(TRANS("Cancel"), 0, KeyPress(KeyPress::escapeKey));
        progressWindow.addProgressBarComponent(progress);
        progressWindow.enterModalState();

        if (numThreads > 0)
        {
            PILOG("CustomPluginListComponent::Scanner::startScan() calling pool.reset(new ThreadPool(numThreads))", this);
            pool.reset(new ThreadPool(numThreads));

            for (int i = numThreads; --i >= 0;)
            {
                PILOG("CustomPluginListComponent::Scanner::startScan() calling pool->addJob(new ScanJob(*this), true)", this);
                pool->addJob(new ScanJob(*this), true);
            }
        }

        startTimer(20);
    }

    void finishedScan()
    {
        PILOG("CustomPluginListComponent::Scanner::finishedScan()", this);

        const auto blacklisted = owner.list.getBlacklistedFiles();
        std::set<String> allBlacklistedFiles(blacklisted.begin(), blacklisted.end());

        std::vector<String> newBlacklistedFiles;
        std::set_difference(allBlacklistedFiles.begin(), allBlacklistedFiles.end(),
                            initiallyBlacklistedFiles.begin(), initiallyBlacklistedFiles.end(),
                            std::back_inserter(newBlacklistedFiles));

        owner.scanFinished(scanner != nullptr ? scanner->getFailedFiles() : StringArray(), newBlacklistedFiles, owner.list.getSupportedPlugins());
    }

    void timerCallback() override
    {
        if (timerReentrancyCheck)
            return;

        progress = scanner->getProgress();

        if (pool == nullptr)
        {
            PILOG("CustomPluginListComponent::Scanner::timerCallback() if (pool == nullptr)....", this);

            const ScopedValueSetter<bool> setter(timerReentrancyCheck, true);

            if (doNextScan())
                startTimer(20);
        }

        if (!progressWindow.isCurrentlyModal())
            finished = true;

        if (finished)
            finishedScan();
        else
            progressWindow.setMessage("\n\n" + pluginBeingScanned);
    }

    bool doNextScan()
    {
        if (scanner->scanNextFile(true, pluginBeingScanned, quickScan))
            return true;

        finished = true;
        return false;
    }

    struct ScanJob : public ThreadPoolJob
    {
        ScanJob(Scanner& s) : ThreadPoolJob("pluginscan"), scanner(s) 
        {
            PILOG("CustomPluginListComponent::Scanner::ScanJob()", this);
        }

        JobStatus runJob()
        {
            PILOG("CustomPluginListComponent::Scanner::runJob()", this);

            while (scanner.doNextScan() && !shouldExit())
            {
            }

            PILOG("CustomPluginListComponent::Scanner::runJob() finishing....", this);

            return jobHasFinished;
        }

        Scanner& scanner;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ScanJob)
    };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Scanner)
};

void CustomPluginListComponent::scanFor(AudioPluginFormat& format, AudioPluginFormatManager* scanAll, bool quickSearch)
{
    PILOG("CustomPluginListComponent::scanFor()", this);
    scanFor(format, StringArray(), scanAll, quickSearch);
}

void CustomPluginListComponent::scanCustomPlugin()
{
    FileChooser theFileChooser("Select a new plugin to scan for");

    if (theFileChooser.browseForFileToOpen())
    {
        File fileToLoad = theFileChooser.getResult();
        filesDropped(fileToLoad.getFullPathName(), 0, 0);
    }
}

void CustomPluginListComponent::scanFor(AudioPluginFormat& format, const StringArray& filesOrIdentifiersToScan, AudioPluginFormatManager* scanAll, bool quickSearch)
{
    if (customScan)
        customScanButton.setVisible(false);
    else
        scanButton.setVisible(false);

    currentScanner.reset(new Scanner(*this, format, filesOrIdentifiersToScan, propertiesToUse, allowAsync, numThreads,
        dialogTitle.isNotEmpty() ? dialogTitle : TRANS("Scanning for Instrument Plug-ins..."),
        dialogText.isNotEmpty() ? dialogText : TRANS("Searching for all possible plug-in files..."), scanAll, quickSearch));
}

bool CustomPluginListComponent::isScanning() const noexcept
{
    return currentScanner != nullptr;
}

static void closeScanner(int result, CustomPluginListComponent* customPLcomponent)
{
    if (customPLcomponent)
    {
        if (result == 1)
            JUCEApplication::getInstance()->quit();

        customPLcomponent->scanButton.setVisible(true);
        customPLcomponent->customScanButton.setVisible(true);
        customPLcomponent->resized();
    }
}

void CustomPluginListComponent::scanFinished(const StringArray& failedFiles,
    const std::vector<String>& blacklistedFiles, const StringArray supportedPlugins)
{
    PILOG("CustomPluginListComponent::scanFinished()", this);  

    if (supportedPlugins.isEmpty())
    {
        currentScanner.reset(); // mustn't delete this before using the failed files array
        PILOG("currentScanner got deleted", this);

        AlertWindow::showMessageBox(MessageBoxIconType::InfoIcon, TRANS("No Instruments found"), "Seems like you have no Instruments installed", "OK", this);
    }
    else
    {
        StringArray warnings;

        const auto addWarningText = [&warnings](const auto& range, const String& prefix)
        {
            if (range.size() == 0)
                return;

            StringArray names;

            for (auto& f : range)
                names.add(File::createFileWithoutCheckingPath(f).getFileName());

            warnings.add(prefix + ":\n\n" + names.joinIntoString(", "));
        };

        addWarningText(blacklistedFiles,    TRANS("The following files encountered fatal errors during validation"));
        addWarningText(failedFiles,         TRANS("The following files appeared to be plugin files, but failed to load correctly"));
        addWarningText(supportedPlugins,    TRANS("The following Instruments have been found"));
                
        currentScanner.reset(); // mustn't delete this before using the failed files array
        PILOG("currentScanner got deleted", this);

        PILOG("AlertWindow::showOkCancelBox Scanning complete", this);
        AlertWindow::showOkCancelBox(MessageBoxIconType::InfoIcon, TRANS("Scanning complete"), warnings.joinIntoString("\n\n"), "Close Scanner", "Ok", this, ModalCallbackFunction::create(closeScanner, this));
    }
}
