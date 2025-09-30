
#include "CustomKnownPluginList.h"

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

CustomKnownPluginList::CustomKnownPluginList() { PILOG("CustomKnownPluginList::CustomKnownPluginList() ..........", this); }
CustomKnownPluginList::~CustomKnownPluginList() { PILOG("CustomKnownPluginList::~CustomKnownPluginList() ..........", this); }

void CustomKnownPluginList::clear()
{
    ScopedLock lock(typesArrayLock);

    if (!types.isEmpty())
    {
        types.clear();
        sendChangeMessage();
    }
}

CustomKnownPluginList::CustomKnownPluginList(KnownPluginList&& incoming)
{
    types.clear();

    for (auto& item : incoming.getTypes())
        types.add(item);

    blacklist = incoming.getBlacklistedFiles();
}

CustomKnownPluginList::CustomKnownPluginList(KnownPluginList& incoming)
{
    types.clear();

    for (auto& item : incoming.getTypes())
        types.add(item);

    blacklist = incoming.getBlacklistedFiles();
}

CustomKnownPluginList& CustomKnownPluginList::operator=(const KnownPluginList& incoming)
{
    types.clear();

    for (auto& item : incoming.getTypes())
        types.add(item);

    blacklist = incoming.getBlacklistedFiles();

    return *this;
}

CustomKnownPluginList& CustomKnownPluginList::operator=(KnownPluginList&& incoming)
{
    types.clear();

    for (auto& item : incoming.getTypes())
        types.add(item);

    blacklist = incoming.getBlacklistedFiles();

    return *this;
}

int CustomKnownPluginList::getNumTypes() const noexcept
{
    ScopedLock lock(typesArrayLock);
    return types.size();
}

Array<CustomPluginDescription> CustomKnownPluginList::getTypes() const
{
    ScopedLock lock(typesArrayLock);
    return types;
}

StringArray CustomKnownPluginList::getSupportedPlugins()
{
    ScopedLock lock(typesArrayLock);
    StringArray results;

    for (auto& desc : getTypes())
        results.addIfNotAlreadyThere(desc.name);

    return results;
}

std::unique_ptr<CustomPluginDescription> CustomKnownPluginList::getTypeForIndex(const int index) const
{
    ScopedLock lock(typesArrayLock);

    return std::make_unique<CustomPluginDescription>(types[index]);
}

Array<CustomPluginDescription> CustomKnownPluginList::getTypesForFormat(AudioPluginFormat& format) const
{
    ScopedLock lock(typesArrayLock);

    Array<CustomPluginDescription> result;

    for (auto& d : getTypes())
        if (d.pluginFormatName == format.getName())
            result.add(d);

    return result;
}

std::unique_ptr<CustomPluginDescription> CustomKnownPluginList::getTypeForFile(const String& fileOrIdentifier) const
{
    ScopedLock lock(typesArrayLock);

    for (auto& desc : types)
        if (desc.fileOrIdentifier == fileOrIdentifier)
            return std::make_unique<CustomPluginDescription>(desc);

    return {};
}

std::unique_ptr<CustomPluginDescription> CustomKnownPluginList::getTypeForIdentifierString(const String& identifierString) const
{
    ScopedLock lock(typesArrayLock);

    for (auto& desc : types)
        if (desc.matchesIdentifierString(identifierString))
            return std::make_unique<CustomPluginDescription>(desc);

    return {};
}

bool CustomKnownPluginList::addType(const CustomPluginDescription& type)
{
    {
        ScopedLock lock(typesArrayLock);
        
        constexpr auto isVST = [] (const String& string) { return string == "VST3" || string == "VST";} ;
        constexpr auto isAU = [] (const String& string) { return string == "AudioUnit";} ;
        
        if(isVST(type.pluginFormatName)) // if the plugin file does not exist, do not add it to the preset menu
        {
            if(!File(type.fileOrIdentifier).exists())
                return false;
        }

#if JUCE_MAC
        else if (isAU(type.pluginFormatName)) // if the plugin file does not exist, do not add it to the preset menu
        {
            if(!aupluginformat.doesPluginStillExist(type))
                return false;
        }
#endif
        
        for (auto& desc : types)
        {
            if (desc.isDuplicateOf(type))
            {
                // strange - found a duplicate plugin with different info..
                jassert(desc.name == type.name);
                jassert(desc.isInstrument == type.isInstrument);

                desc = type;
                return false;
            }
        }
        
        types.insert(0, type);
    }

    sendChangeMessage();
    return true;
}

void CustomKnownPluginList::removeType(const CustomPluginDescription& type)
{
    {
        ScopedLock lock(typesArrayLock);

        for (int i = types.size(); --i >= 0;)
            if (types.getUnchecked(i).isDuplicateOf(type))
                types.remove(i);
    }

    sendChangeMessage();
}

bool CustomKnownPluginList::isListingUpToDate(const String& fileOrIdentifier,
    AudioPluginFormat& formatToUse) const
{
    if (getTypeForFile(fileOrIdentifier) == nullptr)
        return false;

    ScopedLock lock(typesArrayLock);

    for (auto& d : types)
    {
        if (d.fileOrIdentifier == fileOrIdentifier &&  formatToUse.pluginNeedsRescanning(d))
        return false;
    }

    return true;
}

void CustomKnownPluginList::setCustomScanner(std::unique_ptr<CustomScanner> newScanner)
{
    PILOG("CustomKnownPluginList::setCustomScanner()", this);
    if (scanner != newScanner)
        scanner = std::move(newScanner);
}

bool CustomKnownPluginList::supportedPluginCheck(const String& name, const String& category, bool addOneFormat)
{
    bool exists = false;
    
    if (category == "Synth" || category == "Instrument|Synth" || category == "Instrument")
    {                                                                                                 
        if (addOneFormat)
        {
            for (auto& d : types)
            {
                if (d.name == name)
                {
                    exists = true;
                    break;
                }
                else
                    exists = false;
            }
        }
        else
            return true;
    }
    else
        return false;
    
    if (exists)
        return false;
    else
        return true;
}

bool CustomKnownPluginList::checkBlacklist(String file)
{
    // Making sure that the plugin is not in our factory black list
    for(auto& j : factoryBlackListedPlugins)
    {
        if(file.containsIgnoreCase(j))
            return false;
    }

    return true;
}

bool CustomKnownPluginList::doesExistInBlacklist(const String& fileOrIdentifier)
{
    if (blacklist.contains(fileOrIdentifier))
        return true;

    return false;
}

bool CustomKnownPluginList::scanAndAddFile(const String& fileOrIdentifier,
    const bool dontRescanIfAlreadyInList,
    OwnedArray<CustomPluginDescription>& typesFound,
    AudioPluginFormat& format, bool quickScan, bool customScan)
{
    PILOG("CustomKnownPluginList::scanAndAddFile()", this);
    const ScopedLock sl(scanLock);

    if (dontRescanIfAlreadyInList
        && getTypeForFile(fileOrIdentifier) != nullptr)
    {
        bool needsRescanning = false;

        ScopedLock lock(typesArrayLock);

        for (auto& d : types)
        {
            if (d.fileOrIdentifier == fileOrIdentifier && d.pluginFormatName == format.getName())
            {
                if (format.pluginNeedsRescanning(d))
                    needsRescanning = true;                
                else
                {
                    if (quickScan)
                    {
                        if (supportedPluginCheck(d.name, d.category, true))
                            typesFound.add(new CustomPluginDescription(d));
                    }
                    else
                    {
                        if (supportedPluginCheck(d.name, d.category, false))
                            typesFound.add(new CustomPluginDescription(d));
                    }
                }                                   
            }
        }

        if (!needsRescanning)
            return false;
    }

    if (blacklist.contains(fileOrIdentifier))
        return false;

    OwnedArray<CustomPluginDescription> found;

    {
        const ScopedUnlock sl2(scanLock);

        if (scanner != nullptr)
        {
            if (!scanner->findPluginTypesFor(format, found, fileOrIdentifier, customScan))
                addToBlacklist(fileOrIdentifier);
        }
        else
            return false; // no in process scan for this scanner
    }

    for (auto* desc : found)
    {
        if (desc == nullptr)
        {
            jassertfalse;
            continue;
        }

        if (quickScan)
        {
            if (supportedPluginCheck(desc->name, desc->category, true))
            {
                addType(*desc);
                typesFound.add(new CustomPluginDescription(*desc));
            }
        }
        else
        {
            if (supportedPluginCheck(desc->name, desc->category, false))
            {
                addType(*desc);
                typesFound.add(new CustomPluginDescription(*desc));
            }
        }
    }

    return !found.isEmpty();
}

void CustomKnownPluginList::scanAndAddDragAndDroppedFiles(AudioPluginFormatManager& formatManager,
    const StringArray& files,
    OwnedArray<CustomPluginDescription>& typesFound)
{

    for (const auto& filenameOrID : files)
    {
        PILOG_UNOBFUS("[Drag and drop]: Dropped the file: " + filenameOrID, this);
        
        bool found = false;

        for (auto format : formatManager.getFormats())
        {
            if (format->fileMightContainThisPluginType(filenameOrID)
                && scanAndAddFile(filenameOrID, true, typesFound, *format, false, true))
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            File f(filenameOrID);

            if (f.isDirectory())
            {
                PILOG_UNOBFUS("[Drag and drop]: Dropped the directory: " + f.getFullPathName(), this);
                StringArray s;

                for (auto& subFile : f.findChildFiles(File::findFilesAndDirectories, false))
                {
                    s.add(subFile.getFullPathName());
                    PILOG_UNOBFUS("subFile.getFullPathName() " + subFile.getFullPathName(), this);
                }

                scanAndAddDragAndDroppedFiles(formatManager, s, typesFound);
            }
        }
    }

    scanFinished();
}

void CustomKnownPluginList::scanFinished()
{
    PILOG("CustomKnownPluginList::scanFinished()", this);

    if (scanner != nullptr)
        scanner->scanFinished();
}

const StringArray& CustomKnownPluginList::getBlacklistedFiles() const
{
    return blacklist;
}

void CustomKnownPluginList::addToBlacklist(const String& fileOrIdentifier)
{
    if (!blacklist.contains(fileOrIdentifier))
    {
        blacklist.add(fileOrIdentifier);
        sendChangeMessage();
    }
}

void CustomKnownPluginList::removeFromBlacklist(const String& fileOrIdentifier)
{
    const int index = blacklist.indexOf(fileOrIdentifier);

    if (index >= 0)
    {
        auto& fileName = blacklist[index];

        blacklist.remove(index);

        StringArray crashedPlugins = readDeadMansPedalFile();
        crashedPlugins.removeString(fileName);
        setDeadMansPedalFile(crashedPlugins);

        sendChangeMessage();
    }
}

void CustomKnownPluginList::clearBlacklistedFiles()
{
    if (blacklist.size() > 0)
    {
        blacklist.clear();
        sendChangeMessage();
    }
}

//==============================================================================
struct PluginSorter
{
    PluginSorter(CustomKnownPluginList::SortMethod sortMethod, bool forwards) noexcept
        : method(sortMethod), direction(forwards ? 1 : -1) {}

    bool operator() (const CustomPluginDescription& first, const CustomPluginDescription& second) const
    {
        int diff = 0;

        switch (method)
        {
        case CustomKnownPluginList::sortByCategory:           diff = first.category.compareNatural(second.category, false); break;
        case CustomKnownPluginList::sortByManufacturer:       diff = first.manufacturerName.compareNatural(second.manufacturerName, false); break;
        case CustomKnownPluginList::sortByFormat:             diff = first.pluginFormatName.compare(second.pluginFormatName); break;
        case CustomKnownPluginList::sortByFileSystemLocation: diff = lastPathPart(first.fileOrIdentifier).compare(lastPathPart(second.fileOrIdentifier)); break;
        case CustomKnownPluginList::sortByInfoUpdateTime:     diff = compare(first.lastInfoUpdateTime, second.lastInfoUpdateTime); break;
        case CustomKnownPluginList::sortAlphabetically:
        case CustomKnownPluginList::defaultOrder:
        default: break;
        }

        if (diff == 0)
            diff = first.name.compareNatural(second.name, false);

        return diff * direction < 0;
    }

private:
    static String lastPathPart(const String& path)
    {
        return path.replaceCharacter('\\', '/').upToLastOccurrenceOf("/", false, false);
    }

    static int compare(Time a, Time b) noexcept
    {
        if (a < b)   return -1;
        if (b < a)   return 1;

        return 0;
    }

    CustomKnownPluginList::SortMethod method;
    int direction;
};

void CustomKnownPluginList::sort(const SortMethod method, bool forwards)
{
    if (method != defaultOrder)
    {
        Array<CustomPluginDescription> oldOrder, newOrder;

        {
            ScopedLock lock(typesArrayLock);

            oldOrder.addArray(types);
            std::stable_sort(types.begin(), types.end(), PluginSorter(method, forwards));
            newOrder.addArray(types);
        }

        auto hasOrderChanged = [&]
        {
            for (int i = 0; i < oldOrder.size(); ++i)
                if (!oldOrder[i].isDuplicateOf(newOrder[i]))
                    return true;

            return false;
        }();

        if (hasOrderChanged)
            sendChangeMessage();
    }
}

//==============================================================================
std::unique_ptr<XmlElement> CustomKnownPluginList::createXml() const
{
    auto e = std::make_unique<XmlElement>("KNOWNPLUGINS");

    {
        ScopedLock lock(typesArrayLock);

        for (int i = types.size(); --i >= 0;)
            e->prependChildElement(types.getUnchecked(i).createXml().release());
    }

    for (auto& b : blacklist)
        e->createNewChildElement("BLACKLISTED")->setAttribute("id", b);

    return e;
}

void CustomKnownPluginList::recreateFromXml(const XmlElement& xml)
{
    clear();
    clearBlacklistedFiles();

    if (xml.hasTagName("KNOWNPLUGINS"))
    {
        for (auto* e : xml.getChildIterator())
        {
            CustomPluginDescription info;

            if (e->hasTagName("BLACKLISTED"))
                blacklist.add(e->getStringAttribute("id"));
            else if (info.loadFromXml(*e))
                addType(info);
        }
    }
}

//==============================================================================
struct PluginTreeUtils
{
    enum { menuIdBase = 0x324503f4 };

    static void buildTreeByFolder(CustomKnownPluginList::PluginTree& tree, const Array<CustomPluginDescription>& allPlugins)
    {
        for (auto& pd : allPlugins)
        {
            auto path = pd.fileOrIdentifier.replaceCharacter('\\', '/')
                .upToLastOccurrenceOf("/", false, false);

            if (path.substring(1, 2) == ":")
                path = path.substring(2);

            addPlugin(tree, pd, path);
        }

        optimiseFolders(tree, false);
    }

    static void optimiseFolders(CustomKnownPluginList::PluginTree& tree, bool concatenateName)
    {
        for (int i = tree.subFolders.size(); --i >= 0;)
        {
            auto& sub = *tree.subFolders.getUnchecked(i);
            optimiseFolders(sub, concatenateName || (tree.subFolders.size() > 1));

            if (sub.plugins.isEmpty())
            {
                for (auto* s : sub.subFolders)
                {
                    if (concatenateName)
                        s->folder = sub.folder + "/" + s->folder;

                    tree.subFolders.add(s);
                }

                sub.subFolders.clear(false);
                tree.subFolders.remove(i);
            }
        }
    }

    static void buildTreeByCategory(CustomKnownPluginList::PluginTree& tree,
        const Array<CustomPluginDescription>& sorted,
        const CustomKnownPluginList::SortMethod sortMethod)
    {
        String lastType;
        auto current = std::make_unique<CustomKnownPluginList::PluginTree>();

        for (auto& pd : sorted)
        {
            String thisType;

            switch (sortMethod)
            {
            case CustomKnownPluginList::sortByCategory:   thisType = pd.category;                                break;
            case CustomKnownPluginList::sortAlphabetically:
            case CustomKnownPluginList::sortByManufacturer:
            case CustomKnownPluginList::sortByFormat:
            case CustomKnownPluginList::sortByFileSystemLocation:
            case CustomKnownPluginList::sortByInfoUpdateTime:
            case CustomKnownPluginList::defaultOrder:
            default:                                      thisType = pd.manufacturerName;                        break;
            }

            if (!thisType.containsNonWhitespaceChars())
                thisType = "Other";

            if (!thisType.equalsIgnoreCase(lastType))
            {
                if (current->plugins.size() + current->subFolders.size() > 0)
                {
                    current->folder = lastType;
                    tree.subFolders.add(std::move(current));
                    current = std::make_unique<CustomKnownPluginList::PluginTree>();
                }

                lastType = thisType;
            }

            current->plugins.add(pd);
        }

        if (current->plugins.size() + current->subFolders.size() > 0)
        {
            current->folder = lastType;
            tree.subFolders.add(std::move(current));
        }
    }

    static void addPlugin(CustomKnownPluginList::PluginTree& tree, CustomPluginDescription pd, String path)
    {
#if JUCE_MAC
        if (path.containsChar(':'))
            path = path.fromFirstOccurrenceOf(":", false, false); // avoid the special AU formatting nonsense on Mac..
#endif

        if (path.isEmpty())
        {
            tree.plugins.add(pd);
        }
        else
        {
            auto firstSubFolder = path.upToFirstOccurrenceOf("/", false, false);
            auto remainingPath = path.fromFirstOccurrenceOf("/", false, false);

            for (int i = tree.subFolders.size(); --i >= 0;)
            {
                auto& subFolder = *tree.subFolders.getUnchecked(i);

                if (subFolder.folder.equalsIgnoreCase(firstSubFolder))
                {
                    addPlugin(subFolder, pd, remainingPath);
                    return;
                }
            }

            auto* newFolder = new CustomKnownPluginList::PluginTree();
            newFolder->folder = firstSubFolder;
            tree.subFolders.add(newFolder);
            addPlugin(*newFolder, pd, remainingPath);
        }
    }

    static bool containsDuplicateNames(const Array<CustomPluginDescription>& plugins, const String& name)
    {
        int matches = 0;

        for (auto& p : plugins)
            if (p.name == name && ++matches > 1)
                return true;

        return false;
    }

    static bool addToMenu(const CustomKnownPluginList::PluginTree& tree, PopupMenu& m,
        const Array<CustomPluginDescription>& allPlugins,
        const String& currentlyTickedPluginID)
    {
        bool isTicked = false;

        for (auto* sub : tree.subFolders)
        {
            PopupMenu subMenu;
            auto isItemTicked = addToMenu(*sub, subMenu, allPlugins, currentlyTickedPluginID);
            isTicked = isTicked || isItemTicked;

            m.addSubMenu(sub->folder, subMenu, true, nullptr, isItemTicked, 0);
        }

        auto getPluginMenuIndex = [&](const CustomPluginDescription& d)
        {
            int i = 0;

            for (auto& p : allPlugins)
            {
                if (p.isDuplicateOf(d))
                    return i + menuIdBase;

                ++i;
            }

            return 0;
        };

        for (auto& plugin : tree.plugins)
        {
            auto name = plugin.name;

            if (containsDuplicateNames(tree.plugins, name))
                name << " (" << plugin.pluginFormatName << ')';

            auto isItemTicked = plugin.matchesIdentifierString(currentlyTickedPluginID);
            isTicked = isTicked || isItemTicked;

            m.addItem(getPluginMenuIndex(plugin), name, true, isItemTicked);
        }

        return isTicked;
    }
};

std::unique_ptr<CustomKnownPluginList::PluginTree> CustomKnownPluginList::createTree(const Array<CustomPluginDescription>& types, SortMethod sortMethod)
{
    Array<CustomPluginDescription> sorted;
    sorted.addArray(types);

    std::stable_sort(sorted.begin(), sorted.end(), PluginSorter(sortMethod, true));

    auto tree = std::make_unique<PluginTree>();

    if (sortMethod == sortByCategory || sortMethod == sortByManufacturer || sortMethod == sortByFormat)
    {
        PluginTreeUtils::buildTreeByCategory(*tree, sorted, sortMethod);
    }
    else if (sortMethod == sortByFileSystemLocation)
    {
        PluginTreeUtils::buildTreeByFolder(*tree, sorted);
    }
    else
    {
        for (auto& p : sorted)
            tree->plugins.add(p);
    }

    return tree;
}

//==============================================================================
void CustomKnownPluginList::addToMenu(PopupMenu& menu, const Array<CustomPluginDescription>& types, SortMethod sortMethod,
    const String& currentlyTickedPluginID)
{
    auto tree = createTree(types, sortMethod);
    PluginTreeUtils::addToMenu(*tree, menu, types, currentlyTickedPluginID);
}

int CustomKnownPluginList::getIndexChosenByMenu(const Array<CustomPluginDescription>& types, int menuResultCode)
{
    auto i = menuResultCode - PluginTreeUtils::menuIdBase;
    return isPositiveAndBelow(i, types.size()) ? i : -1;
}

//==============================================================================
CustomKnownPluginList::CustomScanner::CustomScanner() {}
CustomKnownPluginList::CustomScanner::~CustomScanner() {}

void CustomKnownPluginList::CustomScanner::scanFinished() {}

bool CustomKnownPluginList::CustomScanner::shouldExit() const noexcept
{
    PILOG("CustomKnownPluginList::CustomScanner::shouldExit()", nullptr);

    if (auto* job = ThreadPoolJob::getCurrentThreadPoolJob())
        return job->shouldExit();

    return false;
}

void CustomKnownPluginList::setDeadMansPedalFile(const StringArray& newContents)
{
    if (deadMansPedalFile.getFullPathName().isNotEmpty())
        deadMansPedalFile.replaceWithText(newContents.joinIntoString("\n"), true, true);
}

void CustomKnownPluginList::applyBlacklistingsFromDeadMansPedal()
{
    // If any plugins have crashed recently when being loaded, move them to the
    // end of the list to give the others a chance to load correctly..
    for (auto& crashedPlugin : readDeadMansPedalFile())
        addToBlacklist(crashedPlugin);
}

StringArray CustomKnownPluginList::readDeadMansPedalFile()
{
    StringArray lines;
    deadMansPedalFile.readLines(lines);
    lines.removeEmptyStrings();
    return lines;
}
