/*
  ==============================================================================

    SoundPresetSelComp.h
    Created: 3 May 2023 4:15:57pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Processor/SubProcessors/HostManager.h"
#include "../../Preset/SoundPreset.h"
#include "../../Preset/SoundPresetBackendManager.h"
#include "../../Preset/SoundPresetTree.h"
#include "../../Shared/CommonGUIState.h"

//==============================================================================
class OpenHostWindowSwitch : public Component
{
public:
    explicit OpenHostWindowSwitch(EA::CallbackFunc normalOpenToUse, EA::CallbackFunc stayOpenToUse, Point<int>& savedPluginWindowPosToUse, CommonGUIState& cgsToUse, int idxToUse);
    void mouseDown(const MouseEvent&) override;
    void paint(Graphics&) override;

    EA::CallbackFunc closeWhenFREditorCloses;
    EA::CallbackFunc stayOpenWhenFREditorCloses;
    Point<int>& savedPluginWindowPos;
    CommonGUIState& cgs;
    int idx;
    
    Path hostWindowButton = Drawable::parseSVGPath(EASY_OBFUS("M5.49751 8.3701H10.1174C10.3639 8.37208 10.6084 8.32524 10.8367 8.23228C11.065 8.13931 11.2726 8.00207 11.4476 7.82846C11.6226 7.65486 11.7615 7.44832 11.8563 7.22077C11.9511 6.99321 11.9999 6.74915 11.9999 6.50264V1.88275C12.0029 1.6347 11.9563 1.38856 11.8627 1.15881C11.7692 0.929051 11.6306 0.720329 11.4552 0.544922C11.2798 0.369514 11.0711 0.230967 10.8413 0.137434C10.6116 0.0439003 10.3654 -0.00272878 10.1174 0.000290362H5.49751C5.00223 0.000290362 4.52723 0.19704 4.17702 0.547256C3.8268 0.897472 3.63005 1.37247 3.63005 1.86775V6.48764C3.62907 6.73386 3.67659 6.97787 3.7699 7.20573C3.86322 7.43359 4.0005 7.64083 4.17391 7.81564C4.34732 7.99044 4.55346 8.12938 4.78056 8.22451C5.00767 8.31964 5.25129 8.36911 5.49751 8.3701ZM10.1174 1.14026C10.3163 1.14026 10.5071 1.21928 10.6477 1.35993C10.7884 1.50058 10.8674 1.69134 10.8674 1.89025V6.51014C10.8674 6.70905 10.7884 6.89981 10.6477 7.04046C10.5071 7.18111 10.3163 7.26012 10.1174 7.26012H5.49751C5.2986 7.26012 5.10784 7.18111 4.96719 7.04046C4.82654 6.89981 4.74753 6.70905 4.74753 6.51014V1.88275C4.74753 1.68384 4.82654 1.49308 4.96719 1.35243C5.10784 1.21178 5.2986 1.13276 5.49751 1.13276L10.1174 1.14026Z M1.88277 11.9995H6.50266C6.99794 11.9995 7.47294 11.8028 7.82315 11.4526C8.17337 11.1024 8.37012 10.6274 8.37012 10.1321V5.49719C8.36814 5.00251 8.17076 4.52867 7.82097 4.17888C7.47118 3.82909 6.99733 3.6317 6.50266 3.62973H1.88277C1.63627 3.62775 1.39182 3.67459 1.16351 3.76755C0.93521 3.86051 0.727568 3.99776 0.552567 4.17136C0.377565 4.34497 0.238667 4.55151 0.143882 4.77906C0.0490971 5.00661 0.000301361 5.25068 0.00030899 5.49719V10.1171C-0.00271034 10.3651 0.0439186 10.6113 0.137452 10.841C0.230985 11.0708 0.369533 11.2795 0.54494 11.4549C0.720346 11.6303 0.92907 11.7689 1.15882 11.8624C1.38858 11.9559 1.63472 12.0026 1.88277 11.9995ZM6.50266 4.7697C6.70157 4.7697 6.89233 4.84872 7.03298 4.98937C7.17363 5.13002 7.25264 5.32078 7.25264 5.51969V10.1396C7.25264 10.3385 7.17363 10.5292 7.03298 10.6699C6.89233 10.8105 6.70157 10.8896 6.50266 10.8896H1.88277C1.68386 10.8896 1.4931 10.8105 1.35245 10.6699C1.2118 10.5292 1.13278 10.3385 1.13278 10.1396V5.49719C1.13278 5.29828 1.2118 5.10752 1.35245 4.96687C1.4931 4.82622 1.68386 4.7472 1.88277 4.7472L6.50266 4.7697Z"));
    
    constexpr static float figmaWidth = 186.f;
    constexpr static float figmaHeight = 54.f;
};

//==============================================================================

class SoundMenu : public juce::ComboBox
{
public:
    explicit SoundMenu(const EA::CallbackFunc& onChangeToUse, CommonGUIState& cgsToUse, int idxToUse, int& numSamplerItemsToUse);
    ~SoundMenu() override;

    void mouseDown(const MouseEvent&) override;
    void setScreenText(const juce::String& newText);
    void paint(Graphics&) override;
    
    void setNext();
    void setPrev();
    void callAction(int);

    constexpr static float figmaWidth = 120.f;
    constexpr static float figmaHeight = 24.f;
    
    String name;
    
    CommonGUIState& cgs;
    int idx;
    int& numSamplerItems;
    Path leftArrow = Drawable::parseSVGPath("M0.646329 3.85416C0.552593 3.7604 0.499935 3.63324 0.499935 3.50066C0.499935 3.36808 0.552593 3.24092 0.646329 3.14716L3.47483 0.31866C3.52095 0.270905 3.57612 0.232814 3.63713 0.206609C3.69813 0.180405 3.76374 0.166611 3.83013 0.166035C3.89652 0.165458 3.96236 0.178109 4.02381 0.203249C4.08525 0.228389 4.14108 0.265516 4.18803 0.312462C4.23497 0.359409 4.2721 0.415235 4.29724 0.476683C4.32238 0.538131 4.33503 0.603971 4.33445 0.67036C4.33388 0.73675 4.32008 0.80236 4.29388 0.863362C4.26767 0.924364 4.22958 0.979536 4.18183 1.02566L1.70683 3.50066L4.18183 5.97566C4.27291 6.06996 4.3233 6.19626 4.32217 6.32736C4.32103 6.45846 4.26844 6.58387 4.17574 6.67657C4.08303 6.76927 3.95763 6.82186 3.82653 6.823C3.69543 6.82414 3.56913 6.77374 3.47483 6.68266L0.646329 3.85416Z");
    Path rightArrow = Drawable::parseSVGPath("M4.35367 3.85416C4.44741 3.7604 4.50006 3.63324 4.50006 3.50066C4.50006 3.36808 4.44741 3.24092 4.35367 3.14716L1.52517 0.31866C1.47905 0.270905 1.42388 0.232814 1.36287 0.206609C1.30187 0.180405 1.23626 0.166611 1.16987 0.166035C1.10348 0.165458 1.03764 0.178109 0.976195 0.203249C0.914746 0.228389 0.85892 0.265516 0.811974 0.312462C0.765028 0.359409 0.727901 0.415235 0.702761 0.476683C0.67762 0.538131 0.664969 0.603971 0.665546 0.67036C0.666123 0.73675 0.679916 0.80236 0.706121 0.863362C0.732325 0.924364 0.770416 0.979536 0.818171 1.02566L3.29317 3.50066L0.818171 5.97566C0.727092 6.06996 0.676695 6.19626 0.677834 6.32736C0.678974 6.45846 0.731558 6.58387 0.824262 6.67657C0.916966 6.76927 1.04237 6.82186 1.17347 6.823C1.30457 6.82414 1.43087 6.77374 1.52517 6.68266L4.35367 3.85416Z");
};

//==============================================================================

class SoundPresetSelComp : public Component
{
public:
    explicit SoundPresetSelComp(CommonGUIState& cgsToUse, size_t numIdxToUse, PI::dsp::Sampler& sampler);

    void paint(juce::Graphics&) override;
    void resized() override;
    constexpr static float figmaWidth = 120.f;
    constexpr static float figmaHeight = 24.f;

    void lookAndFeelChanged() override;
    void refreshStateChanged();
    void mouseDown(const MouseEvent& e) override;

    void addPlugin();
    void showHideHostedPluginEditor(size_t idx, bool shouldEditorStayOpen);
    
    HostManager::ForwardingEditorProperties& getProps() { return props; }
    HostManager& getHostManager() { return hostManager; }

private:
    // sets currentSelectedID
    void updateSelectedID();
    
    void copyFromMenuMapAndUpdateIdx(MenuMap& menuFrom, juce::PopupMenu& menuTo);
    
    void populateMenu(SoundPresetTree& soundPresetTreeToUse);
    void updateBoxName();
    void populateSamplerMenu();
    void onChange();
    int getIdFromPreset();

    bool hasBackgroundRefreshCompleted();
    void treeRefreshCompleted();

    CommonGUIState& cgs;
    SoundPresetBackendManager& refresher;
    size_t numIdx;
    PI::SoundSelComboBoxLnF soundSelComboBoxLnF;

    HostManager& hostManager;
    SoundPreset& soundPreset;
    HostManager::ForwardingEditorProperties& props;
    PI::dsp::Sampler& sampler;
    int numSamplerItems = 0;

    SoundMenu soundMenu;
    PopupMenu samplerMenu;

    int currentSelectedID = -5;
    bool skipOnchange{ false };

    EA::IntListener soundPresetListener;
    EA::Events::Listener refreshStateListener;
    EA::ValueListener<int> updateHostName;
    File kitToLoad;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SoundPresetSelComp)
};
