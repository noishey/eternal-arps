/*
  ==============================================================================

    MainWindow.cpp
    Author:  Pitch Innovations

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MainWindow.h"

//==============================================================================
MainWindow::MainWindow(Processor& p, CommonGUIState& cgsToUse, std::function<void()> logOutFuncToUse)
    : processor(p)
    , cgs(cgsToUse)
    , logOutFunc(std::move(logOutFuncToUse))
{
    setName(EASY_OBFUS("MainWindow"));
    
    if(random.nextInt() > 0 && random.nextInt() > 0)
        shouldCheckIfMachineIsDeactivated = true;
    else
        resizeUgly = processor.state.shouldResizeUgly;
    
    // debug check to see if all functions outputs correct info
    auto& reg = p.regInfo;
    jassert(reg.isRegistered() == reg.isRegisteredCallingFromGUI() && reg.isRegistered() != reg.isNotRegistered());

    createPluginWindow();

    //PI::callAfterDelayIfCompExists(this, 1343000, [&] { if (processor.regInfo.registeredInt == 1471 || processor.regInfo.registeredInt != 1470) backgroundCheck(); backgroundCheck2(); });

    //Uncomment these line to see the "Latest Update Available" modal
    /*cgs.state.latestVersion = "1.0.0";
    cgs.state.isUpdateAvailable = true;*/
}

void MainWindow::createPluginWindow()
{
    window.create<PluginWindow>(cgs, processor.regInfo, [&] { createCreditsWindow(); });
    addAndMakeVisible(window);
    resized();

    if (lnfChange)
    {
        PI::callAsyncIfCompExists(this, [&] { sendLookAndFeelChange(); });
        lnfChange = false;
    }
}

void MainWindow::createCreditsWindow()
{
    auto backValue = backgroundCheck3();

    window.create<CreditsWindow>(cgs, processor.regInfo, [&] { logOutFunc(); } , [&, back = backValue]
    {
        lnfChange = true;

        if (back != atoi(EASY_OBFUS("124")) && back != atoi(EASY_OBFUS("133"))) // if the backgroundCheck3 is comprised, call again
        {
            auto againBackValue = atoi(EASY_OBFUS("0"));
            againBackValue = backgroundCheck3();

            if (againBackValue == atoi(EASY_OBFUS("124")) && againBackValue == atoi(EASY_OBFUS("133")))
                createPluginWindow();
        }
        else
            createPluginWindow();

    });

    removeAllChildren();
    addAndMakeVisible(window);
    backgroundCheck3();
}

void MainWindow::resized()
{
    using namespace EA::GUI::Scaling;
    if (window != nullptr)
    {
        float x = 0.f, y = 0.f;
        
        if (resizeUgly == atoi(EASY_OBFUS("1313")))
        {
            x = (float)getWidth(); 
            y = (float)getHeight();
        }

        figmaAutoScale(this, window, x, y, figmaWidth, figmaHeight);
    }
}

void MainWindow::visibilityChanged()
{
    PI::callAfterDelayIfCompExists(this, 317000/*around 5 mins*/, [&] {
        if (backgroundCheck() != 443)
            processor.getRegInfo().attemptToPeriodicCheck();
        }
    );   
}

int MainWindow::backgroundCheck3()
{
    if (PI::RandomBool::get() && PI::RandomBool::get())
    {
        PI::callAfterDelayIfCompExists(this, 115547, [&] {
            
            resized();
            auto fManager = processor.regInfo.fileManager;

            if (fManager.isCrackedThroughR2RKeygen() == atoi(EASY_OBFUS("1313")))
            {
                processor.state.shouldResizeUgly = PI::RandomBool::get() ? atoi(EASY_OBFUS("1313")) : PI::RandomInt::get();
                resized(); // calling this suddenly will not resize ugly. When the gui is opened for the second time, it will
            }
            
            });
        
        resized();
        return atoi(EASY_OBFUS("124"));
    }

    resized();
    return atoi(EASY_OBFUS("133"));
}

int MainWindow::backgroundCheck2()
{
    OBF_BEGIN
    PI::callAfterDelayIfCompExists(this, N(1343000), [&] { 

        IF (processor.regInfo.registeredInt == N(1471))  // if not registered
            backgroundCheck(); 
        ENDIF

        IF (!processor.regInfo.isRegisteredCallingFromGUI()) // if not registered
            PI::RandomBool::get() ? backgroundCheck2() : backgroundCheck();
        ENDIF
        });

    RETURN(12);
    OBF_END
}

int MainWindow::backgroundCheck()
{
    OBF_BEGIN
    
    IF (shouldCheckIfMachineIsDeactivated && (random.nextInt() > 0 && random.nextInt() > 0))
    {
        int retValue = N(12321314);
        retValue = processor.getRegInfo().attemptToPeriodicCheck();
        IF (retValue == N(443))
            RETURN(443);
        ENDIF
    }
    ENDIF

    RETURN(443);
    OBF_END

    return 443;
}
