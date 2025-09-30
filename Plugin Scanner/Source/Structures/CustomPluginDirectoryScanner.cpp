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

#include "CustomPluginDirectoryScanner.h"



CustomPluginDirectoryScanner::CustomPluginDirectoryScanner (CustomKnownPluginList& listToAddTo,
                                                AudioPluginFormat& formatToLookFor,
                                                FileSearchPath directoriesToSearch,
                                                const bool recursive,
                                                File,
                                                bool allowPluginsWhichRequireAsynchronousInstantiation, AudioPluginFormatManager* scanAllFormatsToUse)
    : list (listToAddTo),
      format (formatToLookFor),
      allowAsync (allowPluginsWhichRequireAsynchronousInstantiation),
      scanAllFormats(scanAllFormatsToUse)
{
    PILOG("CustomPluginDirectoryScanner::CustomPluginDirectoryScanner()", this);
    directoriesToSearch.removeRedundantPaths();
    StringArray paths{};

    if (scanAllFormats)
    {
        for (auto currentFormat : scanAllFormats->getFormats())
            if (currentFormat->canScanForPlugins())
                paths.mergeArray(currentFormat->searchPathsForPlugins(directoriesToSearch, recursive, allowAsync));
    }
    else
        paths.mergeArray(format.searchPathsForPlugins (directoriesToSearch, recursive, allowAsync));

    setFilesOrIdentifiersToScan(paths);
}

CustomPluginDirectoryScanner::~CustomPluginDirectoryScanner()
{
    PILOG("CustomPluginDirectoryScanner::~CustomPluginDirectoryScanner()", this);
    list.scanFinished();
}

//==============================================================================
void CustomPluginDirectoryScanner::setFilesOrIdentifiersToScan (const StringArray& filesOrIdentifiers)
{
    filesOrIdentifiersToScan = filesOrIdentifiers;

    // If any plugins have crashed recently when being loaded, move them to the
    // end of the list to give the others a chance to load correctly..
    for (auto& crashed : list.readDeadMansPedalFile())
    {
        for (int j = filesOrIdentifiersToScan.size(); --j >= 0;)
            if (crashed == filesOrIdentifiersToScan[j])
                filesOrIdentifiersToScan.move (j, -1);
    }

    list.applyBlacklistingsFromDeadMansPedal();
    nextIndex.set (filesOrIdentifiersToScan.size());
}

String CustomPluginDirectoryScanner::getNextPluginFileThatWillBeScanned() const
{
    PILOG("CustomPluginDirectoryScanner::getNextPluginFileThatWillBeScanned()", nullptr);
    return format.getNameOfPluginFromIdentifier (filesOrIdentifiersToScan [nextIndex.get() - 1]);
}

void CustomPluginDirectoryScanner::updateProgress()
{
    progress = (1.0f - (float) nextIndex.get() / (float) filesOrIdentifiersToScan.size());
    PILOG_UNOBFUS("[Scanner Progress]: " + String(progress), this);
}

bool CustomPluginDirectoryScanner::scanNextFile (bool dontRescanIfAlreadyInList,
                                           String& nameOfPluginBeingScanned, bool quickScan)
{
    PILOG("CustomPluginDirectoryScanner::scanNextFile()", this);
    
    const int index = --nextIndex;     

    if (index >= 0)
    {
        auto file = filesOrIdentifiersToScan[index];
        PILOG_UNOBFUS("[scanNextFile]: trying to scan: " + file, this);

        if (!quickScan || list.checkBlacklist(file))
        {
            PILOG_UNOBFUS("[scanNextFile]: Looks like a supported plugin: " + file, this);
            OwnedArray<CustomPluginDescription> typesFound;

            auto search = [&](AudioPluginFormat& pluginFormat)
            {
                if (pluginFormat.fileMightContainThisPluginType(file))
                {
                    PILOG_UNOBFUS("[scanNextFile]: pluginFormat: " + pluginFormat.getName(), this);

                    if (file.isNotEmpty() && !(dontRescanIfAlreadyInList && list.isListingUpToDate(file, pluginFormat)))
                    {
                        nameOfPluginBeingScanned = pluginFormat.getNameOfPluginFromIdentifier(file);
                        
                        if (!checkPluginExistsOrBlacklisted(nameOfPluginBeingScanned))
                        {
                            auto crashedPlugins = list.readDeadMansPedalFile();
                            
                            if (!crashedPlugins.contains(file))
                            {
                                // Add this plugin to the end of the dead-man's pedal list in case it crashes...
                                crashedPlugins.add(file);
                                list.setDeadMansPedalFile(crashedPlugins);
                                
                                PILOG("[scanNextFile]: actually sending to scan now: ", this);
                                
                                if (list.scanAndAddFile(file, dontRescanIfAlreadyInList, typesFound, pluginFormat, quickScan))
                                {
                                    PILOG("[scanNextFile]: scan seems successful ", this);
                                    
                                    // Managed to load without crashing, so remove it from the dead-man's-pedal..
                                    crashedPlugins.removeString(file);
                                    list.setDeadMansPedalFile(crashedPlugins);
                                    
                                    // Removing a successful plugin from the failed list - if added for another Format
                                    for (auto& plugin : failedFiles)
                                        if (plugin.contains(nameOfPluginBeingScanned))
                                        {
                                            failedFiles.removeString(plugin);
                                            break;
                                        }
                                }
                                else if (typesFound.isEmpty())
                                {
                                    PILOG("[scanNextFile]: no appropraite plugins found, add to failed list", this);
                                    
                                    // no appropraite plugins found, add to failed list, this also leaves its name on the crashed plugin list
                                    if (!list.getBlacklistedFiles().contains(file))
                                        failedFiles.add(file);
                                }
                                else
                                {
                                    PILOG("[scanNextFile]: File already exists in list and is not needing rescan, remove from dead-man's-pedal", this);
                                    
                                    // File already exists in list and is not needing rescan, remove from dead-man's-pedal..
                                    crashedPlugins.removeString(file);
                                    list.setDeadMansPedalFile(crashedPlugins);
                                }
                            }
                            else
                                PILOG("[scanNextFile]: plugin previously crashed: ", this);
                        }
                    }
                }
            };

            if (scanAllFormats)
            {
                for (auto* searchingFormat : scanAllFormats->getFormats())
                    if (searchingFormat->canScanForPlugins())
                        search(*searchingFormat);
            }
            else
                search(format);
        }
        else
        {
            PILOG_UNOBFUS("[scanNextFile]: skipping: " + file, this);
            
            if (nameOfPluginBeingScanned.containsAnyOf("aeoiouAEIOU") || nameOfPluginBeingScanned == "...............")
                nameOfPluginBeingScanned = "";

            nameOfPluginBeingScanned << ".";
        }
    }

    updateProgress();

    if (index > 0)
        return true;

    return false;
}

bool CustomPluginDirectoryScanner::skipNextFile()
{
    PILOG("CustomPluginDirectoryScanner::skipNextFile()", this);

    updateProgress();
    return --nextIndex > 0;
}

bool CustomPluginDirectoryScanner::checkPluginExistsOrBlacklisted(String plugin)
{
    auto currentList = list.getTypes();
    String pluginName;
    
    if (plugin.substring(0, 1) == "/")
        pluginName = plugin.fromLastOccurrenceOf("/", false, true).initialSectionNotContaining(".");
    else
        pluginName = plugin;
        
    for (auto& type : currentList)
    {
        if (pluginName == type.name)
            return true;
    }
    
    if (!list.checkBlacklist(pluginName))
        return true;

    return false;
}
