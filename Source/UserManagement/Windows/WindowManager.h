#pragma once

#include <juce_core/juce_core.h>
#include <ea_data_structures/ea_data_structures.h>
#include "LoginWindow.h"
#include "TrialExpiredWindow.h"
#include "../Security/Registration.h"
using namespace juce;

enum WindowToLoad
{
    Login,
    TrialExpiredForCracked
};

class RegistrationWindowManager : public Component
{
public:
    explicit RegistrationWindowManager(CommonGUIState& cgsToUse, Registration& regToUse, EA::CallbackFunc createPluginWindowToUse, WindowToLoad windowToLoadToUse);

    void loadTrialExpiredWindow(bool isForCrackedUsers);
    void loadLoginWindow();

private:
    void resized() override;

    EA::OwningPointer<Component> window;
    CommonGUIState& cgs;
    Registration& regInfo;
    EA::CallbackFunc createPluginWindow;
};
