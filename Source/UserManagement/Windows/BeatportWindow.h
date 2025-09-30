/*
  ==============================================================================

    BeatportWindow.h
    Created: 4 Nov 2024 11:32:24am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "../Security/Registration.h"


class BeatportWindow : public Component
{
public:
    explicit BeatportWindow(CommonGUIState& cgsToUse, BeatPortAuthStatus status, EA::CallbackFunc createPluginWindowToUse, bool isInit)
        : cgs(cgsToUse)
        , textColor((cgs.skinIdx == 1) ? Colour(40, 75, 103) : ((cgs.skinIdx == 2) ? Colour(198, 209, 255) : Colour(146, 64, 26)))
        , createPluginWindowCb(createPluginWindowToUse)
        , isGUIopeningForTheFirstTime(isInit)
        , line1("", 0.7f, Justification::centred, textColor, Custom::Fonts::satoshiRegular())
        , line2("", 0.5f, Justification::centred, textColor, Custom::Fonts::satoshiRegular())
        , line3("", 0.5f, Justification::centred, textColor, Custom::Fonts::satoshiRegular())
        , line4("", 0.5f, Justification::centred, textColor, Custom::Fonts::satoshiRegular())
    {
        if (cgs.skinIdx == 1)
            background.updateImage(EASY_OBFUS("MainFrame01.png"));

        setHelpText(EASY_OBFUS(" "));
        EA::GUI::Utils::addAndMakeVisible(this, background, line1, line2, line3, line4);

        switch (status) {
        case BeatPortAuthStatus::FailureManagerAppNotFound:   setTextForLines(EASY_OBFUS("BeatPort"), EASY_OBFUS("Please make sure that Beatport Access is running."),
            EASY_OBFUS("This plugin has been frozen. It will use the settings that were set prior to being frozen."),
            EASY_OBFUS("Any changes will not be saved. Please open Beatport Access to check the status of your license."));   break;
        case BeatPortAuthStatus::FailureNotLoggedIn:          setTextForLines(EASY_OBFUS("BeatPort"), EASY_OBFUS("Please sign in to Beatport Access to enable your license."),
            EASY_OBFUS("This plugin has been frozen. It will use the settings that were set prior to being frozen."),
            EASY_OBFUS("Any changes will not be saved. Please open Beatport Access to check the status of your license."));      break;
        case BeatPortAuthStatus::FailureNoActiveLicense:      setTextForLines(EASY_OBFUS("BeatPort"), EASY_OBFUS("No active license in Beatport Access."),
            EASY_OBFUS("This plugin has been frozen. It will use the settings that were set prior to being frozen."),
            EASY_OBFUS("Any changes will not be saved. Please open Beatport Access to check the status of your license."));      break;
        case BeatPortAuthStatus::FailureCheckManagerApp:      setTextForLines(EASY_OBFUS("BeatPort"), EASY_OBFUS("FailureCheckManagerApp"));     break;
        case BeatPortAuthStatus::FailureDeveloperError:       setTextForLines(EASY_OBFUS("BeatPort"), EASY_OBFUS("FailureDeveloperError"));      break;
        case BeatPortAuthStatus::FailureOtherError:           setTextForLines(EASY_OBFUS("BeatPort"), EASY_OBFUS("FailureOtherError"));      break;
        case BeatPortAuthStatus::FailureToFindPayload:        setTextForLines(EASY_OBFUS("BeatPort"), EASY_OBFUS("FailureToFindPayload"));      break;
        case BeatPortAuthStatus::FailureVerifyClientSide:     setTextForLines(EASY_OBFUS("BeatPort"), EASY_OBFUS("FailureVerifyClientSide"));      break;
        case BeatPortAuthStatus::Success:                     setTextForLines(EASY_OBFUS("BeatPort"), EASY_OBFUS("Fully registered through Beatport Access.")); createPluginWindow(); break;
        default:                                              setTextForLines(EASY_OBFUS("default"));                                       break;
        }
    }

    float constexpr static thisCompWidth = 989;
    float constexpr static thisCompHeight = 390;

private:
    CommonGUIState& cgs;

    Colour textColor;
    EA::CallbackFunc createPluginWindowCb;
    bool isGUIopeningForTheFirstTime;

    void createPluginWindow()
    {
        if (isGUIopeningForTheFirstTime)
        {
            PI::callAfterDelayIfCompExists(this, 1500, [&] { createPluginWindowCb(); });
        }
        else
        {
            PI::callAsyncIfCompExists(this, [&] { createPluginWindowCb(); });
        }
    }

    void resized() override
    {
        background.setBounds(getLocalBounds());

        using namespace EA::GUI::Scaling;

        scale(line1, { 24 / thisCompWidth, 146 / thisCompHeight, 942 / thisCompWidth, 30 / thisCompHeight });
        scale(line2, { 24 / thisCompWidth, 176 / thisCompHeight, 942 / thisCompWidth, 30 / thisCompHeight });
        scale(line3, { 24 / thisCompWidth, 206 / thisCompHeight, 942 / thisCompWidth, 30 / thisCompHeight });
        scale(line4, { 24 / thisCompWidth, 236 / thisCompHeight, 942 / thisCompWidth, 30 / thisCompHeight });
    }

    void setTextForLines(String l1 = "", String l2 = "", String l3 = "", String l4 = "")
    {
        line1.setText(l1);
        line2.setText(l2);
        line3.setText(l3);
        line4.setText(l4);

        resized();
    }

    PI::InstantImage background;

    PI::LockedLabel line1;
    PI::LockedLabel line2;
    PI::LockedLabel line3;
    PI::LockedLabel line4;
};