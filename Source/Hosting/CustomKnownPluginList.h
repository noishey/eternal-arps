/*
  ==============================================================================

    CustomKnownPluginList.h
    Created: 10 Jan 2022 1:16:39pm
    Author:  Suganthan

  ==============================================================================
*/

#pragma once

#include <ea_events/ea_events.h>
#include "CustomPluginDescription.h"

enum class ListStatus
{
    shouldRefresh,
    Refreshing,
    Refreshed,
    FileMissing
};

class CustomKnownPluginList : public AsyncUpdater
{
public:
    //==============================================================================
    /** Creates an empty list. */
    CustomKnownPluginList();

    /** Destructor. */
    ~CustomKnownPluginList() override;
    void handleAsyncUpdate() override;

    PropertiesFile::Options getPluginScannerPropertiesFile(bool readOnly = true);

    bool refreshExternalPluginListIfNeeded();

    //==============================================================================
    /** Clears the list. */
    void clear();

    void save();
    
    CustomKnownPluginList(KnownPluginList&&);
    CustomKnownPluginList(KnownPluginList&);

    CustomKnownPluginList& operator= (const KnownPluginList&);
    CustomKnownPluginList& operator= (KnownPluginList&&);

    /** Adds a type manually from its description. */
    bool addType(const CustomPluginDescription& type);

    /** Removes a type. */
    void removeType(const CustomPluginDescription& type);

    /** Returns the number of types currently in the list. */
    int getNumTypes() const noexcept;

    /** Returns a copy of the current list. */
    juce::Array<CustomPluginDescription> getTypes() const;

    std::unique_ptr<CustomPluginDescription> getTypeForIndex(const int index) const;

    std::unique_ptr<CustomPluginDescription> getTypeForMenuIndex(int index);

    /** Returns the subset of plugin types for a given format. */
    juce::Array<CustomPluginDescription> getTypesForFormat(AudioPluginFormat&) const;

    /** Looks for a type in the list which comes from this file. */
    std::unique_ptr<CustomPluginDescription> getTypeForFile(const String& fileOrIdentifier) const;

    /** Looks for a type in the list which matches a plugin type ID.

        The identifierString parameter must have been created by
        CustomPluginDescription::createIdentifierString().
    */
    std::unique_ptr<CustomPluginDescription> getTypeForIdentifierString(const String& identifierString) const;

    /** Looks for all types that can be loaded from a given file, and adds them
        to the list.

        If dontRescanIfAlreadyInList is true, then the file will only be loaded and
        re-tested if it's not already in the list, or if the file's modification
        time has changed since the list was created. If dontRescanIfAlreadyInList is
        false, the file will always be reloaded and tested.

        Returns true if any new types were added, and all the types found in this
        file (even if it was already known and hasn't been re-scanned) get returned
        in the array.
    */
    bool scanAndAddFile(const String& possiblePluginFileOrIdentifier,
        bool dontRescanIfAlreadyInList,
        OwnedArray<CustomPluginDescription>& typesFound,
        AudioPluginFormat& formatToUse,
        bool customScan = false);

    /** Tells a custom scanner that a scan has finished, and it can release any resources. */
    void scanFinished();

    /** Returns true if the specified file is already known about and if it
        hasn't been modified since our entry was created.
    */
    bool isListingUpToDate(const String& possiblePluginFileOrIdentifier,
        AudioPluginFormat& formatToUse) const;

    /** Scans and adds a bunch of files that might have been dragged-and-dropped.
        If any types are found in the files, their descriptions are returned in the array.
    */
    void scanAndAddDragAndDroppedFiles(AudioPluginFormatManager& formatManager,
        const StringArray& filenames,
        OwnedArray<CustomPluginDescription>& typesFound);

    //==============================================================================
    /** Returns the list of blacklisted files. */
    const StringArray& getBlacklistedFiles() const;

    /** Adds a plugin ID to the black-list. */
    void addToBlacklist(const String& pluginID);

    /** Removes a plugin ID from the black-list. */
    void removeFromBlacklist(const String& pluginID);

    /** Clears all the blacklisted files. */
    void clearBlacklistedFiles();

    //==============================================================================
    /** Sort methods used to change the order of the plugins in the list.
    */
    enum SortMethod
    {
        defaultOrder = 0,
        sortAlphabetically,
        sortByCategory,
        sortByManufacturer,
        sortByFormat,
        sortByFileSystemLocation,
        sortByInfoUpdateTime,
    };

    //==============================================================================
    /** Adds the plug-in types to a popup menu so that the user can select one.

        Depending on the sort method, it may add sub-menus for categories,
        manufacturers, etc.

        Use getIndexChosenByMenu() to find out the type that was chosen.
    */
    static void addToMenu(PopupMenu& menu, const juce::Array<CustomPluginDescription>& types,
        SortMethod sortMethod, const String& currentlyTickedPluginID = {});

    void addToMenu(PopupMenu& menu, SortMethod sortMethod, const String& currentlyTickedPluginID = {});

    /** Converts a menu item index that has been chosen into its index in the list.
        Returns -1 if it's not an ID that was used.
        @see addToMenu
    */
    static int getIndexChosenByMenu(const juce::Array<CustomPluginDescription>& types, int menuResultCode);

    int getIndexChosenByMenuQuick(int menuResultCode);

    //==============================================================================
    /** Sorts the list. */
    void sort(SortMethod method, bool forwards);

    //==============================================================================
    /** Creates some XML that can be used to store the state of this list. */
    std::unique_ptr<XmlElement> createXml() const;

    void recreateFromXml(const XmlElement& xml);

    //==============================================================================
    /** A structure that recursively holds a tree of plugins.
        @see CustomKnownPluginList::createTree()
    */
    struct PluginTree
    {
        String folder; /**< The name of this folder in the tree */
        OwnedArray<PluginTree> subFolders;
        juce::Array<CustomPluginDescription> plugins;
    };

    /** Creates a PluginTree object representing the list of plug-ins. */
    static std::unique_ptr<PluginTree> createTree(const juce::Array<CustomPluginDescription>& types, SortMethod sortMethod);

    //==============================================================================
    /** Class to define a custom plugin scanner */
    class CustomScanner
    {
    public:
        CustomScanner();
        virtual ~CustomScanner();

        /** Attempts to load the given file and find a list of plugins in it.
            @returns true if the plugin loaded, false if it crashed
        */
        virtual bool findPluginTypesFor(AudioPluginFormat& format,
            OwnedArray<CustomPluginDescription>& result,
            const String& fileOrIdentifier) = 0;

        /** Called when a scan has finished, to allow clean-up of resources. */
        virtual void scanFinished();

        /** Returns true if the current scan should be abandoned.
            Any blocking methods should check this value repeatedly and return if
            if becomes true.
        */
        bool shouldExit() const noexcept;
    };

    /** Supplies a custom scanner to be used in future scans.
        The CustomKnownPluginList will take ownership of the object passed in.
    */
    void setCustomScanner(std::unique_ptr<CustomScanner> newScanner);
    
    bool supportedPluginCheck(const String &name, const String &category, bool addOneFormat);
    
    EA::Events::Broadcaster& getBroadcaster() { return broadcaster; }    

    std::atomic<ListStatus> listStatus = ListStatus::shouldRefresh;

private:
    void refreshList();

    juce::Array<CustomPluginDescription> types;
    StringArray blacklist;
    std::unique_ptr<CustomScanner> scanner;
    CriticalSection scanLock, typesArrayLock, propertyFileLock;
    std::unique_ptr<PropertiesFile> knownPluginsFile;

    Time lastModified;
    EA::Events::Broadcaster broadcaster;
};
