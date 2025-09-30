#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "UserManagement/Windows/WindowManager.h"

//==============================================================================
EternalArpsEditor::EternalArpsEditor(Processor& p)
    : AudioProcessorEditor(&p)
    , audioProcessor(p)
    , cgs(p.cgs)
    , reg(audioProcessor.getRegInfo())
    , pluginLnF(cgs.skinIdx, 0)
#if !JucePlugin_IsMidiEffect
    , pluginLoadListener(cgs.state.loadingPlugin, [&] { setupLoadingScreen(); resized(); }, false)
#endif
    , skinChangeListener(cgs.skinIdx, [&]() { themeChanged(); }, false)
    , resizeListener(cgs.pluginSize, [&]() { reSetSize((int)figmaWidth, (int)figmaHeight); }, false)
    , expiryListener(reg.pluginExpired, [&] { if (reg.pluginExpired) { createTrialExpiredWindowForCrackedUsers(); reg.pluginExpired = false; }}, false)
    , latestUpdateListener(cgs.state.isUpdateAvailable, [&] { if (cgs.state.isUpdateAvailable) showUpdateAvailableModalBox(); }, false)
{
    numOfEditorsOpen++;
    setName(EASY_OBFUS("EternalArpsEditor"));
    
#if !JucePlugin_IsMidiEffect
    setupLoadingScreen();
#endif
    
    if (cgs.globalUserSettings.existsAsFile())
    {
        cgs.loadGlobalSettings();
        if (cgs.state.init)
        {   
            cgs.fromGUI.mode = cgs.defaultMode;
            cgs.pushFromGUItoProcessor();
#if JucePlugin_IsMidiEffect
            cgs.state.init = false;
#endif
        }
    }
    else
        cgs.saveGlobalSettings();

    setLookAndFeel(&pluginLnF);

    setOpaque(true);

    // Setting the resizable properties
    getConstrainer()->setMinimumSize(500, 375);
    getConstrainer()->setFixedAspectRatio(static_cast<double>(figmaWidth) / figmaHeight);
    setResizable(true, true);

    // Using setSize only since Editor does not have a parent to set its size
    reSetSize(static_cast<int>(figmaWidth), static_cast<int>(figmaHeight));

    setInterceptsMouseClicks(false, true);
    initWindow();

    // Uncomment next line to activate Trial Expiry Window
    //PI::callAfterDelayIfCompExists(this, 200, [&] { audioProcessor.regInfo.pluginExpired.store(true); });
}

EternalArpsEditor::~EternalArpsEditor()
{
#if !JucePlugin_IsMidiEffect
    auto& hostManager = audioProcessor.getHostManager();
    hostManager.FREditorIsClosing();
#endif

    reg.setSuccessRegCallback([](AuthorizationOutput) {});
    reg.setBeatPortAuthCallback([](BeatPortAuthStatus) {});
    reg.deRegisterAuthCallback(this);

    setLookAndFeel(nullptr);
    numOfEditorsOpen--;

    cgs.saveGlobalSettings();
}

//==============================================================================
void EternalArpsEditor::paint(juce::Graphics& g)
{
    g.fillAll(Colour(11, 13, 14));  // reset background
}

#if !JucePlugin_IsMidiEffect
void EternalArpsEditor::setupLoadingScreen()
{
    if (cgs.state.loadingPlugin)
    {
        loadingScreen.reset(new LoadingScreen(cgs));
        addAndMakeVisible(*loadingScreen);
    }
    else
        loadingScreen.reset();
}
#endif

void EternalArpsEditor::resized()
{
    using namespace EA::GUI::Scaling;

    auto width = getWidth();

    if (mainWindow != nullptr && mainWindow->isVisible())
    {
        figmaAutoScale(this, mainWindow, 0, 0, figmaWidth, figmaHeight);
        mainWindow->setAlpha(1.f);
    }
    
#if !JucePlugin_IsMidiEffect
    if (loadingScreen != nullptr)
    {
        figmaAutoScale(this, loadingScreen, 300, 250, 400, 200);
        loadingScreen->toFront(false);
        if (mainWindow != nullptr && mainWindow->isVisible())
            mainWindow->setAlpha(0.5f);
    }
#endif

    pluginLnF.setFontSize(globalFontSize * width);
    audioProcessor.state.pluginGUIWidthMultiplier = width / (1.0 * figmaWidth);
}

bool EternalArpsEditor::initWindow()
{
    OBF_BEGIN
        IF(reg.authType == AuthType::PitchInnovations)
    {
        // cb that will be called by Registration on successful registration
        reg.setSuccessRegCallback([&](AuthorizationOutput output)
            {
                cgs.saveGlobalSettings();
                showPluginActivationCount(output);
                if (output.result == AuthResultType::Success)
                    createMainWindow();
            });

        IF(reg.isRegisteredCallingFromGUI())
        {
            createMainWindow();

            // For confusing hackers
            reg.setAuthCallback([&](AuthStatus status)
                {
                    if (status != AuthStatus::Succeded && status != AuthStatus::Trial)
                    createRegistrationWindow();
                }, this);

            // For confusing hackers
            reg.setBeatPortAuthCallback([&](BeatPortAuthStatus status) {

                if (status != BeatPortAuthStatus::Success)
                createRegistrationWindow();
                });
        }
        ELSE
        {
            createRegistrationWindow();

            reg.setBeatPortAuthCallback([&](BeatPortAuthStatus status) { createBeatPortWindow(status); });
        }
        ENDIF
    }
    ELSE
    {
        IF(reg.authType == AuthType::BeatPort)
        {
            createBeatPortWindow(reg.savedBeatPortOutput);
            reg.setBeatPortAuthCallback([&](BeatPortAuthStatus status) { createBeatPortWindow(status); });
        }
        ENDIF
    }
        ENDIF
            OBF_END

            return false;
}

void EternalArpsEditor::showPluginActivationCount(AuthorizationOutput output)
{
    if (output.shouldShowActivationCountWindow)
    {
        NativeMessageBox::showMessageBox(MessageBoxIconType::InfoIcon, EASY_OBFUS("Activation Successful!"), EASY_OBFUS_JS("You have activated ") + output.activeDevices + EASY_OBFUS_JS(" / ") + output.totalActivationsAvailable + EASY_OBFUS_JS(" total activations."));

        output.shouldShowActivationCountWindow = false;
        reg.savedOutput.shouldShowActivationCountWindow = false;
    }
}

void EternalArpsEditor::createMainWindow()
{
    PI::callAsyncIfCompExists(this, [&] { themeChanged(); });
    mainWindow.reset(new MainWindow(audioProcessor, cgs, [&]() { reg.deRegisterAndLogOut(); createRegistrationWindow(); }));
    addAndMakeVisible(*mainWindow);
}

void EternalArpsEditor::createBeatPortWindow(BeatPortAuthStatus status)
{
    mainWindow.reset(new BeatportWindow(cgs, status, [&] { createMainWindow(); }, audioProcessor.state.newInstance));
    addAndMakeVisible(*mainWindow);
    resized();
}

void EternalArpsEditor::createRegistrationWindow()
{
    mainWindow.reset(new RegistrationWindowManager(cgs, reg, [&] { createMainWindow(); }, WindowToLoad::Login));
    addAndMakeVisible(*mainWindow);
    resized();
}

void EternalArpsEditor::createTrialExpiredWindowForCrackedUsers()
{
    mainWindow.reset(new RegistrationWindowManager(cgs, reg, [&] { createMainWindow(); }, WindowToLoad::TrialExpiredForCracked));
    addAndMakeVisible(*mainWindow);
    resized();
}

void EternalArpsEditor::focusGained(FocusChangeType)
{
#if !JucePlugin_IsMidiEffect
    if (numOfEditorsOpen > 1)
    {
        auto& hostManager = audioProcessor.getHostManager();
        hostManager.bringAllPluginWindowToFront();
    }
#endif
}

void EternalArpsEditor::parentHierarchyChanged()
{
#if !JucePlugin_IsMidiEffect
    if (isVisible() && isShowing())
        audioProcessor.getHostManager().setFREditor(this);
    else
        audioProcessor.getHostManager().FREditorIsClosing();
#endif
}

void EternalArpsEditor::themeChanged()
{
    pluginLnF.themeChanged();
    sendLookAndFeelChange();
    resized();
}

void EternalArpsEditor::reSetSize(int width, int height)
{
    static constexpr int kHeightBuffer = 50;

    getConstrainer()->setFixedAspectRatio(static_cast<double>(width) / height);

    double widthMultiplier = 0;

    if (cgs.pluginSize == 1)
        widthMultiplier = 0.7f;
    else if (cgs.pluginSize == 2)
        widthMultiplier = 0.8f;
    else if (cgs.pluginSize == 3)
        widthMultiplier = 0.9f;
    else
        widthMultiplier = 1.f;

    // The below code makes sure that the Generated plugin GUI will not be bigger than the total monitor pixels
    Rectangle<int> monitorBounds = Desktop::getInstance().getDisplays().getTotalBounds(true);
    monitorBounds.removeFromBottom(kHeightBuffer);
    widthMultiplier = std::min(widthMultiplier, monitorBounds.getWidth() / (1.0 * width));
    widthMultiplier = std::min(widthMultiplier, monitorBounds.getHeight() / (1.0 * height));

    int newWidth = (int)std::round(widthMultiplier * width);
    int newHeight = (int)std::round(widthMultiplier * height);
    setSize(newWidth, newHeight);
}

void EternalArpsEditor::showUpdateAvailableModalBox()
{
    auto url = URL("https://www.pitchinnovations.com/customer/login");
#if JUCE_MAC
    url = URL("https://www.pitchinnovations.com/customer/account/download/ea_mac");
#elif JUCE_WINDOWS
    url = URL("https://www.pitchinnovations.com/customer/account/download/ea_windows");
#endif

    if (AlertWindow::showOkCancelBox(MessageBoxIconType::InfoIcon
        , "NEW UPDATE AVAILABLE!"
        , "Eternal Arps v" + cgs.state.latestVersion + " Is Available To Download"
        , "DOWNLOAD NOW"
        , "LATER"
        , this
        , nullptr))
        url.launchInDefaultBrowser();

    cgs.state.isUpdateAvailable = false;
}
