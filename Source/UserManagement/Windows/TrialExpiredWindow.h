#pragma once

#include "JuceHeader.h"
#include <juce_core/juce_core.h>
#include <ea_data_structures/ea_data_structures.h>
#include "../Security/FileManager.h"
#include "../../Shared/CommonGUIState.h"
#include "CustomButton.h"
    
struct TrialLink : public Component
{
    TrialLink();

    void resized() override;

    PI::CustomisedLabel first;
    PI::HyperlinkLabel link;
    PI::CustomisedLabel last;
};

class TrialExpiredWindow : public Component
{
public:
    explicit TrialExpiredWindow(CommonGUIState& cgsToUse, EA::CallbackFunc createSignInWindowToUse, bool isCrackedToUse);

    void paintOverChildren(Graphics& g) override;
    void resized() override;
    float constexpr static thisCompWidth = 988;
    float constexpr static thisCompHeight = 744;

private:
    CommonGUIState& cgs;
    EA::CallbackFunc createLoginWindow;
    bool isCracked = false;

    PI::InstantImage bgImg;
    
    PI::LambdaLinkLabel backToSignIn1;
    PI::LambdaLinkLabel backToSignIn2;
    
    PI::LockedLabel line4;
    PI::HyperlinkLabel link4;

    CustomButton buyNowBtn;
    void buyNow();

    PI::HyperlinkLabel contactSupport;
    PI::HyperlinkLabel dashboard;

    Path supportIcon = Drawable::parseSVGPath(EASY_OBFUS("M13.6666 3.02352V9.33352C13.6667 9.84366 13.4718 10.3345 13.1218 10.7057C12.7718 11.0769 12.2932 11.3003 11.784 11.3302L11.6666 11.3335H2.33331C1.82317 11.3335 1.3323 11.1386 0.961139 10.7887C0.589975 10.4387 0.366575 9.96011 0.336646 9.45085L0.333313 9.33352V3.02352L6.62998 7.22152L6.70731 7.26552C6.79845 7.31005 6.89855 7.33319 6.99998 7.33319C7.10141 7.33319 7.20151 7.31005 7.29265 7.26552L7.36998 7.22152L13.6666 3.02352Z M11.6667 0.666748C12.3867 0.666748 13.018 1.04675 13.37 1.61808L7.00002 5.86475L0.630025 1.61808C0.797179 1.34659 1.02683 1.11902 1.29983 0.954336C1.57283 0.789657 1.88125 0.692652 2.19936 0.671415L2.33336 0.666748H11.6667Z"));
    Path dashboardIcon = Drawable::parseSVGPath(EASY_OBFUS("M2.33333 4.16667C2.33333 4.87391 2.61428 5.55219 3.11438 6.05229C3.61448 6.55238 4.29276 6.83333 5 6.83333C5.70724 6.83333 6.38552 6.55238 6.88562 6.05229C7.38572 5.55219 7.66667 4.87391 7.66667 4.16667C7.66667 3.45942 7.38572 2.78115 6.88562 2.28105C6.38552 1.78095 5.70724 1.5 5 1.5C4.29276 1.5 3.61448 1.78095 3.11438 2.28105C2.61428 2.78115 2.33333 3.45942 2.33333 4.16667ZM1 13.5V12.1667C1 11.4594 1.28095 10.7811 1.78105 10.281C2.28115 9.78095 2.95942 9.5 3.66667 9.5H6.33333C7.04058 9.5 7.71885 9.78095 8.21895 10.281C8.71905 10.7811 9 11.4594 9 12.1667V13.5H1Z"));

};
