/*
  ==============================================================================

    LoginWindowUtilities.cpp
    Created: 5 Jun 2024 11:38:24am
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "LoginWindowUtilities.h"
#include "../Security/Registration.h"


ShowPassword::ShowPassword(EA::CallbackFunc callbackToUse)
    : showPasswordCallback(std::move(callbackToUse))
    , shouldShow(false)
{
    showPasswordCallback();
}
void ShowPassword::mouseDown(const MouseEvent&)
{
    shouldShow = !shouldShow;
    showPasswordCallback();
    repaint();
}

void ShowPassword::paint(Graphics& g)
{
    g.setColour(Colours::white.withAlpha(0.7f));
    if (shouldShow)
    {
        AffineTransform affineTransformPath = eyeIcon.getTransformToScaleToFit(getLocalBounds().toFloat(), false, Justification::centred);
        g.fillPath(eyeIcon, affineTransformPath);
    }
    else
    {
        AffineTransform affineTransformPath = eyeCrossedIcon.getTransformToScaleToFit(getLocalBounds().toFloat(), false, Justification::centred);
        g.fillPath(eyeCrossedIcon, affineTransformPath);
    }
}


//**********************************************************************************************************
//**********************************************************************************************************
//**********************************************************************************************************

OfflineActivationWindow::OfflineActivationWindow(Registration& infoToUse, EA::CallbackFunc deletionCallbackToUse)
    : reg(infoToUse)
    , sendUsTheCodeLabel(EASY_OBFUS("Send us the code below to support@pitchinnovations.com"), 0.6f, Justification::centred, Colours::white.withAlpha(0.7f), Custom::Fonts::satoshiBold())

    , copyButton(EASY_OBFUS("Copy"), [&] { SystemClipboard::copyTextToClipboard(machineIDTextBox.getValue()); }
        , 30.f, 0.6f, Colours::black, Colour(255, 224, 101), 8.f)

    , pasteButton(EASY_OBFUS("Paste"), [&] { responseTextBox.setText(SystemClipboard::getTextFromClipboard()); }
        , 30.f, 0.6f, Colours::black, Colour(255, 224, 101), 8.f)

    , registerButton(EASY_OBFUS("Activate Offline"), [&] { registerOffline(); }
        , 30.f, 0.6f, Colours::black, Colour(255, 224, 101), 8.f)

    , errorLabel("", 0.6f, Justification::centred
        , Colours::tomato.brighter(0.3f)
        , Custom::Fonts::satoshiRegular().boldened())

    , deletionCallback(std::move(deletionCallbackToUse))
{
    setName(EASY_OBFUS("Offline Activation Window"));
    setTitle(EASY_OBFUS("Offline Activation Window"));

    setAlwaysOnTop(true);
    setOpaque(true);
    setVisible(true);

    machineIDTextBox.setText(Encryption::encrypt(EncryptionKeys::offlineMachineIDKey(), machineID));
    machineIDTextBox.setReadOnly(true);
    machineIDTextBox.setReturnKeyCallback([&] { registerOffline(); });
    machineIDTextBox.setHelpText(EASY_OBFUS("Send this code below to support@pitchinnovations.com"));

    responseTextBox.setInitText(EASY_OBFUS("Enter the response code from email"));
    responseTextBox.setReturnKeyCallback([&] { registerOffline(); });
    responseTextBox.setHelpText(EASY_OBFUS("Enter the response code from email"));

    EA::GUI::Utils::addAndMakeVisible(this, sendUsTheCodeLabel, machineIDTextBox, responseTextBox, copyButton, pasteButton, registerButton, errorLabel);

    setAlwaysOnTop(true);
    setOpaque(true);
    setVisible(true);

    addToDesktop(ComponentPeer::StyleFlags::windowHasTitleBar | ComponentPeer::StyleFlags::windowHasCloseButton | ComponentPeer::StyleFlags::windowIgnoresKeyPresses, nullptr);

    setBounds(200, 250, 660, 300);

    setLookAndFeel(&standaloneLnF);
}

void OfflineActivationWindow::paint(Graphics& g)
{
    g.fillAll(Colour(21, 26, 25));
}

void OfflineActivationWindow::resized()
{
    using namespace EA::GUI::Scaling;
    float constexpr static GUIWidth = 660.f;
    float constexpr static GUIHeight = 300.f;

    scale(sendUsTheCodeLabel, { 57 / GUIWidth, 20 / GUIHeight, 546 / GUIWidth, 36 / GUIHeight });
    scale(machineIDTextBox, { 118 / GUIWidth, 76 / GUIHeight, 292 / GUIWidth, 48 / GUIHeight });
    scale(responseTextBox, { 118 / GUIWidth, 144 / GUIHeight, 292 / GUIWidth, 48 / GUIHeight });
    scale(copyButton, { 442 / GUIWidth, 84 / GUIHeight, 100 / GUIWidth, 30 / GUIHeight });
    scale(pasteButton, { 442 / GUIWidth, 153 / GUIHeight, 100 / GUIWidth, 30 / GUIHeight });
    scale(registerButton, { 262 / GUIWidth, 213 / GUIHeight, 136 / GUIWidth, 30 / GUIHeight });
    scale(errorLabel, { 0 / GUIWidth, 253 / GUIHeight, 660 / GUIWidth, 30 / GUIHeight });
}

void OfflineActivationWindow::registerOffline()
{
    String responseCode = responseTextBox.getValue();

    errorLabel.setText("");

    if (responseCode.isEmpty())
    {
        errorLabel.setText(EASY_OBFUS("Paste the code received via email and try registering again"));
        responseTextBox.grabKeyboardFocus();
        return;
    }

#if JUCE_DEBUG

    // THIS IS FOR DEV ONLY: The dev should enter the customer's computer code here in the response box and put a breakpoint here after the two lines and should send the responseCodeForCustomer to the customer
    String customerMachineID = Encryption::decrypt(EncryptionKeys::offlineMachineIDKey(), responseCode);

    if (customerMachineID.isNotEmpty())
    {
        String responseCodeForCustomer = Encryption::encrypt(EncryptionKeys::offlineResponseKey(), customerMachineID);
        machineIDTextBox.setText(responseCodeForCustomer);

        errorLabel.setText(EASY_OBFUS("Copy the response code and send it to the customer"));

        return;
    }

#endif

    bool successResult = reg.attemptToRegisterOffline(responseCode);

    if (!successResult)
        errorLabel.setText(EASY_OBFUS("Code does not seem to match. Contact support@pitchinnovations.com"));
}

void OfflineActivationWindow::userTriedToCloseWindow()
{
    deletionCallback();
}

OfflineActivationWindow::~OfflineActivationWindow()
{
    setLookAndFeel(nullptr);
    removeFromDesktop();
}

//===========================================================================================================================
//===========================================================================================================================
//===========================================================================================================================

StandaloneButton::StandaloneButton(EA::CallbackFunc cbToUse)
    : cb(cbToUse)
{
    setRepaintsOnMouseActivity(true);
}
void StandaloneButton::paint(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    auto cW = bounds.getWidth();
    auto cH = bounds.getHeight();
    float cornerSize = 8.f / figmaWidth * cW;
    float lineThickness = 1.5f / figmaHeight * cH;
    float reduceFactor = 1.5f / figmaHeight * cH;

    g.setColour(Colour(255, 255, 255).withAlpha(0.18f));
    Path p;
    auto rectBounds = bounds.reduced(reduceFactor);
    p.addRoundedRectangle(1.f, 1.f, rectBounds.getWidth(), rectBounds.getHeight(), cornerSize - lineThickness, cornerSize - lineThickness, true, true, true, true);
    g.strokePath(p, PathStrokeType(lineThickness));

    g.setColour(Colour(255, 255, 255).withAlpha(0.42f));
    float x = 38.5f / figmaWidth * cW;
    float y = 5.5f / figmaHeight * cH;
    float w = 18.f / figmaWidth * cW;
    float h = 18.f / figmaHeight * cH;
    lineThickness = 2.f / figmaHeight * cH;
    AffineTransform transform = globe.getTransformToScaleToFit({ x, y, w, h }, true, Justification::centred);
    g.strokePath(globe, PathStrokeType(lineThickness), transform);

    x = 65.5f / figmaWidth * cW;
    y = 7.f / figmaHeight * cH;
    w = 210.f / figmaWidth * cW;
    h = 16.f / figmaHeight * cH;
    g.setFont(Custom::Fonts::satoshiBold().withHeight(h).withExtraKerningFactor(0.01f));
    g.drawFittedText("ACTIVATE VIA STANDALONE APP", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1, 1.f);
}
void StandaloneButton::mouseUp(const MouseEvent&)
{
    cb();
}
void StandaloneButton::mouseEnter(const MouseEvent&)
{
    setAlpha(1.f);
    setMouseCursor(MouseCursor::PointingHandCursor);
}
void StandaloneButton::mouseExit(const MouseEvent&)
{
    setAlpha(0.7f);
    setMouseCursor(MouseCursor::NormalCursor);
}

//===========================================================
//===========================================================
//===========================================================

TabSelectionBtn::TabSelectionBtn(BtnState stateToUse, EA::CallbackFunc cbToUse)
    : btnState(stateToUse)
    , cb(cbToUse)
{
    setRepaintsOnMouseActivity(true);
}
void TabSelectionBtn::paint(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    auto cW = bounds.getWidth();
    auto cH = bounds.getHeight();
    AffineTransform transform;

    float x = 450.f / figmaWidth * cW;
    float y = 94.f / figmaHeight * cH;
    float w = 24.f / figmaWidth * cW;
    float h = 12.f / figmaHeight * cH;

    float cornerSize = 28.f / figmaHeight * cH;
    float lineThickness = 1.f / figmaHeight * cH;
    
    if (btnState == Trial)
    {
        if (clickState == 0) //default
        {
            g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
            g.fillRoundedRectangle(bounds.reduced(lineThickness), cornerSize);
            g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
            g.drawRoundedRectangle(bounds.reduced(lineThickness), cornerSize, lineThickness);
            g.setColour(Colour(255, 255, 255));
        }
        else if (clickState == 1) // hovered
        {
            g.setColour(Colour(255, 224, 101).withAlpha(0.12f));
            g.fillRoundedRectangle(bounds.reduced(lineThickness), cornerSize);
            g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
            g.drawRoundedRectangle(bounds.reduced(lineThickness), cornerSize, lineThickness);
            g.setColour(Colour(255, 255, 255));
        }
        else if (clickState == 2) // clicked
        {
            g.setColour(Colour(255, 224, 101).withAlpha(0.3f));
            g.fillRoundedRectangle(bounds.reduced(lineThickness), cornerSize);
            g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
            g.drawRoundedRectangle(bounds.reduced(lineThickness * 2), cornerSize - lineThickness, lineThickness * 2);
            g.setColour(Colour(255, 224, 101));
        }

        x = 65.5f / figmaWidth * cW;
        y = 19.f / figmaHeight * cH;
        w = 9.f / figmaWidth * cW;
        h = 13.5f / figmaHeight * cH;
        transform = timerIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
        g.strokePath(timerIcon, PathStrokeType(1.5f / figmaWidth * cW), transform);

        x = 80.5f / figmaWidth * cW;
        y = 18.f / figmaHeight * cH;
        w = 166.f / figmaWidth * cW;
        h = 20.f / figmaHeight * cH;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText("START FREE TRIAL", int(x), int(y), int(w), int(h), Justification::centred, 1);
    }
    else if (btnState == Full)
    {
        if (clickState == 0) //default
        {
            g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
            g.fillRoundedRectangle(bounds.reduced(lineThickness), cornerSize);
            g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
            g.drawRoundedRectangle(bounds.reduced(lineThickness), cornerSize, lineThickness);
            g.setColour(Colour(255, 255, 255));
        }
        else if (clickState == 1) // hovered
        {
            g.setColour(Colour(255, 224, 101).withAlpha(0.12f));
            g.fillRoundedRectangle(bounds.reduced(lineThickness), cornerSize);
            g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
            g.drawRoundedRectangle(bounds.reduced(lineThickness), cornerSize, lineThickness);
            g.setColour(Colour(255, 255, 255));
        }
        else if (clickState == 2) // clicked
        {
            g.setColour(Colour(255, 224, 101).withAlpha(0.3f));
            g.fillRoundedRectangle(bounds.reduced(lineThickness), cornerSize);
            g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
            g.drawRoundedRectangle(bounds.reduced(lineThickness * 2), cornerSize - lineThickness, lineThickness * 2);
            g.setColour(Colour(255, 224, 101));
        }

        x = 39.f / figmaWidth * cW;
        y = 19.f / figmaHeight * cH;
        w = 13.5f / figmaWidth * cW;
        h = 13.5f / figmaHeight * cH;
        transform = keyIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
        g.strokePath(keyIcon, PathStrokeType(1.5f / figmaWidth * cW), transform);

        x = 69.f / figmaWidth * cW;
        y = 18.f / figmaHeight * cH;
        w = 225.f / figmaWidth * cW;
        h = 20.f / figmaHeight * cH;
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.01f));
        g.drawFittedText("ACTIVATE MY PURCHASE", int(x), int(y), int(w), int(h), Justification::centredLeft, 0);
    }
}

void TabSelectionBtn::mouseDown(const MouseEvent&)
{
    clickState = 2;
}
void TabSelectionBtn::mouseUp(const MouseEvent&)
{
    clickState = 0;
    cb();
}
void TabSelectionBtn::mouseEnter(const MouseEvent&)
{
    clickState = 1;
}
void TabSelectionBtn::mouseExit(const MouseEvent&)
{
    clickState = 0;
}
