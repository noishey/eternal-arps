#pragma once
#include "CustomPluginDescription.h"
#include <ea_data_structures/ea_data_structures.h>

class CustomKnownPluginList : // public CustomKnownPluginList,
                              public ChangeBroadcaster
{
public:
    //==============================================================================
    /** Creates an empty list. */
    CustomKnownPluginList();

    /** Destructor. */
    ~CustomKnownPluginList() override;

    //==============================================================================
    /** Clears the list. */
    void clear();

    CustomKnownPluginList(KnownPluginList &&);
    CustomKnownPluginList(KnownPluginList &);

    CustomKnownPluginList &operator=(const KnownPluginList &);
    CustomKnownPluginList &operator=(KnownPluginList &&);

    /** Adds a type manually from its description. */
    bool addType(const CustomPluginDescription &type);

    /** Removes a type. */
    void removeType(const CustomPluginDescription &type);

    /** Returns the number of types currently in the list. */
    int getNumTypes() const noexcept;

    /** Returns a copy of the current list. */
    Array<CustomPluginDescription> getTypes() const;

    StringArray getSupportedPlugins();

    std::unique_ptr<CustomPluginDescription> getTypeForIndex(const int index) const;

    /** Returns the subset of plugin types for a given format. */
    Array<CustomPluginDescription> getTypesForFormat(AudioPluginFormat &) const;

    /** Looks for a type in the list which comes from this file. */
    std::unique_ptr<CustomPluginDescription> getTypeForFile(const String &fileOrIdentifier) const;

    /** Looks for a type in the list which matches a plugin type ID.

        The identifierString parameter must have been created by
        CustomPluginDescription::createIdentifierString().
    */
    std::unique_ptr<CustomPluginDescription> getTypeForIdentifierString(const String &identifierString) const;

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
    bool scanAndAddFile(const String &possiblePluginFileOrIdentifier,
                        bool dontRescanIfAlreadyInList,
                        OwnedArray<CustomPluginDescription> &typesFound,
                        AudioPluginFormat &formatToUse, bool quickScan = false, bool customScan = false);

    /** Tells a custom scanner that a scan has finished, and it can release any resources. */
    void scanFinished();

    /** Returns true if the specified file is already known about and if it
        hasn't been modified since our entry was created.
    */
    bool isListingUpToDate(const String &possiblePluginFileOrIdentifier,
                           AudioPluginFormat &formatToUse) const;

    /** Scans and adds a bunch of files that might have been dragged-and-dropped.
        If any types are found in the files, their descriptions are returned in the array.
    */
    void scanAndAddDragAndDroppedFiles(AudioPluginFormatManager &formatManager,
                                       const StringArray &filenames,
                                       OwnedArray<CustomPluginDescription> &typesFound);

    //==============================================================================
    /** Returns the list of blacklisted files. */
    const StringArray &getBlacklistedFiles() const;

    /** Adds a plugin ID to the black-list. */
    void addToBlacklist(const String &fileOrIdentifier);

    /** Removes a plugin ID from the black-list. */
    void removeFromBlacklist(const String &fileOrIdentifier);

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
    static void addToMenu(PopupMenu &menu, const Array<CustomPluginDescription> &types,
                          SortMethod sortMethod, const String &currentlyTickedPluginID = {});

    /** Converts a menu item index that has been chosen into its index in the list.
        Returns -1 if it's not an ID that was used.
        @see addToMenu
    */
    static int getIndexChosenByMenu(const Array<CustomPluginDescription> &types, int menuResultCode);

    //==============================================================================
    /** Sorts the list. */
    void sort(SortMethod method, bool forwards);

    //==============================================================================
    /** Creates some XML that can be used to store the state of this list. */
    std::unique_ptr<XmlElement> createXml() const;

    /** Recreates the state of this list from its stored XML format. */
    void recreateFromXml(const XmlElement &xml);

    //==============================================================================
    /** A structure that recursively holds a tree of plugins.
        @see CustomKnownPluginList::createTree()
    */
    struct PluginTree
    {
        String folder; /**< The name of this folder in the tree */
        OwnedArray<PluginTree> subFolders;
        Array<CustomPluginDescription> plugins;
    };

    /** Creates a PluginTree object representing the list of plug-ins. */
    static std::unique_ptr<PluginTree> createTree(const Array<CustomPluginDescription> &types, SortMethod sortMethod);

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
        virtual bool findPluginTypesFor(AudioPluginFormat &format,
                                        OwnedArray<CustomPluginDescription> &result,
                                        const String &fileOrIdentifier, bool customScan = false) = 0;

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

    bool checkBlacklist(String file);

    bool doesExistInBlacklist(const String &fileOrIdentifier);

    /** Reads the given dead-mans-pedal file and applies its contents to the list. */
    void applyBlacklistingsFromDeadMansPedal();

    void setDeadMansPedalFile(const StringArray &newContents);

    StringArray readDeadMansPedalFile();

private:
    Array<CustomPluginDescription> types;
    StringArray blacklist;
    std::unique_ptr<CustomScanner> scanner;
    CriticalSection scanLock, typesArrayLock;
    const File deadMansPedalFile = FileUtils::getAppFolder().getChildFile("BlackListedPlugins").withFileExtension("txt");

    Array<String> const factoryBlackListedPlugins{
        "PS-20 FX",
        "1be_bitdrive",
        "2WarpDelay_v1p2",
        "_elementtree-cpython-38",
        "AAS Player",
        "Ambience",
        "Analogy",
        "Anticode_v0p98",
        "AtlantisFilter",
        "AtlantisFilterMono",
        "AudioUnit:Effects/aufx",
        "AudioUnit:Effects/aumf",
        "AudioUnit:Synths/aumu,Clm5,-NI-",
        "AudioUnit:Synths/aumu,CVNS,ksWV",
        "AudioUnit:Synths/aumu,EL2S,ksWV",
        "AudioUnit:Synths/aumu,EL8S,ksWV",
        "AudioUnit:Synths/aumu,FMLB,ksWV",
        "AudioUnit:Synths/aumu,FOne,FabF",
        "AudioUnit:Synths/aumu,FT2i,FabF",
        "AudioUnit:Synths/aumu,GR8S,ksWV",
        "AudioUnit:Synths/aumu,GRHS,ksWV",
        "AudioUnit:Synths/aumu,JFGS,ksWV",
        "AudioUnit:Synths/aumu,JFWS,ksWV",
        "AudioUnit:Synths/aumu,MFPS,ksWV",
        "AudioUnit:Synths/aumu,MLTN,Artu",
        "AudioUnit:Synths/aumu,NiMa,-NI-",
        "AudioUnit:Synths/aumu,SLPS,ksWV",
        "AudioUnit:Synths/aumu,syl1,LNDG",
        "AudioUnit:Synths/aumu,TnW2,Artu",
        "AudioUnit:Synths/aumu,rZM0,iZtp",
        "BaxterEQ",
        "blooo",
        "BlueARP",
        "BootEQmkII",
        "bucketpops",
        "BufferSynth2",
        "chiparp",
        "chipdrum",
        "chipwave",
        "Christortion",
        "Compressor",
        "Crosstalk2",
        "crushdmc",
        "Crystal",
        "csound64",
        "Cyanide2",
        "CycleShifter",
        "Cymatics Space Lite",
        "deloizer095",
        "DensitymkIII",
        "deputy",
        "dmiHammer",
        "epicVerb",
        "EQ"
        "evalua_x86",
        "FabFilter",
        "Facet64",
        "FathomCM",
        "fb3100",
        "fb3200",
        "fb3300",
        "fbdelay",
        "fbphaser",
        "fbvc",
        "FerricTDS",
        "FireBird",
        "flitchSplifter_1.0_demo",
        "FMMF",
        "Fragmental",
        "freqshifter",
        "ftplug",
        "FuncShaper",
        "fury800",
        "gator",
        "GMax",
        "grainstrain",
        "GSatMax",
        "GSpace",
        "Hard-Boiled Wonderland",
        "Harmonical",
        "HyperspaceCM",
        "iZotope BreakTweaker",
        "jstrav",
        "kern",
        "KickMaker",
        "kitchen_sync_2",
        "libfftw3-3",
        "libfftw3f-3",
        "libjsl",
        "Limiter",
        "Loopcloud Play",
        "LordScratch",
        "LoudMax64",
        "lua51",
        "machin",
        "Macomate_v1p2",
        "Manipulator32",
        "Marazmator",
        "Maximal 2 CM",
        "MIDIMod!1.1",
        "MjHarmonicPingOnly",
        "modulair",
        "modulairfx",
        "Modular V2 Efx",
        "Modular V2",
        "Modular V3",
        "monofury",
        "Mukoco_v0p61",
        "MutantKoto_v0p99",
        "MyFirstStepSequencer",
        "nabla",
        "NastyDLAmkII",
        "NastyVCS",
        "NiallsPVOCLib",
        "NonlinearSpace64",
        "Notomizer_v1.1_Win32",
        "oversampler",
        "Ozone",
        "Pan-Oh!-Rama(mono)",
        "Pan-Oh!-Rama(stereo)",
        "ParticleFountain",
        "pcspe",
        "pfilter",
        "Phazor(x32)",
        "Phonec_CM_x64",
        "Phonec_CM_x64.dll",
        "Phonec_CM_x64.vst",
        "Phonec_CM_x64.vst3",
        "Phonec_CM_x64.component",
        "PitchMonster",
        "POCAS_v0p9",
        "preFIX",
        "Purple Audio MC 77",
        "QuadraCom.x64",
        "qyooo",
        "ragnarok",
        "RaySpace",
        "RaySpace_Stereo",
        "RC-20 Retro Color",
        "Reaktor 6 FX",
        "Reaktor",
        "relofter",
        "RescueMK2",
        "RetroBand v1.5",
        "REX Shared Library",
        "s(M)exoscope",
        "s(M)exoscopeModular",
        "SaxLab 2",
        "SC AutoFilter",
        "Scale Player CM x64",
        "scrooo",
        "sequencair",
        "sfilter",
        "Shadow Hills Class A Mastering Comp",
        "SignalAnalyzer",
        "SLIFTY_1.01n",
        "SLIFTY_1.01nVSTI",
        "sloper",
        "SPAN",
        "SPL Vitalizer MK2-T",
        "splonki_1.0n",
        "stigma",
        "Stutter Edit 2",
        "SupaTrigga",
        "SurgeTide64",
        "SerumFX",
        "SerumFX_64",
        "Surge XT Effects",
        "SurgeEffectsBank",
        "Surge64",
        "SwarmSynth",
        "SXRATCH2",
        "SXRATCH2_VSTi",
        "Synth1 VST v112",
        "Synth1 VST v113beta3",
        "SynthMaster2",
        "SynthMaster2FX",
        "SynthMasterPlayer",
        "TAL-BassLine",
        "TAL-Dub-3",
        "Taurus",
        "TDR Feedback Compressor II Mono",
        "TempoSyncReverser-1.01",
        "TesslaPROmkII",
        "TesslaSE",
        "themodulator2",
        "ThrillseekerLA",
        "ThrillseekerVBL",
        "ThrillseekerXTC black",
        "ThrillseekerXTC blue",
        "Ton-Geraet I_Win32",
        "Transient",
        "tricent",
        "truc2_1",
        "truc2_1_mini",
        "UAD",
        "UtsboxSF2Player",
        "Valhalla",
        "Vienna Ensemble Pro",
        "Vienna Ensemble",
        "Vienna Instruments Pro",
        "Vienna Instruments x64",
        "Vienna Instruments",
        "Vienna Synchron Player Surround",
        "Vienna Synchron Player",
        "Voltage Modular FX",
        "Voltage Modular",
        "WatKat",
        "WaveShell",
        "whispair",
        "Wolfram",
        "AudioUnit:Generators/augn",
        "AudioUnit:Mixers/aumx",
        "AudioUnit:Panners/aupn",
        "AudioUnit:MidiEffects/aumi",
        "Fluid Chords MFX",
        "AudioUnit:Synths/aumu,FlRe,PIiN",
        "AudioUnit:Synths/aumu,FlA2,PIiN",
        "AudioUnit:Synths/aumu,FChd,PIiN",
        "Fluid Pitch",
        "Fluid Chords",
        "Fluid Articulator",
        "Fluid Repeater",
        "Groove Shaper",
        "Rhythm Box",
        "Eternal Arps",
        "RX",
        "Melodyne",
        "Maag",
        "Cthulu",
        "EON-Arp",
        "Pre V76",
        "Pre 1973",
        "Pre TridA",
        "Phrasebox",
        "PhoenixVerb",
        "PS-20 FX",
        "Rev INTENSITY",
        "Rev PLATE-140",
        "Rev SPRING-636",
        "RX 10 Monitor",
        "SmartStudioDemo",
        "Surge XT Effects"
        "spiff",
        "soothe",
        "Cataract",
        "Freak",
        "MagicDice",
        "MagicSwitch",
        "Bite",
        "Dirt",
        "Crystallizer",
        "Decapitator",
        "Devil-Loc",
        "EchoBoy",
        "EffectRack",
        "FilterFreak",
        "LittleAlterBoy",
        "LittleMicroShift",
        "LittlePlate",
        "LittlePrimalTap",
        "LittleRadiator",
        "MicroShift",
        "PanMan",
        "PhaseMistress",
        "PrimalTap",
        "Radiator",
        "SieQ",
        "Tremolator"};

#if JUCE_MAC
    AudioUnitPluginFormat aupluginformat;
#endif

    struct Copy
    {
        EA::Vector<String> knownVST3VSTPlugins;
        std::unordered_multimap<String, String> knownAUPlugins;
    } workingCopy;
};
