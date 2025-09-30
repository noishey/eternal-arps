/*
  ==============================================================================

    CommonGUIState.h
    Created: 8 May 2023 8:35:34am
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include "State.h"
#include "History.h"
#include "PreeTreeElement.h"
#include "../UserManagement/Security/FileManager.h"
#include "../ArpComps/ArpPreset.h"
#include "PluginFonts.h"

struct CommonGUIState
{
    enum ColourIds
    {
        textColourId = 100,
        backgroundColour = 101,
        backgroundColourPop = 102,
    };

    CommonGUIState(State& stateToUse);

    State& state;
    FromGUIToProcessor& fromGUI;
    String wrapperTypeString;

    //ARP DROPS
    int window = 0;        // 0::Arps, 1::Sounds, 2::Favourites, 3::Poc, 4::Settings

    EA::Vector<String> xyPadMenuItemNames = { "fOffset", "evenOffset", "globalOffset" };
    int selXParamsIdx = 0;
    int selYParamsIdx = 1;
    
    Vector<String> colourButtonCustomTexts = {"1" ,"2", "3", "4", "5", "6", "7", "8"};
    std::vector<bool>clrBtnState = { true, true, true, true, true, true, true, true };

    int xyPadMode = 0; // 0 - write, 1 - read 
    int padPresetFileChanged = 0;
    int repaintDropsVisualizer = 0;
    int repaintOasis = 0;
    int updateSqOutputMenuGUI = 0;
    int recreateMainWindow = 0;

    Vector<Vector<ArpPreset>> arpPresets;
    ArpPreset selectedPreset;
    
    int hostChanged = 0;

    int selRing = -1;
    int addSlots = -1;
    int removeSlots = -1;
    int presetsPushed = -1;
    int selFavIdx = -1;
    int selPresetMakerIdx = -1;

    int selFilter = 0; //0::All
    
    int triggerSaveAsPreset = 0, triggerClearAllPresets = 0;
    Vector<ArpPreset>favTabPresetsToSave;
    Vector<ArpPreset>PresetMakerSets;

    Vector<Colour> xyPadColors = { Colour(70, 20, 210), Colours::tomato, Colours::green, Colours::maroon
                            , Colours::limegreen, Colours::steelblue, Colours::darkgoldenrod, Colours::mediumorchid };
    
    /*
    1 - 4/4 (even)
    2 - 3/4 (trio)
    3 - 5/8
    4 - 7/8
    5 - 9/8
    6 - 11/8
    7 - 13/8
    
    0 - Random
    */
    int timeSignLock = 0;
    
    File getPresetFile(String name, String extension);
    File getArpPresetFile();
    File getFavPresetFile();

    void updatePresetsList();
    void updateFavList();

    void updateFavFile();
    
    void updateSelectedOasisPreset(int idx);
    void updateGUIFromPreset(ArpPreset);
    int pointPresetLoaded = 0;
    int savePreset = 0;
    
    EA::AtomicListener<int> changePresetListener;

    int selInputRowIdx = -1;
    int addNewInputsRow = 0;
    
    bool isVelCurveHover = false;
    bool isVelLimitHover = false;

    EA::Vector<std::pair<String, EA::Vector<int>>> inputIntervalSets = //1::Name, 2::List of Intervals
    {
         {"Major scale",{ 0,2,4,5,7,9,11 }}
        ,{"Minor scale",{ 0,2,3,5,7,8,10 }}
        ,{"Blues",{ 0,3,5,6,7,10 }}
        ,{"Magic Note",{ 0,2,4,6,9,11 }}
        ,{"Major 6",{ 0,4,7,9 }}
        ,{"Major 11",{ 0,4,7,11 }}
        ,{"Min/Maj 7",{ 0,3,7,11 }}
        ,{"Minor 6",{ 0,3,7,9 }}
        ,{"Minor 7",{ 0,3,7,10 }}
        ,{"Add 11",{ 0,4,7,17 }}
        ,{"Major",{0,4,7}}
        ,{"Major 7",{0,4,7,11}}
        ,{"Major 9",{0,4,7,11,14}}
        ,{"Minor",{0,3,7}}
        ,{"Minor 9",{0,3,7,10,14}}
        ,{"Minor 7#5",{0,3,8,10}}
        ,{"Minor 7b9",{0,3,7,10,13}}
        ,{"Min/Maj 9",{0,3,7,11,14}}
        ,{"Augmented",{0,4,8}}
        ,{"Augmented 9",{0,4,8,14}}
        ,{"Aug/Maj 7",{0,4,8,11}}
        ,{"Aug/Maj 7(#5)",{0,4,8,10,14}}
        ,{"Aug/Maj 9",{0,4,8,11,14}}
        ,{"Diminished",{0,3,6}}
        ,{"Diminished 7",{0,3,6,9}}
        ,{"Diminished 9",{0,3,6,9,14}}
        ,{"Dim/Min 9",{0,3,6,9,13}}
        ,{"Half Dim (M7b5)",{0,3,6,10}}
        ,{"Half Dim 9",{0,3,6,10,14}}
        ,{"Half Dim/Min 9",{0,3,6,10,13}}
        ,{"Dominant",{0,4,6,10}}
        ,{"Dom 7",{0,4,7,10}}
        ,{"Dom 9",{0,4,7,10,14}}
        ,{"Dom 7 b9",{0,4,7,10,13}}
        ,{"Dom 7 #9",{0,4,7,10,15}}
        ,{"Dom 7 #5b9",{0,4,8,13}}
        ,{"Add 9",{0,4,7,14}}
        ,{"6 Add 9",{0,4,7,9,14}}
        ,{"7 Add 11",{0,4,7,10,17}}
        ,{"7 Add 13",{0,4,7,9,10}}
        ,{"M Add 9",{0,3,7,14}}
        ,{"m Add 11",{0,3,7,17}}
        ,{"M6 Add 9",{0,3,7,9,14}}
        ,{"m7 Add 11",{0,3,7,10,17}}
        ,{"m7 Add 13",{0,3,7,9,10}}
        ,{"Maj7 Add 11",{0,4,7,11,17}}
        ,{"MMaj7 Add 11",{0,3,7,11,17}}
        ,{"Maj7 Add 13",{0,4,7,9,11}}
        ,{"Maj7 Sus 4",{0,5,7,11}}
        ,{"m Maj7 Add 13#Sus",{0,3,7,9,11}}
        ,{"Sus 2",{0,2,7}}
        ,{"Sus 4",{0,5,7}}
        ,{"6 Sus 4",{0,5,7,9}}
        ,{"7 Sus 4",{0,5,7,10}}
        ,{"7 Sus4 b9",{0,5,7,10,13}}
        ,{"9 Sus 4",{0,5,7,10,14}}
        ,{"Maj 9 sus 4",{0,5,7,11,14}}
    };

    Vector<Vector<int>> sQIntervalSets{
        { 0,1,2,3,4,5,6,7,8,9,10,11 }, //Chromatic
        { 0,2,4,5,7,9,11 }, //major
        { 0,2,3,5,7,8,10 }, //minor
        { 0,4,7 }, //Maj Triad
        { 0,4,7,11 }, //Maj 7
        { 0,4,7,8 }, //Maj Dominant
        { 0,2,4,7,11 }, //Maj 6th
        { 0,2,4,7 }, //Maj 9th
        { 0,4,7,14 }, //Maj Add 9
        { 0,4,8,11 }, //Maj Augmented
        { 0,3,7 }, //Minor Triad
        { 0,3,7,10 }, //Min 7th
        { 0,3,7,11 }, //Min Maj 7th
        { 0,3,7,8 }, //Min 6th
        { 0,2,3,7,10 }, //Min 9th
        { 0,2,3,7 }, //Min Add 9
        { 0,3,8,10 }, //Min Augmented
        { 0,3,5,7,10 }, //Blues
        { 0,2,3,5,7,9,10 }, //Dorian
        { 0,2,4,5,7,9,10}, //Mixolydian
        { 0,1,3,5,7,8,10 }, //Phrygian
        { 0,2,4,6,7,8,11 }, //Lydian
        { 0,1,3,5,6,8,10 }, //Locrian
        { 0,2,3,5,7,8,11 }, //Harmonic Minor
        { 0,2,3,5,7,9,11 }, //Melodic Minor

        { 0,2,4,7,9 }, //Pentatonic Maj
        { 0,1,3,4,6,7,10 }, //Dim Half
        { 0,2,3,5,6,8,9,11 }, //Dim Whole
        { 0,3,4,6,8,11 }, //Augmented
        { 0,2,3,6,7,9,10 }, //Roumanian Min
        { 0,1,4,5,7,8,10 }, //Gypsy
        { 0,2,4,5,7,9 }, //Diatonic

        { 0,1,3,4,5,6,8,10 }, //Eight tone
        { 0,1,4,6,8,10,11 }, //Enigmatic
        { 0,2,3,5,6,7,8,11 }, //Algerian
        { 0,2,4,5,6,8,10 }, //Arabian
        { 0,1,3,7,8 }, //Balinese
        { 0,1,4,5,7,8,11 }, //Byzantine
        { 0,4,6,7,11 }, //Chinese
        { 0,2,5,7,10 }, //Egyptian
        { 0,2,4,5,7,8,10 }, //Hindu
        { 0,2,3,7,8 }, //Hirajoshi
        { 0,2,3,6,7,8,11 }, //Hungarian Gypsy

        { 0,1,5,7,8 }, //Japanese A
        { 0,2,5,7,8 }, //Japanese B
        { 0,1,4,5,6,8,11 }, //Persian
        { 0,5,4,6,7,9,10 }, //Prometheus
        { 0,1,4,5,8,9 }, //6 tone Symetical
        { 0,1,3,4,6,8,10 }, //Super Locrian
        { 0,2,4,6,8,10 }, //WholeTone
        { 0,3,6,9 }, //Diminished
        { 0,3,6,10 }, //Half Dim
        { 0,1,3,4,6,7,9,10 }, // Octatonic(h-w)
        { 0,2,3,5,6,8,9,11 }  // Octatonic(w-h)
    };
    
    bool isFilterKeyboardVisible = false;

    void fixOasisSize();
    void loadFirstOasisPreset();

    int diceSetIdx = 0;
    bool diceClicked = false;
    void loadTimeSignBasedOasis(); //for timeSign Lock

    int findIndexOfSelNoteInputs();
    
    Path diamond = Drawable::parseSVGPath("M7.31804 1.15962L12.2485 6.09008C12.5876 6.42917 12.5876 6.97895 12.2485 7.31804L7.31804 12.2485C6.97895 12.5876 6.42917 12.5876 6.09008 12.2485L1.15962 7.31804C0.820526 6.97895 0.820526 6.42917 1.15962 6.09008L6.09008 1.15962C6.42917 0.820526 6.97895 0.820526 7.31804 1.15962Z");

    void serialize(EA::Reflector& ref);

    //===== Helper Functions ==========================
    int findIndexOf(Vector<Vector<int>>menuItems, Vector<int>destination); //finds index of a Vector(dest) inside a Vector of Vector

    // converts floating Offset values into rounded Whole Numbers(ie, x 1000)
    int tidy(float offsetValue);
    int tidy(String offsetAsString);

    

    //==================================================

    int skinIdx = 1;                                    // 1 - White
    int pluginSize = 3;                                 // 1 - 80%, 2 - 90%, 3 - 100%, 4 - 120%
    int repaintReverbKnob = 0;
    int updateADSREnvelope = 0;

    int defaultMode = 0;                                // 0 - Trigger, 1 - Sequence, 2 - Live
    
    File globalUserSettings;

    void pushFromGUItoProcessor();                      // Called by GUI
    void loadGlobalSettings();
    void saveGlobalSettings();

    //Undo/Redo - History management
    EA::Vector<History> historyVec;
    History getCurrentStateAsHistory();
    std::vector<String> splitIntoVec(String str, char spliter);
    
    int updateHistory = 0;
    int historyIdx = -1; // points idx where current pluginState is present

    int undo = 0;
    int redo = 0;
    
    //Midi Capture
    bool midiCaptureVisible = false;
    String recordMidiFileName;
    File recordedMidiFile;
    EA::Atomic<int> midiFileChanged = 0;
};
