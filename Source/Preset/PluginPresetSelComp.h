#pragma once
#include "JuceHeader.h"
#include <ea_presets/Preset/PresetManager.h>
#include <ea_presets/Preset/PresetTree.h>
#include <juce_events/juce_events.h>
#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include "../Shared/CommonGUIState.h"
#include "PresetMenu.h"
#include "../GUI/Backgrounds/PluginLnF.h"

/* *********************************************************************

PLUGIN PRESET BACKGROUND REFRESHING CONTROL FLOW OVERVIEW:

mainThread: startPresetRefresh() -> startThread() -> cPresetBackgroundThread: run() -> refreshes the background cPresetTree -> sets finised flag -> triggerAsyncUpdate() -> stopThread()

mainThread: handleAsyncUpdate() -> switch trees -> sets updated flag -> populate menu

*/

class PluginPresetSelComp : public Component,
                                 public AsyncUpdater,
                                 public Thread
{
public:
    explicit PluginPresetSelComp(CommonGUIState&);
    ~PluginPresetSelComp() override;

    void handleAsyncUpdate() override;
    void lookAndFeelChanged() override;
    void run() override;
    bool refreshingShouldStop();
    void resized() override;    
    void mouseDown(const MouseEvent& e) override;
    void paint(Graphics& g) override;

    float static constexpr figmaWidth = 275.f;
    float static constexpr figmaHeight = 36.f;

    void savePresetFromFavTab();
private:
    CommonGUIState& cgs;
    PI::ArrowedComboBoxLnF lnf;

    void updateSelectedID();
    void populateMenu(EAPresetTree& cPresetTree);
    void updateBoxName();
    void populateRightClickMenu();
    void onChange();

    void openUserPresetsFolder();
    void openFactoryPresetsFolder();
    void savePreset();
    void savePresetAs();
    void initPreset();
    void loadPreset();

    void checkUserDirectory();
    File getPresetFileInUserFolder();
    void importPresetToPresetFolder();

    bool hasBackgroundRefreshCompleted();
    void treeRefreshCompleted();
    void startPresetRefresh();
    EAPresetTree& getPresetTree(bool forBackgroundRefresh = false);
    
    void setMenuID();
    
    EternalArpsPreset& eaPreset;

    EAPresetTree& eaPresetTreeA;
    EAPresetTree& eaPresetTreeB;
    std::atomic<TreeState>& eaPresetRefreshState;
    std::atomic<bool>& guiShouldUseTreeA;

    PresetMenu leftClickMenu;
    PopupMenu rightClickMenu;
    PI::CallbackSwitch leftArrow;
    PI::CallbackSwitch rightArrow;
    
    int rightClickMenuSize;
    int currentSelectedID = -5;

    bool skipOnchange {false};

    File const userDir = eaPreset.getPresetsDirs()["User"];
    File const factoryDir = eaPreset.getPresetsDirs()["Factory"];    
    
    Path hamburgerIcon = Drawable::parseSVGPath("M1 11H15M1 6H15M1 1H15");

    Path leftArrowIcon = Drawable::parseSVGPath("M0.220225 5.53124C0.079622 5.39059 0.000635624 5.19986 0.000635624 5.00099C0.000635624 4.80212 0.079622 4.61139 0.220225 4.47074L4.46298 0.22799C4.53216 0.156357 4.61492 0.0992203 4.70642 0.0599136C4.79792 0.0206068 4.89634 -8.2883e-05 4.99592 -0.000948245C5.09551 -0.00181361 5.19427 0.0171629 5.28644 0.0548735C5.37861 0.0925842 5.46235 0.148274 5.53277 0.218694C5.60319 0.289113 5.65888 0.372852 5.69659 0.465024C5.7343 0.557196 5.75328 0.655956 5.75241 0.755541C5.75155 0.855125 5.73086 0.95354 5.69155 1.04504C5.65224 1.13655 5.59511 1.2193 5.52348 1.28849L1.81098 5.00099L5.52348 8.71349C5.66009 8.85494 5.73569 9.04439 5.73398 9.24104C5.73227 9.43769 5.6534 9.6258 5.51434 9.76485C5.37528 9.90391 5.18717 9.98279 4.99053 9.9845C4.79388 9.9862 4.60443 9.91061 4.46298 9.77399L0.220225 5.53124Z");

    Path rightArrowIcon = Drawable::parseSVGPath("M5.77977 5.53124C5.92038 5.39059 5.99936 5.19986 5.99936 5.00099C5.99936 4.80212 5.92038 4.61139 5.77977 4.47074L1.53702 0.22799C1.46784 0.156357 1.38508 0.0992203 1.29358 0.0599136C1.20208 0.0206068 1.10366 -8.2883e-05 1.00408 -0.000948245C0.904491 -0.00181361 0.805732 0.0171629 0.71356 0.0548735C0.621387 0.0925842 0.537648 0.148274 0.467228 0.218694C0.396809 0.289113 0.341119 0.372852 0.303408 0.465024C0.265698 0.557196 0.246722 0.655956 0.247587 0.755541C0.248452 0.855125 0.269142 0.95354 0.308449 1.04504C0.347755 1.13655 0.404892 1.2193 0.476525 1.28849L4.18902 5.00099L0.476525 8.71349C0.339906 8.85494 0.26431 9.04439 0.266019 9.24104C0.267728 9.43769 0.346604 9.6258 0.48566 9.76485C0.624717 9.90391 0.812826 9.98279 1.00947 9.9845C1.20612 9.9862 1.39557 9.91061 1.53702 9.77399L5.77977 5.53124Z");
    
    String boxName = "";

    //Listeners
    EA::IntListener eaPresetListener;
    EA::ValueListener<int> favTabListener;
    EA::ValueListener<int> savePresetListener;
};
