/*
  ==============================================================================

    MainWindow.h
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "PluginWindow.h"
#include "CreditsWindow.h"
#include "../../PluginProcessor.h"
//==============================================================================
/*
*/

class MainWindow : public juce::Component
{
public:
    MainWindow(Processor& p, CommonGUIState& cgsToUse, std::function<void()> logOutFuncToUse);

    void resized() override;
    void createPluginWindow();
    void createCreditsWindow();
    
    void visibilityChanged() override;
    int backgroundCheck();
    int backgroundCheck2();
    int backgroundCheck3();

    bool shouldCheckIfMachineIsDeactivated = false;
    Random random;
    
    constexpr static float figmaWidth = 1000.f;
    constexpr static float figmaHeight = 756.f;

    Processor& processor;
    CommonGUIState& cgs;
private:
    EA::OwningPointer<Component> window;
    int resizeUgly = -1;
    bool lnfChange = false;
    std::function<void()> logOutFunc;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainWindow)
};
