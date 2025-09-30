/*
  ==============================================================================

    PluginWindow.h
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../UserManagement/Security/Registration.h"
#include "../../Shared/CommonGUIState.h"
#include "SettingsWindow.h"
#include "BypassButton.h"
#include "../Backgrounds/PluginLnF.h"
#include "PoCWindow.h"
#include "FavouritesWindow.h"
#include "ArpsWindow.h"
#include "ArpsHeader.h"
#include "Footer.h"

#if !JucePlugin_IsMidiEffect
    #include "SoundWindow.h"
    #include "../WindowComponents/SoundPresetSelComp.h"
#endif

//==============================================================================

class PluginWindow : public juce::Component, public juce::DragAndDropContainer
{
public:
    PluginWindow(CommonGUIState& cgsToUse, Registration& infoToUse, std::function<void()> creditsCallback);

    void resized() override;
    void chooseMainWindow();
    void lookAndFeelChanged() override;
    void createFooter();

    constexpr static float figmaWidth = 1000.f;
    constexpr static float figmaHeight = 756.f;
    
private:
    Registration& reg;
    CommonGUIState& cgs;
    ArpsHeader arpsHeader;

    PI::InstantImage background;
    PluginPresetSelComp pluginPresetSelComp;
    EA::OwningPointer<Component> mainWindow;
    
#if !JucePlugin_IsMidiEffect
    ComboPresetSel comboPresetSel;
    SoundPresetSelComp soundPresetSelComp1, soundPresetSelComp2;
    EA::ValueListener<int> hostChangeListener;
    void setParams();
#endif

    EA::OwningPointer<Component> footer;
    
    void updateHistoryForUndoRedo();
    std::function<void()> creditsCallback;
    
    void setBackground();
    
    //LISTENERS
    EA::ValueListener<int> skinChangeListener;
    EA::ValueListener<int> windowListener;
    EA::ValueListener<int> historyListener;
    EA::ValueListener<int> undoRedoListener;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginWindow)
};
