#include "WindowManager.h"

RegistrationWindowManager::RegistrationWindowManager(CommonGUIState& cgsToUse, Registration& regToUse, EA::CallbackFunc createPluginWindowToUse, WindowToLoad windowToLoad)
    : cgs(cgsToUse)
    , regInfo(regToUse)
    , createPluginWindow(std::move(createPluginWindowToUse))
{
    setName(EASY_OBFUS("RegistrationWindowManager"));
    
    if(windowToLoad == WindowToLoad::Login)
        loadLoginWindow();
    
    else if(windowToLoad == WindowToLoad::TrialExpiredForCracked)
        loadTrialExpiredWindow(true);
}

void RegistrationWindowManager::resized()
{
    if (window != nullptr)
        window->setBounds(getLocalBounds());
}

void RegistrationWindowManager::loadLoginWindow()
{
    cgs.window = 0;
    window.reset(new LoginWindow(cgs, regInfo, [&] { loadTrialExpiredWindow(false); }, [&] {createPluginWindow();}));
    addAndMakeVisible(*window);
    resized();
}

void RegistrationWindowManager::loadTrialExpiredWindow(bool isForCrackedUsers)
{
    window.reset(new TrialExpiredWindow(cgs, [&] { loadLoginWindow(); }, isForCrackedUsers));
    addAndMakeVisible(*window);
    resized();
}
