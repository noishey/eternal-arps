#include "LoginWindow.h"
#include <pi_utilities/pi_utilities.h>


LoginWindow::LoginWindow(CommonGUIState& cgsToUse, Registration& infoToUse, EA::CallbackFunc trialExpiredFuncToUse, EA::CallbackFunc createPluginWindowToUse)
    : cgs(cgsToUse)
    , reg(infoToUse)

    , loginBackground(EASY_OBFUS("common-base.png"), true)
    , logoSwitch([&](const MouseEvent& me) { createOrDestroyOfflineActivationWindow(me); })

    , choiseBtn1(TabSelectionBtn::BtnState::Full, [&]() {  setComponentsForScreeType(ScreenType::FullVersion); resized(); repaint(); })
    , choiseBtn2(TabSelectionBtn::BtnState::Trial, [&]() { setComponentsForScreeType(ScreenType::TrialVersion);resized(); repaint(); })

    , showPassword([&] { changePasswordVisibility(); })

    , forgotPassword(EASY_OBFUS("Forgot Password?"), EASY_OBFUS("https://www.pitchinnovations.com/customer/forgot-password"), 1.f, Justification::centredRight
                 , Custom::Fonts::satoshiRegular().withStyle(Font::FontStyleFlags::underlined)
                 , Colour(255, 255, 255).withAlpha(0.7f), Colour(225, 224, 101).withAlpha(0.6f))
    , backToMenu(cgs, [&] { setComponentsForScreeType(ScreenType::Option); resized(); repaint();})
    , activateMainBtn(EASY_OBFUS("ACTIVATE PLUGIN"), [&] { attemptToRegister(); }, 40.f, 0.45f, Colour(10, 12, 13), Colour(255, 224, 101).withAlpha(0.84f), 24.f)

    , activateTrialBtn(EASY_OBFUS("ACTIVATE FREE TRIAL"), [&] { attemptToActivateTrial(); }, 40.f, 0.45f, Colour(10, 12, 13), Colour(255, 224, 101).withAlpha(0.84f), 24.f)

    , signUpLink(EASY_OBFUS("Sign up for your FREE Trial"), EASY_OBFUS("https://www.pitchinnovations.com/user/signin-signup/"), 1.f, Justification::centredRight, Custom::Fonts::satoshiRegular().withStyle(Font::FontStyleFlags::underlined), Colour(255, 255, 255).withAlpha(0.7f), Colour(255, 224, 101).withAlpha(0.6f))

    , viaStandaloneBtn([&] { openStandalone(); })
    , errorLabel(EASY_OBFUS(" "), 0.20f, Justification::centred, Colour(221, 0, 0), Custom::Fonts::satoshiRegular())

    , contactSupport(EASY_OBFUS("Contact Support"), EASY_OBFUS("https://www.pitchinnovations.com/contact/"), 1.0f, Justification::centred, Custom::Fonts::satoshiRegular().withHeight(12.f), Colour(255, 255, 255), Colour(255, 224, 101))
    , dashboard(EASY_OBFUS("Go to Dashboard"), EASY_OBFUS("https://www.pitchinnovations.com/user/"), 1.0f, Justification::centred, Custom::Fonts::satoshiRegular().withHeight(12.f), Colour(255, 255, 255), Colour(255, 224, 101))

    , trialExpiredFunc(std::move(trialExpiredFuncToUse))
    , createPluginWindow(std::move(createPluginWindowToUse))
{
    loginBackground.toBehind(this);

    setWantsKeyboardFocus(true);
    setHelpText(EASY_OBFUS(" "));
    reg.setAuthCallback([&](AuthStatus status) { authStatusChanged(status); }, this);

    setComponentsForScreeType(ScreenType::Option);

    username.setInitText(TRANS(EASY_OBFUS("Enter your registered email ID")));
    username.setReturnKeyCallback([&] { attemptToRegister(); });
    username.setHelpText(EASY_OBFUS(" "));

    password.setInitText(TRANS(EASY_OBFUS("Enter serial key or password ")));
    password.setReturnKeyCallback([&] { attemptToRegister(); });
    password.setHelpText(EASY_OBFUS(" "));

    freeTrialUsername.setInitText(TRANS(EASY_OBFUS("Enter your email ID")));
    freeTrialUsername.setReturnKeyCallback([&] { attemptToActivateTrial(); });
    freeTrialUsername.setHelpText(EASY_OBFUS(" "));

    errorLabel.setVisible(false);
    loadCurrentUserData();
}

void LoginWindow::setComponentsForScreeType(ScreenType screenTypeToSet)
{
    //resets
    removeAllChildren();
    setErrorLabel("");
    stopTimer();
    displayPasswordsModalError = false;

    screenType = screenTypeToSet;
    EA::GUI::Utils::addAndMakeVisible(this, loginBackground, logoSwitch, contactSupport, dashboard);
    
    if (screenType == ScreenType::Option)
        EA::GUI::Utils::addAndMakeVisible(this, choiseBtn1, choiseBtn2);

    else if (screenType == ScreenType::FullVersion)
        EA::GUI::Utils::addAndMakeVisible(this, backToMenu, username, password, showPassword, forgotPassword, activateMainBtn, errorLabel);
    
    else if (screenType == ScreenType::TrialVersion)
        EA::GUI::Utils::addAndMakeVisible(this, backToMenu, freeTrialUsername, activateTrialBtn, signUpLink, errorLabel);

    if (!JUCEApplicationBase::isStandaloneApp() && screenType != ScreenType::Option)
        addAndMakeVisible(viaStandaloneBtn);
}

LoginWindow::~LoginWindow()
{
    reg.deRegisterAuthCallback(this);
}

void LoginWindow::loadCurrentUserData()
{
    auto current = reg.getCurrentData();

    if (!current.isEmpty())
    {
        username.setText(reg.getCurrentData()[0]);
        freeTrialUsername.setText(reg.getCurrentData()[0]);
        password.setText(reg.getCurrentData()[1]);
    }
}

void LoginWindow::resized()
{
    using namespace EA::GUI::Scaling;

    figmaAutoScale(this, loginBackground, 0.f, 0.f, 1000.f, 756.f);
    figmaAutoScale(this, logoSwitch, 400.f, 0.f, 190.f, 49.f);

    figmaAutoScale(this, choiseBtn1, 333.f, 293.f, 321.f, 56.f);
    figmaAutoScale(this, choiseBtn2, 333.f, 361.f, 321.f, 56.f);

    if(screenType == ScreenType::FullVersion)
        figmaAutoScale(this, backToMenu, 398.f, 91.f, 205.f, 24.f);
    else if(screenType == ScreenType::TrialVersion)
        figmaAutoScale(this, backToMenu, 398.f, 124.f, 205.f, 24.f);

    figmaAutoScale(this, username, 369.f, 205.f, 263.5f, 40.f);
    figmaAutoScale(this, password, 369.f, 257.f, 263.5f, 40.f);
    figmaAutoScale(this, showPassword, 600.f, 270, 18.f, 12.f);
    figmaAutoScale(this, forgotPassword, 369.f, 315.f, 263.5f, 16.f);
    figmaAutoScale(this, activateMainBtn, 369.f, 355.f, 263.f, 40.f);

    figmaAutoScale(this, freeTrialUsername, 369.f, 232.f, 263.5f, 40.f);
    figmaAutoScale(this, activateTrialBtn, 369.f, 336.f, 263.f, 40.f);
    figmaAutoScale(this, signUpLink, 478.f, 286.f, 160.f, 16.f);

    if (screenType == ScreenType::FullVersion)
    {
        figmaAutoScale(this, errorLabel, 281.5f, 548.f, 438.f, 80.f);
        if (!JUCEApplicationBase::isStandaloneApp())
            figmaAutoScale(this, viaStandaloneBtn, 354.5f, 488.f, 292.f, 30.f);
    }
    else if (screenType == ScreenType::TrialVersion)
    {
        figmaAutoScale(this, errorLabel, 281.5f, 548.f, 438.f, 80.f);
        if (!JUCEApplicationBase::isStandaloneApp())
            figmaAutoScale(this, viaStandaloneBtn, 354.5f, 464.f, 292.f, 30.f);
    }

    figmaAutoScale(this, contactSupport, 463.f, 669.5f, 108.f, 16.f);
    figmaAutoScale(this, dashboard, 463.f, 695.5f, 111.f, 16.f);
}

void LoginWindow::attemptToRegister()
{
    reg.attemptToRegister(username.getValue(), password.getValue());

    DBG("username: " + username.getValue());
    DBG("password: " + password.getValue());
}

void LoginWindow::attemptToActivateTrial()
{
    reg.attemptToActivateTrial(freeTrialUsername.getValue());

    DBG("Username: " + freeTrialUsername.getValue());
}

void LoginWindow::changePasswordVisibility()
{
    if (showPassword.shouldShow)
        password.setPasswordChar(0);
    else
        password.setPasswordChar(0x2022);
}

void LoginWindow::authStatusChanged(AuthStatus status)
{
    //status = AuthStatus::WrongOfflineResponseCode; //DEBUG

    if (status == AuthStatus::WorkingMain)
        setMainButtonInProcess();

    else if (status == AuthStatus::WorkingTrial)
        setTrialButtonInProcess();

    else if (status == AuthStatus::InternetDown)
        setError(EASY_OBFUS("Cannot connect to the internet.\nCheck your internet connection and try again"));

    else if (status == AuthStatus::ServerConnectionFailed)
        setError(EASY_OBFUS("Cannot connect to the server.\nContact support@pitchinnovations.com"));

    else if (status == AuthStatus::MaxActivations)
        setError(EASY_OBFUS("Max activations exceeded.\nLog in to your Pitch Innovations dashboard to deactivate unused computers, or contact \nsupport@pitchinnovations.com"));

    else if (status == AuthStatus::ParsingFailed)
        setError(EASY_OBFUS("ERROR PF.\nContact support@pitchinnovations.com"));

    else if (status == AuthStatus::InAppropriateResult)
        setError(EASY_OBFUS("ERROR IAR.\nContact support@pitchinnovations.com"));

    else if (status == AuthStatus::WrongTrialCredentials)
        setError(EASY_OBFUS("Please check your Username and try again"));

    else if (status == AuthStatus::WrongCredentials)
        setError(EASY_OBFUS("Please check your Username and Password, and try again"));

    else if (status == AuthStatus::InActivateSerialKey)
        setError(EASY_OBFUS("Your serial key isn't registered yet.\nClick the 'Go to Dashboard' button below to register it in your Pitch Innovations account and login to activate the plugin."));

    else if (status == AuthStatus::Trial)
        createTrialPluginWindow();

    else if (status == AuthStatus::TrialEnded)
        trialExpiredFunc();

    else if (status == AuthStatus::FullVersionAvailable)
        setError(EASY_OBFUS("Full license available in your account.\nPlease log in with your pitchinnovations.com \ncredentials to activate"));

    else if (status == AuthStatus::InappropriateMessage)
        setError(EASY_OBFUS("ERROR IM.\nContact support@pitchinnovations.com"));

    else if (status == AuthStatus::Deactivated)
        setError(EASY_OBFUS("You have deactivated this computer.\nPlease log in to Pitch Innovations dashboard to reactivate this device."));

    else if (status == AuthStatus::WrongOfflineResponseCode)
        setError(EASY_OBFUS("The response code does not match.\nContact support@pitchinnovations.com"));
}

void LoginWindow::createTrialPluginWindow()
{
    displayDaysLeft = true;
    repaint();

    PI::callAfterDelayIfCompExists(this, 2000, [&] { createPluginWindow(); });
}

void LoginWindow::createOrDestroyOfflineActivationWindow(const MouseEvent& e)
{
    if (e.mods.isAltDown() && e.mods.isRightButtonDown())
    {
        if (offlineActivationWindow) offlineActivationWindow.reset();
        else offlineActivationWindow.reset(new OfflineActivationWindow(reg, [&] { offlineActivationWindow.reset(); }));
    }
}

void LoginWindow::paintOverChildren(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    auto currentHeight = bounds.getHeight();
    auto currentWidth = bounds.getWidth();
    AffineTransform transform;

    auto rescaled = [&](float x, float y, float w, float h)
    {
        Rectangle<float> rect{ x / figmaWidth * currentWidth, y / figmaHeight * currentHeight, w / figmaWidth * currentWidth, h / figmaHeight * currentHeight };
        return rect;
    };

    float corner;

    //Main BG Fill
    if (cgs.skinIdx == 1)
        g.setColour(Colour(168, 170, 178));
    else if (cgs.skinIdx == 2)
        g.setColour(Colour(43, 46, 53));

    corner = 6.f / figmaWidth * currentWidth;
    //g.fillRoundedRectangle(rescaled(13.f, 73.f, 380.f, 647.f), corner);

    switch (screenType) {
    case ScreenType::Option:
    {
        //choose option :: text
        float h = 24.f / figmaHeight * currentHeight;
        g.setColour(Colour(255, 224, 101).withAlpha(0.6f));
        g.setFont(Custom::Fonts::jetBrainsLight().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText("CHOOSE OPTION :", rescaled(380.f, 239.f, 227.f, 24.f).toNearestInt(), Justification::centred, 1, 1.f);

        break;
    }
    case ScreenType::FullVersion:
    {
        // bg box x 2
        g.setColour(Colour(255, 255, 255).withAlpha(0.02f));
        corner = 12.f / figmaWidth * currentWidth;
        float lineThickness = 1.f / figmaWidth * currentWidth;
        g.fillRoundedRectangle(rescaled(239.f, 133.f, 511.f, 286.f), corner);
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRoundedRectangle(rescaled(239.f, 133.f, 511.f, 286.f), corner, lineThickness);

        //button border shadow
        g.setColour(Colour(0, 0, 0));
        corner = 8.f / figmaWidth * currentWidth;
        //g.fillRoundedRectangle(rescaled(59.5f, 356.f, 291.f, 36.f), corner);

        //icon
        g.setColour(Colour(255, 255, 255).withAlpha(0.7f));
        transform = keyIcon.getTransformToScaleToFit(rescaled(365.25f, 165.25f, 13.5f, 13.5f), true, Justification::centred);
        g.strokePath(keyIcon, PathStrokeType(1.5f / figmaWidth * currentWidth), transform);

        //labels
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(18.f / figmaWidth * currentWidth));
        g.drawFittedText("LOGIN TO ACTIVATE YOUR PRODUCT", rescaled(365.f, 163.f, 301.f, 18.f).toNearestInt(), Justification::centred, 1, 1.f);

        //Password::Info Icon
        g.setColour(Colour(255, 255, 255).withAlpha(0.6f));
        transform = infoIcon.getTransformToScaleToFit(rescaled(639.f, 270.f, 14.f, 14.f), true, Justification::centred);
        g.fillPath(infoIcon, transform);

        //OR - Text
        if (!JUCEApplicationBase::isStandaloneApp())
        {
            g.setColour(Colour(255, 255, 255).withAlpha(0.02f));
            corner = 12.f / figmaWidth * currentWidth;
            lineThickness = 1.f / figmaWidth * currentWidth;
            g.fillRoundedRectangle(rescaled(239.f, 443.f, 511.f, 93.f), corner);
            g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
            g.drawRoundedRectangle(rescaled(239.f, 443.f, 511.f, 93.f), corner, lineThickness);
            g.setColour(Colour(255, 255, 255).withAlpha(0.3f));
            g.setFont(Custom::Fonts::satoshiRegular().withHeight(18.f / figmaWidth * currentWidth));
            g.drawFittedText("(OR) Trouble connecting to the internet?", rescaled(374.f, 461.f, 260.f, 20.f).toNearestInt(), Justification::centred, 1, 1.f);
        }
        break;
    }
    case ScreenType::TrialVersion:
    {
        // bg box x 2
        g.setColour(Colour(255, 255, 255).withAlpha(0.02f));
        corner = 12.f / figmaWidth * currentWidth;
        float lineThickness = 1.f / figmaWidth * currentWidth;
        g.fillRoundedRectangle(rescaled(245.f, 166.f, 511.f, 234.f), corner);
        g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
        g.drawRoundedRectangle(rescaled(245.f, 166.f, 511.f, 234.f), corner, lineThickness);

        //button border shadow
        g.setColour(Colour(0, 0, 0));
        corner = 8.f / figmaWidth * currentWidth;
        //g.fillRoundedRectangle(rescaled(59.f, 278.f, 291.f, 36.f), corner);

        //icon
        g.setColour(Colour(255, 255, 255).withAlpha(0.7f));
        transform = timerIcon.getTransformToScaleToFit(rescaled(405.5f, 190.f, 9.f, 13.5f), true, Justification::centred);
        g.strokePath(timerIcon, PathStrokeType(1.5f / figmaWidth * currentWidth), transform);

        //labels
        g.setFont(Custom::Fonts::jetBrainsRegular().withHeight(18.f / figmaWidth * currentWidth));
        g.drawFittedText("START FREE TRIAL", rescaled(435.5f, 190.f, 160.f, 20.f).toNearestInt(), Justification::centredLeft, 1, 1.f);

        g.setFont(Custom::Fonts::satoshiRegular().withHeight(15.f / figmaWidth * currentWidth));
        g.drawFittedText("Not Registered yet?", rescaled(371.f, 286.f, 130.f, 18.f).toNearestInt(), Justification::centredLeft, 1);

        //OR - Text
        if (!JUCEApplicationBase::isStandaloneApp())
        {
            g.setColour(Colour(255, 255, 255).withAlpha(0.02f));
            corner = 12.f / figmaWidth * currentWidth;
            lineThickness = 1.f / figmaWidth * currentWidth;
            g.fillRoundedRectangle(rescaled(239.f, 419.f, 511.f, 93.f), corner);
            g.setColour(Colour(255, 255, 255).withAlpha(0.06f));
            g.drawRoundedRectangle(rescaled(239.f, 419.f, 511.f, 93.f), corner, lineThickness);
            g.setColour(Colour(255, 255, 255).withAlpha(0.3f));
            g.setFont(Custom::Fonts::satoshiRegular().withHeight(18.f / figmaWidth * currentWidth));
            g.drawFittedText("(OR) Trouble connecting to the internet?", rescaled(374.f, 437.f, 260.f, 20.f).toNearestInt(), Justification::centred, 1, 1.f);
        }
        break;
    }
    }

    // Support Icon
    g.setColour(Colour(255, 255, 255));
    transform = supportIcon.getTransformToScaleToFit(rescaled(440.f, 670.f, 13.33f, 10.67f), true, Justification::centred);
    g.fillPath(supportIcon, transform);

    // Dashboard Icon
    transform = dashboardIcon.getTransformToScaleToFit(rescaled(440.f, 696.f, 8.f, 11.f), true, Justification::centred);
    g.fillPath(dashboardIcon, transform);
    
    if (displayDaysLeft)
    {
        g.fillAll(Colours::white.withAlpha(0.8f));

        auto days = reg.getTrialDaysLeft();

        g.setColour(Colour(38, 33, 33));
        g.setFont(Custom::Fonts::satoshiBold(30.f).boldened());

        g.drawFittedText(String(EASY_OBFUS("You have ")) + String(days) + String(EASY_OBFUS(" days left on your trial")), getLocalBounds(), Justification::centred, 4, 1.f);
    }
    else if(screenType == FullVersion)
    {
        if (displayPasswordsModalError)
        {
            Path modalPopup = Drawable::parseSVGPath(EASY_OBFUS("M5 49.5V11C5 5.47715 9.47715 1 15 1H268C272.418 1 276 4.58172 276 9V51.5C276 55.9183 272.418 59.5 268 59.5H262.477C261.599 59.5 260.824 60.0726 260.566 60.9118L258.048 69.0936C257.589 70.586 255.673 71.0001 254.639 69.8306L246.097 60.1749C245.717 59.7457 245.172 59.5 244.599 59.5H15C9.47715 59.5 5 55.0228 5 49.5Z"));

            float x = 388.f / figmaWidth * currentWidth;
            float y = 192.f / figmaHeight * currentHeight;
            float w = 271.f / figmaWidth * currentWidth;
            float h = 70.f / figmaHeight * currentHeight;
            transform = modalPopup.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);

            g.setColour(Colour(255, 224, 101));
            g.fillPath(modalPopup, transform);

            x = 406.f / figmaWidth * currentWidth;
            y = 203.f / figmaHeight * currentHeight;
            w = 246.f / figmaWidth * currentWidth;
            h = 36.f / figmaHeight * currentHeight;
            g.setColour(Colours::black);
            g.setFont(Custom::Fonts::satoshiMedium().withHeight(15.f / figmaWidth * currentWidth));
            g.drawFittedText(String(EASY_OBFUS("Your serial key can be copied from\n\"My Account\" at pitchinnovations.com\n(or) via the purchase confirmation email"))
                , (int)x, (int)y, (int)w, (int)h, Justification::centred, 4, 1.f);
        }
    }
}

void LoginWindow::mouseDown(const MouseEvent& m)
{
    auto mousePosition = m.getPosition();

    auto bounds = getLocalBounds().toFloat();
    auto currentHeight = bounds.getHeight();
    auto currentWidth = bounds.getWidth();

    auto rescaled = [&](float x, float y, float w, float h)
    {
        Rectangle<float> rect{ x / figmaWidth * currentWidth, y / figmaHeight * currentHeight, w / figmaWidth * currentWidth, h / figmaHeight * currentHeight };
        return rect.toNearestInt();
    };

    if (screenType == ScreenType::FullVersion)
    {
        if (rescaled(639.f, 270.f, 14.f, 14.f).contains(mousePosition))
        {
            stopTimer();
            displayPasswordsModalError = !displayPasswordsModalError;
            if (displayPasswordsModalError)
                startTimer(3000);
        }
        else
            displayPasswordsModalError = false;

        repaint();
    }
}

void LoginWindow::openStandalone()
{
#if JUCE_WINDOWS
    String installPath = WindowsRegistry::getValue(EASY_OBFUS("HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Eternal Arps_is1\\InstallLocation"), EASY_OBFUS("C:\\Program Files\\Pitch Innovations\\Eternal Arps"));

    File standalone = File(installPath).getChildFile(EASY_OBFUS("Eternal Arps.exe"));

#elif JUCE_MAC
    File standalone = File::getSpecialLocation(File::globalApplicationsDirectory).getChildFile(EASY_OBFUS("Pitch Innovations")).getChildFile(EASY_OBFUS("Eternal Arps")).getChildFile(EASY_OBFUS("Eternal Arps.app"));

#endif


#if JUCE_WINDOWS
    if (standalone.existsAsFile())
#else
    if (standalone.exists())
#endif
    {
        standalone.startAsProcess();
    }
    else
    {
        NativeMessageBox::showMessageBox(MessageBoxIconType::WarningIcon,
            EASY_OBFUS("Error opening \"Eternal Arps Standalone\""),
            String(EASY_OBFUS("The file does not seem to exist on ")) + standalone.getFullPathName() + newLine + String(EASY_OBFUS("Please reinstall & If the problem persists, contact us at support@pitchinnovations.com")));
    }
}

void LoginWindow::setMainButtonInProcess()
{
    activateMainBtn.setInterceptsMouseClicks(false, false);
    activateMainBtn.setText(EASY_OBFUS("Connecting..."));
    activateTrialBtn.setText(EASY_OBFUS("ACTIVATE FREE TRIAL"));
    errorLabel.setVisible(false);
}
void LoginWindow::setTrialButtonInProcess()
{
    activateTrialBtn.setInterceptsMouseClicks(false, false);
    activateMainBtn.setText(EASY_OBFUS("ACTIVATE PLUGIN"));
    activateTrialBtn.setText(EASY_OBFUS("Connecting..."));
    errorLabel.setVisible(false);
}

void LoginWindow::setError(String error)
{
    enableButton();
    setErrorLabel(error);
}

void LoginWindow::enableButton()
{
    activateMainBtn.setInterceptsMouseClicks(true, true);
    activateMainBtn.setText(EASY_OBFUS("ACTIVATE PLUGIN"));

    activateTrialBtn.setInterceptsMouseClicks(true, true);
    activateTrialBtn.setText(EASY_OBFUS("ACTIVATE FREE TRIAL"));
}

void LoginWindow::setErrorLabel(const String& text)
{
    errorLabel.setText(text);
    errorLabel.setVisible(true);
}

void LoginWindow::timerCallback()
{
    displayPasswordsModalError = false;
    repaint();
}

void LoginWindow::focusLost(FocusChangeType)
{
    stopTimer();
    displayPasswordsModalError = false;
    repaint();
}
