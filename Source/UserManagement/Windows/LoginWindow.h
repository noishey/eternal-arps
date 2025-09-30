#pragma once

#include <ea_data_structures/ea_data_structures.h>
#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include "../../GUI/Backgrounds/PluginLnF.h"
#include "../Security/Registration.h"
#include "../Security/KeyGen.h"
#include "CheckBox.h"
#include "../../Shared/CommonGUIState.h"
#include "LoginWindowUtilities.h"

//BackToMenu Button
class BackToMenu : public Component
{
public:
    BackToMenu(CommonGUIState& cgsToUse, std::function<void()> funcToUse) 
    : cgs(cgsToUse)
    , createOptionWindow(funcToUse)
    {
        setRepaintsOnMouseActivity(true);
    }
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cH = bounds.getHeight();
        auto cW = bounds.getWidth();
        
        if (hovering)
            g.setColour(Colour(255, 224, 101).withAlpha(0.75f));
        
        else if (clicking)
            g.setColour(Colour(255, 224, 101));
        
        else
            g.setColour(Colour(255, 224, 101).withAlpha(0.6f));
        
        auto x = 36.f / figmaWidth * cW;
        auto y = 8.f / figmaHeight * cH;
        auto w = 169.f / figmaWidth * cW;
        auto h = 16.f / figmaHeight * cH;
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(h).withExtraKerningFactor(0.2f));
        g.drawFittedText("BACK TO MAIN MENU", int(x), int(y), int(w), int(h), Justification::centred , 1);
        
        x = 9.f / figmaWidth * cW;
        y = 10.f / figmaHeight * cH;
        w = 6.f / figmaWidth * cW;
        h = 12.f / figmaHeight * cH;
        auto lineThickness = 2.f / figmaWidth * cW;
        Path arrowIcon = Drawable::parseSVGPath(EASY_OBFUS("M7 1L1 7L7 13"));
        auto affineTransformPath = arrowIcon.getTransformToScaleToFit({ x, y, w, h }, false, Justification::centred);
        g.strokePath(arrowIcon, PathStrokeType(lineThickness), affineTransformPath);
    }
    void mouseEnter(const MouseEvent&) override { hovering = true; }
    void mouseExit(const MouseEvent&) override { hovering = false; }
    void mouseDown(const MouseEvent&) override { clicking = true; }
    void mouseUp(const MouseEvent&) override { clicking = false; createOptionWindow(); }
    
    
    float constexpr static figmaWidth = 205.f;
    float constexpr static figmaHeight = 24.f;
private:
    CommonGUIState& cgs;
    bool hovering, clicking = false;
    EA::CallbackFunc createOptionWindow{ [] {} };
};

class LoginWindow : public Component, public Timer
{
public:
    enum ScreenType
    {
        Option,
        FullVersion,
        TrialVersion,
    };

    explicit LoginWindow(CommonGUIState& cgsToUse, Registration& regToUse, EA::CallbackFunc trialExpiredFuncToUse, EA::CallbackFunc createPluginWindowToUse);

    ~LoginWindow() override;

    constexpr static float figmaWidth = 1000.f;
    constexpr static float figmaHeight = 756.f;

    void setComponentsForScreeType(ScreenType screenTypeToSet = ScreenType::Option);

    void setMainButtonInProcess();
    void setTrialButtonInProcess();

    void enableButton();
    void openStandalone();
    
    void setError(String error);
    void setErrorLabel(const String& text);

    void timerCallback() override;
    void focusLost(FocusChangeType) override;
    
private:
    CommonGUIState& cgs;
    ScreenType screenType;

    void loadCurrentUserData();

    void attemptToRegister();
    void attemptToActivateTrial();

    void changePasswordVisibility();
    void authStatusChanged(AuthStatus status);
    void createTrialPluginWindow();
    void createOrDestroyOfflineActivationWindow(const MouseEvent& e);

    void mouseDown(const MouseEvent& m) override;
    void resized() override;
    void paintOverChildren(Graphics& g) override;

    Registration& reg;

    PI::InstantImage loginBackground;
    PI::CallbackSwitch logoSwitch; //Alt + Mouse Right Click :: opens Offline Activation Window
    std::unique_ptr<OfflineActivationWindow> offlineActivationWindow;

    TabSelectionBtn choiseBtn1;
    TabSelectionBtn choiseBtn2;

    CustomTextEditorContainer username;
    CustomTextEditorContainer password;
    ShowPassword showPassword;

    CustomTextEditorContainer freeTrialUsername;
    
    PI::HyperlinkLabel forgotPassword;
    BackToMenu backToMenu;

    CustomButton activateMainBtn;
    CustomButton activateTrialBtn;

    PI::HyperlinkLabel signUpLink;

    StandaloneButton viaStandaloneBtn;
    PI::LockedLabel errorLabel;

    PI::HyperlinkLabel contactSupport;
    PI::HyperlinkLabel dashboard;


    //Full Activation Window
    Path keyIcon = Drawable::parseSVGPath(EASY_OBFUS("M10.25 5.75H10.2575M11.4163 1.88211L14.1177 4.58361C14.3181 4.78398 14.4771 5.02186 14.5856 5.28367C14.694 5.54548 14.7499 5.82609 14.7499 6.10948C14.7499 6.39287 14.694 6.67348 14.5856 6.93529C14.4771 7.1971 14.3181 7.43499 14.1177 7.63536L12.1355 9.61761C11.9351 9.81801 11.6972 9.97697 11.4354 10.0854C11.1736 10.1939 10.893 10.2497 10.6096 10.2497C10.3262 10.2497 10.0456 10.1939 9.78381 10.0854C9.522 9.97697 9.28412 9.81801 9.08375 9.61761L8.858 9.39186L3.9395 14.3104C3.69029 14.5595 3.36131 14.713 3.01025 14.7439L2.879 14.7499H2C1.8163 14.7498 1.639 14.6824 1.50172 14.5603C1.36444 14.4382 1.27674 14.27 1.25525 14.0876L1.25 13.9999V13.1209C1.25009 12.7687 1.37408 12.4278 1.60025 12.1579L1.6895 12.0604L2 11.7499H3.5V10.2499H5V8.74986L6.608 7.14186L6.38225 6.91611C6.18185 6.71574 6.02288 6.47785 5.91442 6.21604C5.80597 5.95423 5.75014 5.67362 5.75014 5.39023C5.75014 5.10684 5.80597 4.82623 5.91442 4.56442C6.02288 4.30261 6.18185 4.06473 6.38225 3.86436L8.3645 1.88211C8.56487 1.68171 8.80275 1.52274 9.06456 1.41428C9.32638 1.30582 9.60699 1.25 9.89038 1.25C10.1738 1.25 10.4544 1.30582 10.7162 1.41428C10.978 1.52274 11.2159 1.68171 11.4163 1.88211Z"));
    Path infoIcon = Drawable::parseSVGPath(EASY_OBFUS("M7 0C3.136 0 0 3.136 0 7C0 10.864 3.136 14 7 14C10.864 14 14 10.864 14 7C14 3.136 10.864 0 7 0ZM7.7 10.5H6.3V9.1H7.7V10.5ZM7.7 7.7H6.3V3.5H7.7V7.7Z"));

    //Trial Window
    Path timerIcon = Drawable::parseSVGPath(EASY_OBFUS("M1.875 4.25H10.125M6 8C4.80653 8 3.66193 8.47411 2.81802 9.31802C1.97411 10.1619 1.5 11.3065 1.5 12.5V14C1.5 14.1989 1.57902 14.3897 1.71967 14.5303C1.86032 14.671 2.05109 14.75 2.25 14.75H9.75C9.94891 14.75 10.1397 14.671 10.2803 14.5303C10.421 14.3897 10.5 14.1989 10.5 14V12.5C10.5 11.3065 10.0259 10.1619 9.18198 9.31802C8.33807 8.47411 7.19347 8 6 8ZM6 8C4.80653 8 3.66193 7.52589 2.81802 6.68198C1.97411 5.83807 1.5 4.69347 1.5 3.5V2C1.5 1.80109 1.57902 1.61032 1.71967 1.46967C1.86032 1.32902 2.05109 1.25 2.25 1.25H9.75C9.94891 1.25 10.1397 1.32902 10.2803 1.46967C10.421 1.61032 10.5 1.80109 10.5 2V3.5C10.5 4.69347 10.0259 5.83807 9.18198 6.68198C8.33807 7.52589 7.19347 8 6 8Z"));

    //All windows
    Path supportIcon = Drawable::parseSVGPath(EASY_OBFUS("M13.6666 3.02352V9.33352C13.6667 9.84366 13.4718 10.3345 13.1218 10.7057C12.7718 11.0769 12.2932 11.3003 11.784 11.3302L11.6666 11.3335H2.33331C1.82317 11.3335 1.3323 11.1386 0.961139 10.7887C0.589975 10.4387 0.366575 9.96011 0.336646 9.45085L0.333313 9.33352V3.02352L6.62998 7.22152L6.70731 7.26552C6.79845 7.31005 6.89855 7.33319 6.99998 7.33319C7.10141 7.33319 7.20151 7.31005 7.29265 7.26552L7.36998 7.22152L13.6666 3.02352Z M11.6667 0.666748C12.3867 0.666748 13.018 1.04675 13.37 1.61808L7.00002 5.86475L0.630025 1.61808C0.797179 1.34659 1.02683 1.11902 1.29983 0.954336C1.57283 0.789657 1.88125 0.692652 2.19936 0.671415L2.33336 0.666748H11.6667Z"));
    Path dashboardIcon = Drawable::parseSVGPath(EASY_OBFUS("M2.33333 4.16667C2.33333 4.87391 2.61428 5.55219 3.11438 6.05229C3.61448 6.55238 4.29276 6.83333 5 6.83333C5.70724 6.83333 6.38552 6.55238 6.88562 6.05229C7.38572 5.55219 7.66667 4.87391 7.66667 4.16667C7.66667 3.45942 7.38572 2.78115 6.88562 2.28105C6.38552 1.78095 5.70724 1.5 5 1.5C4.29276 1.5 3.61448 1.78095 3.11438 2.28105C2.61428 2.78115 2.33333 3.45942 2.33333 4.16667ZM1 13.5V12.1667C1 11.4594 1.28095 10.7811 1.78105 10.281C2.28115 9.78095 2.95942 9.5 3.66667 9.5H6.33333C7.04058 9.5 7.71885 9.78095 8.21895 10.281C8.71905 10.7811 9 11.4594 9 12.1667V13.5H1Z"));

    
    EA::CallbackFunc trialExpiredFunc;
    EA::CallbackFunc createPluginWindow;
    
    bool displayDaysLeft = false;
    bool displayPasswordsModalError = false;
};
