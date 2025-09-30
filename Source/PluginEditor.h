#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "GUI/Backgrounds/PluginLnF.h"
#include "GUI/WindowComponents/MainWindow.h"
#include "UserManagement/Windows/BeatportWindow.h"

#if !JucePlugin_IsMidiEffect
    #include "GUI/WindowComponents/LoadingScreen.h"
#endif

//=================================================================================
class EternalArpsEditor : public juce::AudioProcessorEditor
{
public:
    EternalArpsEditor(Processor&);
    ~EternalArpsEditor() override;
    
    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    void focusGained (FocusChangeType cause) override;
    void parentHierarchyChanged() override;

    constexpr static float figmaWidth = 1000.f;
    constexpr static float figmaHeight = 756.f;

    float globalFontSize = 14.f / figmaWidth;

private:
    //Window Selection
    void createRegistrationWindow();
    void createMainWindow();
    void createBeatPortWindow(BeatPortAuthStatus status);
    void createTrialExpiredWindowForCrackedUsers();
    void showUpdateAvailableModalBox();

    //Others
    bool initWindow();
    void showPluginActivationCount(AuthorizationOutput output);
    
    void themeChanged();
    void reSetSize(int width, int height);

    Processor& audioProcessor;
    CommonGUIState& cgs;
    Registration& reg;
    PI::PluginLnF pluginLnF;
    
#if !JucePlugin_IsMidiEffect
    EA::OwningPointer<LoadingScreen> loadingScreen;
    void setupLoadingScreen();
    EA::AtomicListener<bool> pluginLoadListener;
#endif

    int numOfEditorsOpen;
    EA::OwningPointer<Component> mainWindow;
    
    EA::ValueListener<int> skinChangeListener;
    EA::ValueListener<int> resizeListener;
    EA::AtomicListener<bool> expiryListener;
    EA::ValueListener<bool> latestUpdateListener;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EternalArpsEditor)
};
