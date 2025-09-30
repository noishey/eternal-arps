/*
  ==============================================================================

    CustomPluginListComponent.h
    Created: 29 Dec 2021 12:51:48pm
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include "JuceHeader.h"
#include <set>
#include "CustomPluginDescription.h"
#include "CustomKnownPluginList.h"

struct ScanButton : Component
{
    ScanButton(std::function<void()> fnToUse) : fn(std::move(fnToUse)) {}
    void resized() override  { }
    void mouseUp(const MouseEvent&) override { fn(); }

    void paint(Graphics& g) override
    {
        g.setColour(back);
        g.fillRoundedRectangle(getLocalBounds().reduced(2.f).toFloat(), 4.f);

        g.setColour(juce::Colours::black);
        g.drawFittedText("Scan", getLocalBounds(), Justification::centred, 1);

        g.setColour(juce::Colours::white);
        g.drawRoundedRectangle(getLocalBounds().reduced(1.f).toFloat(), 5.f, 1.f);
    }

    std::function<void()> fn;
    Colour back = Colour::fromRGB(236, 157, 62);
};

struct CustomScanButton : Component
{
    CustomScanButton(std::function<void()> fnToUse) : fn(std::move(fnToUse)) {}
    void resized() override  { }
    void mouseUp(const MouseEvent&) override { fn(); }

    void paint(Graphics& g) override
    {
        g.setColour(back);
        g.fillRoundedRectangle(getLocalBounds().reduced(2.f).toFloat(), 4.f);

        g.setColour(juce::Colours::white);
        g.drawFittedText("Add Custom Plugin Locations", getLocalBounds(), Justification::centred, 1);

        g.setColour(juce::Colours::white);
        g.drawRoundedRectangle(getLocalBounds().reduced(1.f).toFloat(), 5.f, 1.f);
    }

    std::function<void()> fn;
    Colour back = Colour::fromRGB(42, 50, 55);
};

class CustomPluginListComponent : public Component,
    public FileDragAndDropTarget,
    private ChangeListener,
    public AsyncUpdater
{
public:
    //==============================================================================
    /**
        Creates the list component.

        For info about the deadMansPedalFile, see the CustomPluginDirectoryScanner constructor.
        The properties file, if supplied, is used to store the user's last search paths.
    */
    CustomPluginListComponent(AudioPluginFormatManager& formatManager,
        CustomKnownPluginList& listToRepresent,
        const File& deadMansPedalFile,
        PropertiesFile* propertiesToUse,
        bool allowPluginsWhichRequireAsynchronousInstantiation,
        bool shouldScanOnStartup);

    /** Destructor. */
    ~CustomPluginListComponent() override;

    void handleAsyncUpdate() override;

    /** Changes the text in the panel's options button. */
    void setOptionsButtonText(const String& newText);

    static void resetBlacklist(CustomKnownPluginList& list);

    /** Returns a pop-up menu that contains all the options for scanning and updating the list. */
    PopupMenu createOptionsMenu();

    void scanAllPluginsAllFormats(bool quickSearch = false);

    /** Returns a menu that can be shown if a row is right-clicked, containing actions
        like "remove plugin" or "show folder" etc.
    */
    PopupMenu createMenuForRow(int rowNumber);

    /** Changes the text in the progress dialog box that is shown when scanning. */
    void setScanDialogText(const String& textForProgressWindowTitle,
        const String& textForProgressWindowDescription);

    /** Sets how many threads to simultaneously scan for plugins.
     If this is 0, then all scanning happens on the message thread (this is the default when
     allowPluginsWhichRequireAsynchronousInstantiation is false). If
     allowPluginsWhichRequireAsynchronousInstantiation is true then numThreads must not
     be zero (it is one by default). */
    void setNumberOfThreadsForScanning(int numThreads);

    /** Returns the last search path stored in a given properties file for the specified format. */
    static void getLastSearchPath(PropertiesFile&, AudioPluginFormat&, FileSearchPath& searchPath);
    
    /** Stores a search path in a properties file for the given format. */
    static void setLastSearchPath(PropertiesFile&, AudioPluginFormat&, const FileSearchPath&);

    /** Triggers an asynchronous scan for the given format. */
    void scanFor(AudioPluginFormat&, AudioPluginFormatManager* searchAll = nullptr, bool quickSearch = false);

    void scanCustomPlugin();

    /** Triggers an asynchronous scan for the given format and scans only the given files or identifiers.
        @see AudioPluginFormat::searchPathsForPlugins
    */
    void scanFor(AudioPluginFormat&, const StringArray& filesOrIdentifiersToScan, AudioPluginFormatManager* scanAll = nullptr, bool quickSearch = false);

    /** Returns true if there's currently a scan in progress. */
    bool isScanning() const noexcept;

    /** Removes the plugins currently selected in the table. */
    void removeSelectedPlugins();

    bool isBlacklisted(int index);

    /** Sets a custom table model to be used.
        This will take ownership of the model and delete it when no longer needed.
     */
    void setTableModel(TableListBoxModel*);

    /** Returns the table used to display the plugin list. */
    TableListBox& getTableListBox() noexcept { return table; }

    /** Returns the button used to display the options menu - you can make this invisible
        if you want to hide it and use some other method for showing the menu.
    */
    TextButton& getOptionsButton() { return optionsButton; }

    /** @internal */
    void resized() override;
    
    ScanButton scanButton;
    CustomScanButton customScanButton;
    bool customScan = false;

private:
    //==============================================================================
    AudioPluginFormatManager& formatManager;
    CustomKnownPluginList& list;
    File deadMansPedalFile;
    TableListBox table;
    TextButton optionsButton;
    PropertiesFile* propertiesToUse;
    String dialogTitle, dialogText;
    bool allowAsync;
    int numThreads;

    class TableModel;
    std::unique_ptr<TableListBoxModel> tableModel;

    class Scanner;
    std::unique_ptr<Scanner> currentScanner;

    void scanFinished(const StringArray&, const std::vector<String>&, const StringArray supportedPlugins);
    void updateList();
    void removeMissingPlugins();
    void removePluginItem(int index);

    bool isInterestedInFileDrag(const StringArray&) override;
    void filesDropped(const StringArray&, int, int) override;
    void changeListenerCallback(ChangeBroadcaster*) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CustomPluginListComponent)
};
