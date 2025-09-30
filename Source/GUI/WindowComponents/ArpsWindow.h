/*
  ==============================================================================

    ArpsWindow.h
    Created: 8 Oct 2024 4:16:16pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

#include "BypassButton.h"
#include "../../ArpComps/Visualizer.h"
#include "../../Preset/PluginPresetSelComp.h"
#include "../Components/NoteOutputSettings.h"
#include "../Components/ArpSettings.h"
#include "../Components/InputsModeSelector.h"
#include "../Components/SingleInputsCard.h"
#include "../Components/MultiNoteInputsTab.h"
#include "../Components/LiveInputsCard.h"
#include "../Components/PlayModeSwitch.h"
#include "../Components/OutputFilterKeyboard.h"
#include "MidiLearn.h"
#include "ModWheel.h"

#if !JucePlugin_IsMidiEffect
    #include "SoundLock.h"
#endif

//==============================================================================
/*
*/
class ArpsWindow  : public juce::Component
{
public:
    ArpsWindow(CommonGUIState& cgsToUse, PluginPresetSelComp& ppscToUse);
    ~ArpsWindow() override;
    
    void paint (juce::Graphics&) override;
    void resized() override;
    void reorgComps();
    void setAlphaBasedOnBypass();
    void mouseEnter(const MouseEvent& m) override;
    void mouseDown(const MouseEvent& m) override;
    void outputKeyboardVisible();
    void showHideMidiLearn();
    void showHideModWheel();

    void showFriendlyMessage();

    constexpr static float figmaWidth = 988.f;
    constexpr static float figmaHeight = 579.f;

private:
    CommonGUIState& cgs;

    BypassButton bypassButton;
    Visualizer visualizer;
    PluginPresetSelComp& pluginPresetSelComp;

    InputsModeSelector inputsModeSelector;

    SingleInputsCard singleInputsCard;
    MultiNoteInputsTab multiInputsTab;
    LiveInputsCard liveInputsCard;

    NoteOutputSettings noteOutputSettings;
    ArpSettings arpSettings;
    
    EA::OwningPointer<OutputFilterKeyboard> outputFilterKeyboard;
    
    PlayModeSwitch playmodeSwitch;
    MidiLearn midiLearn;
    ModWheel modWheel;
    
#if !JucePlugin_IsMidiEffect
    SoundLock soundLock;
#endif
    
    bool isChordHover, isSeqHover, isLiveHover = false;

    EA::ValueListener<int> inputsModeListener;
    EA::ValueListener<int> friendlyMessageListener;
    EA::ValueListener<bool> outputKeyboardListener;
    EA::Audio::ParamListener bypassListener;
    EA::AtomicListener<int> midiLearnListener;

    Path dividerIcon = Drawable::parseSVGPath(EASY_OBFUS("M0.5 2.71493L9.78471 -0.000362813L12.5 3L15.2153 -0.000362813L24.5 2.71493L15.2153 5.43022L12.5 12.5L9.78471 5.43022L0.5 2.71493Z"));
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ArpsWindow)
};
