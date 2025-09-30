/*
  ==============================================================================

    CommonGUIState.cpp
    Created: 8 May 2023 8:35:34am
    Author:  Suganthan

  ==============================================================================
*/

#include "CommonGUIState.h"
#include "../UserManagement/Security/FileManager.h"

CommonGUIState::CommonGUIState(State& stateToUse)
    : state(stateToUse)
    , fromGUI(state.fromGUIWrapper.getForWriter())
    , changePresetListener(state.changePresetToIdx, [&] { updateSelectedOasisPreset(state.changePresetToIdx); updateHistory++; }, false)
{
    //Initilise Record.midi file 
    int fileIdx = fromGUI.randomBetween(1, 100000);
    recordMidiFileName = EASY_OBFUS_JS("record") + String(fileIdx);
#if JUCE_WINDOWS
    recordedMidiFile = File(FileManager::getArpDropAppDataDir().getFullPathName() + "\\Recordings\\").getChildFile(recordMidiFileName).withFileExtension(EASY_OBFUS_JS("mid"));
#else
    recordedMidiFile = File(FileManager::getArpDropAppDataDir().getFullPathName() + "/Recordings").getChildFile(recordMidiFileName).withFileExtension(EASY_OBFUS_JS("mid"));
#endif

    globalUserSettings = FileManager::getFileNamed(EASY_OBFUS("Global User"), "settings");

    for (int i = 0; i < 5; i++)
        PresetMakerSets.create();

    updatePresetsList();
    updateFavList();
}

File CommonGUIState::getArpPresetFile()
{
    return getPresetFile("xyPad-v2", "xml");
}

File CommonGUIState::getFavPresetFile()
{
    return getPresetFile("favourites", "xml");
}

File CommonGUIState::getPresetFile(String name, String extension)
{
    auto file = FileManager::getFileNamed(name, extension);

    if (!file.existsAsFile())
    {
        file.create();
        auto parentElement = XmlElement{ "Presets" };
        file.replaceWithText(parentElement.toString());
    }

    return file;
}

void CommonGUIState::updatePresetsList()
{
    if (auto existingData = juce::XmlDocument::parse(getArpPresetFile()))
    {
        arpPresets.clear();

        auto presets = ValueTree::fromXml(*existingData);
        for (auto preset : presets)
        {
            ArpPreset arpPreset;
            arpPreset.uniqueId = preset.getProperty("id");
            arpPreset.groupId = preset.getProperty("groupId");

            arpPreset.fOffset = preset.getProperty("fOffset");
            arpPreset.evenOffset = preset.getProperty("evenOffset");
            arpPreset.globalOffset = preset.getProperty("globalOffset");

            arpPreset.notesCount = preset.getProperty("notesCount");
            arpPreset.loopLength = preset.getProperty("loopLength");

            arpPreset.triggers = preset.getProperty("triggers");

            arpPreset.xName = preset.getProperty("xName");
            arpPreset.yName = preset.getProperty("yName");

            arpPreset.intervals = preset.getProperty("intervals");
            arpPreset.mutes = preset.getProperty("mutes");

            bool added = false;
            for (int j = 0; j < arpPresets.size(); j++)
            {
                int existingFOff = roundToInt(arpPresets[j][0].fOffset.getFloatValue() * 1000.f);
                int currentFOff = roundToInt(arpPreset.fOffset.getFloatValue() * 1000.f);

                if (existingFOff == currentFOff) {
                    arpPresets[j].push_back(arpPreset);
                    added = true;
                    break;
                }
                else if (currentFOff < existingFOff) {
                    arpPresets.insert(j, { arpPreset });
                    added = true;
                    break;
                }
            }
            if (!added)
                arpPresets.push_back({ arpPreset });
        }
    }
}

void CommonGUIState::updateFavList()
{
    if (auto existingData = juce::XmlDocument::parse(getFavPresetFile()))
    {
        state.favPresets.clear();

        auto presets = ValueTree::fromXml(*existingData);
        for (auto preset : presets)
        {
            ArpPreset arpPreset;
            arpPreset.uniqueId = preset.getProperty("id");
            arpPreset.groupId = preset.getProperty("groupId");

            arpPreset.fOffset = preset.getProperty("fOffset");
            arpPreset.evenOffset = preset.getProperty("evenOffset");
            arpPreset.globalOffset = preset.getProperty("globalOffset");

            arpPreset.notesCount = preset.getProperty("notesCount");
            arpPreset.loopLength = preset.getProperty("loopLength");

            arpPreset.triggers = preset.getProperty("triggers");
            arpPreset.mutes = preset.getProperty("mutes");

            arpPreset.xName = preset.getProperty("xName");
            arpPreset.yName = preset.getProperty("yName");

            arpPreset.intervals = preset.getProperty("intervals");

            arpPreset.updatePpq();
            state.favPresets.push_back({ arpPreset });
        }
    }
}

void CommonGUIState::updateFavFile()
{
    ValueTree favXMLTree{ "Presets" };

    for (auto& preset : state.favPresets)
    {
        ValueTree xmlElement{ "Preset" };

        xmlElement.setProperty("id", preset.uniqueId, nullptr);
        xmlElement.setProperty("groupId", preset.groupId, nullptr);

        xmlElement.setProperty("fOffset", preset.fOffset, nullptr);
        xmlElement.setProperty("evenOffset", preset.evenOffset, nullptr);
        xmlElement.setProperty("globalOffset", preset.globalOffset, nullptr);

        xmlElement.setProperty("notesCount", preset.notesCount, nullptr);
        xmlElement.setProperty("loopLength", preset.loopLength, nullptr);

        xmlElement.setProperty("triggers", preset.triggers, nullptr);
        xmlElement.setProperty("mutes", preset.mutes, nullptr);
        xmlElement.setProperty("intervals", preset.intervals, nullptr);

        xmlElement.setProperty("xName", preset.xName, nullptr);
        xmlElement.setProperty("yName", preset.yName, nullptr);

        favXMLTree.addChild(xmlElement, -1, nullptr);
    }

    if (auto updatedFavs = favXMLTree.createXml())
    {
        auto content = updatedFavs->toString();
        getFavPresetFile().replaceWithText(content);
        updateFavList();
    }
}

void CommonGUIState::updateSelectedOasisPreset(int idx)
{
    selRing = idx;
    selPresetMakerIdx = -1;
    selFavIdx = -1;
    selectedPreset = state.oasis[idx];
    updateGUIFromPreset(state.oasis[idx]);
    repaintOasis++;
}

void CommonGUIState::updateGUIFromPreset(ArpPreset preset)
{
    if (preset.uniqueId > 0)
    {
        bool isInputsAvailable = false;
        std::vector<int> intervals;
        std::vector<bool> mutes;

        if (preset.fOffset.isNotEmpty())
        {
            state.params.fOffset->beginChangeGesture();
            state.params.fOffset.set(preset.fOffset.getFloatValue());
            state.params.fOffset->endChangeGesture();
        }
        if (preset.evenOffset.isNotEmpty())
        {
            state.params.evenOffset->beginChangeGesture();
            state.params.evenOffset.set(preset.evenOffset.getFloatValue());
            state.params.evenOffset->endChangeGesture();
        }
        if (preset.globalOffset.isNotEmpty())
        {
            state.params.globalOffset->beginChangeGesture();
            state.params.globalOffset.set(preset.globalOffset.getFloatValue());
            state.params.globalOffset->endChangeGesture();
        }

        if (preset.triggers.isNotEmpty())
        {
            for (int i = 0; i < state.triggers.size(); i++)
                state.triggers[i].enabled = (preset.triggers[i] == '1') ? true : false;
            repaintDropsVisualizer++;
        }
        if (preset.intervals.isNotEmpty())
        {
            auto strVec = splitIntoVec(preset.intervals, ',');

            for (auto& intervalStr : strVec)
            {
                int interval = intervalStr.getIntValue();
                intervals.push_back(interval);
            }
            
            isInputsAvailable = true;
        }
        if (preset.mutes.isNotEmpty())
        {
            for (auto muteChar : preset.mutes)
            {
                bool mute = (muteChar == '1') ? true : false;
                mutes.push_back(mute);
            }
            isInputsAvailable = isInputsAvailable && true;
        }

        if (isInputsAvailable && !fromGUI.singleInputsLocked)
        {
            if (mutes.size() != intervals.size()) jassertfalse;

            NoteInputSet newInputs;
            
            for (size_t i = 0; i < intervals.size(); i++)
                newInputs.push_back({ intervals[i], mutes[i] });
            
            fromGUI.singleNoteInputs = newInputs;
            pushFromGUItoProcessor();
        }
        pointPresetLoaded++;
    }
}

int CommonGUIState::findIndexOf(Vector<Vector<int>> menuItems, Vector<int> destination)
{
    destination.sort();
    for (int i = 0; i < menuItems.size(); i++)
    {
        if (destination.size() != menuItems[i].size())
            continue;

        int count = 0;
        for (int j = 0; j < destination.size(); j++)
            if (destination[j] == menuItems[i][j])
                count++;
        if (count == destination.size())
            return i;
    }
    return -1;
}

void CommonGUIState::pushFromGUItoProcessor()
{
    state.fromGUIWrapper.pushFromWriter();
}

void CommonGUIState::loadGlobalSettings()
{
    if (auto settings = XmlDocument::parse(globalUserSettings))
    {
        skinIdx = settings->getIntAttribute("skinIdx");
        defaultMode = settings->getIntAttribute("defaultMode");
        pluginSize = settings->getIntAttribute("pluginSize");
    }
}

void CommonGUIState::saveGlobalSettings()
{
    if (!globalUserSettings.existsAsFile())
        globalUserSettings.create();
    
    auto parentElement = XmlElement { "Settings" };
    parentElement.setAttribute("skinIdx", skinIdx);
    parentElement.setAttribute("defaultMode", defaultMode);
    parentElement.setAttribute("pluginSize", pluginSize);
    
    globalUserSettings.replaceWithText(parentElement.toString());
}

void CommonGUIState::serialize(EA::Reflector &ref)
{
    ref.add("selRing", selRing);
    
    auto helper = VecSerializer<String>{ colourButtonCustomTexts, "bubbleMessages" };
    ref.addChild("bubbleMessages", helper);

    auto pmSerializer = VecSerializer<ArpPreset>(PresetMakerSets, "PresetMakerSets");
    ref.addChild("PresetMakerSets", pmSerializer);

    auto multiInputsSerializer = VecSerializer<NoteInputSet>(fromGUI.multiNoteInputs, "multiNoteInputs");
    ref.addChild("multiNoteInputs", multiInputsSerializer);

    auto multiInputPresetSerializer = VecSerializer<ArpPreset>(fromGUI.multiInputPresets, "multiInputPresets");
    ref.addChild("multiInputPresets", multiInputPresetSerializer);

    ref.addChild("singleNoteInputs", fromGUI.singleNoteInputs);
    ref.add("noteInputsSrcChanger", fromGUI.changeInputsSource);
    ref.add("seqInputsLength", fromGUI.seqInputslength);
    ref.add("inputMode", fromGUI.mode);


    if (ref.isSaving())
    {
        ref.add("resizePercent", pluginSize);
        ref.add("recordFileName", recordMidiFileName);
    }

    if (ref.isLoading())
    {
        if (recordedMidiFile.existsAsFile())
            recordedMidiFile.deleteFile();
        
        ref.add("resizePercent", pluginSize);
        ref.add("recordFileName", recordMidiFileName);

#if JUCE_WINDOWS
    recordedMidiFile = File(FileManager::getArpDropAppDataDir().getFullPathName() + "\\Recordings\\").getChildFile(recordMidiFileName).withFileExtension(EASY_OBFUS_JS("mid"));
#else
    recordedMidiFile = File(FileManager::getArpDropAppDataDir().getFullPathName() + "/Recordings").getChildFile(recordMidiFileName).withFileExtension(EASY_OBFUS_JS("mid"));
#endif
        pushFromGUItoProcessor();
    }

}

int CommonGUIState::tidy(float offsetValue)
{
    return int(round(offsetValue * 1000));
}

int CommonGUIState::tidy(String offsetAsString)
{
    return int(round(offsetAsString.getFloatValue() * 1000));
}

void CommonGUIState::loadFirstOasisPreset()
{
    if (state.oasis.size() > 0) 
    {
        //load 1st Oasis Preset
        selRing = 0;
        selectedPreset = state.oasis[0];
        updateGUIFromPreset(state.oasis[0]);
    }
}

void CommonGUIState::fixOasisSize()
{
    for (int i = state.oasis.size(); i < 5; i++)
        state.oasis.push_back(ArpPreset{});
}

void CommonGUIState::loadTimeSignBasedOasis()
{
    if (arpPresets.size() == 0) return;

    state.oasis.clear();
    Vector<ArpPreset> tempOasis;

    int selectedGroupId = (timeSignLock == 0) 
                            ? fromGUI.randomBetween(1, 5) 
                            : timeSignLock;

    for (int i = 0; i < arpPresets.size(); i++)
        for (auto& preset : arpPresets[i])
        {
            if (preset.groupId == selectedGroupId)
                tempOasis.push_back(preset);
        }

    int startIdx = diceSetIdx * 5;
    int endIdx = startIdx + 5;

    diceSetIdx++;
    
    if (endIdx > tempOasis.size()) 
    {
        for (int i = tempOasis.size() - 1; i >= startIdx; i--)
            state.oasis.push_back(tempOasis[i]);

        startIdx = diceSetIdx = 0;
        endIdx = 5 - state.oasis.size();
    }
    for (int i = startIdx; i < endIdx; i++)
        state.oasis.push_back(tempOasis[i]);

    //PPQ's Update
    for (auto& preset : state.oasis)
        preset.updatePpq();

    if (state.oasis.size() > 0)
        loadFirstOasisPreset();

    fixOasisSize();
    repaintOasis++;
}

int CommonGUIState::findIndexOfSelNoteInputs()
{
    for (int i = 0; i < inputIntervalSets.size(); i++)
    {
        if (inputIntervalSets[i].second.size() != fromGUI.singleNoteInputs.size()) continue;

        int count = 0;
        for (int j = 0; j < inputIntervalSets[i].second.size(); j++)
        {
            if (inputIntervalSets[i].second.contains(fromGUI.singleNoteInputs[j].interval))
                count++;
            else
                break;
        }

        if (count == inputIntervalSets[i].second.size())
            return i;
    }

    return -1;
}

History CommonGUIState::getCurrentStateAsHistory()
{
    History history;

    //state
    history.scatter = state.params.fOffset.get();
    history.variation = state.params.evenOffset.get();
    history.notesCount = state.params.notesCount.get();
    history.start = state.params.globalOffset.get();
    history.gate = state.params.gate.get();
    history.speed = state.loopLength.load();
    history.oasis = state.oasis;

    //cgs
    history.selRing = selRing;
    history.selFavIdx = selFavIdx;
    history.selPresetMakerIdx = selPresetMakerIdx;
    history.favPresets = state.favPresets;
    
    //fromGUI
    history.sqRootLive = fromGUI.sQRootLive;
    history.sqRootSeq = fromGUI.sQRootSeq;
    history.sQIntervalsLive = fromGUI.sQIntervalsLive;
    history.sQIntervalsSeq = fromGUI.sQIntervalsSeq;
    history.singleNoteInputs = fromGUI.singleNoteInputs;
    history.multiNoteInputs = fromGUI.multiNoteInputs;
    history.multiInputPresets = fromGUI.multiInputPresets;

    return history;
}

std::vector<String> CommonGUIState::splitIntoVec(String str, char spliter)
{
    using namespace std;

    std::vector<String> vec;

    stringstream stream(str.toStdString());
    string word;

    while (getline(stream, word, spliter))
        vec.push_back(String(word));

    return vec;
}
