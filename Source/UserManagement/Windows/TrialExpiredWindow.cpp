#include "TrialExpiredWindow.h"
#include "../../GUI/Backgrounds/Colors.h"

TrialLink::TrialLink() 
        : first (EASY_OBFUS("Please visit "), Justification::centred, Colors::mediumGrey())
        , link ( EASY_OBFUS("our website"), EASY_OBFUS("https://www.pitchinnovations.com"), 0.6f, Justification::centred, PI::Fonts::getRobotoBold(), Colors::mediumGrey(),  Colors::keyColourGrey())
        , last (EASY_OBFUS("to purchase the full version of Eternal Arps."))
{
    EA::GUI::Utils::addAndMakeVisible(this, first, link, last);
}

void TrialLink::resized()
{
    using namespace EA::GUI::Scaling;

    float constexpr static thisCompWidth = 466;
    float constexpr static thisCompHeight = 36;

    scale(first, { 0/thisCompWidth, 0/thisCompHeight, 139/thisCompWidth, 36/thisCompHeight});
    scale(link, { 139/thisCompWidth, 0/thisCompHeight, 224/thisCompWidth, 36/thisCompHeight});
    scale(last, { 364/thisCompWidth, 0/thisCompHeight, 102/thisCompWidth, 36/thisCompHeight});
}

TrialExpiredWindow::TrialExpiredWindow(CommonGUIState& cgsToUse, EA::CallbackFunc createLoginWindowToUse, bool isCrackedToUse)
    : cgs(cgsToUse)
    , createLoginWindow(std::move(createLoginWindowToUse))
    , isCracked(isCrackedToUse)
    
    , bgImg(EASY_OBFUS("common-base.png"), true)
    
    , backToSignIn1(EASY_OBFUS("<"), [&] { createLoginWindow(); }, 1.f, Justification::centred, Custom::Fonts::satoshiMedium(), Colour(255, 224, 101).withAlpha(0.6f), Colour(255, 224, 101))
    , backToSignIn2(EASY_OBFUS("BACK TO SIGN IN"), [&] { createLoginWindow(); }, 1.f, Justification::centred, Custom::Fonts::satoshiMedium().withStyle(1 + 4).withExtraKerningFactor(0.07f), Colour(255, 224, 101).withAlpha(0.6f), Colour(255, 224, 101))
    
    , line4(EASY_OBFUS("Need more time to decide? Extend your free trial "), 0.8f, Justification::centred, Colour(255, 255, 255).withAlpha(0.78f), Custom::Fonts::satoshiRegular())

    , link4(EASY_OBFUS("here"), EASY_OBFUS("https://www.pitchinnovations.com/user/extend-free-trial/"), 0.8f, Justification::centred, Custom::Fonts::satoshiRegular().withStyle(5), Colour(255, 255, 255).withAlpha(0.78f), Colour(255, 224, 101))
    , buyNowBtn(EASY_OBFUS("VIEW MY EXCLUSIVE OFFER"), [&] { buyNow(); }, 40.f, 0.4f, Colour(10, 12, 13), Colour(255, 224, 101).withAlpha(0.84f), 21.f)

    , contactSupport(EASY_OBFUS("Contact Support"), EASY_OBFUS("https://www.pitchinnovations.com/contact/"), 0.9f, Justification::centredLeft, Custom::Fonts::satoshiRegular().withStyle(Font::FontStyleFlags::underlined), Colour(255, 255, 255), Colour(255, 224, 101))
    , dashboard(EASY_OBFUS("Go to Dashboard"), EASY_OBFUS("https://www.pitchinnovations.com/user/"), 0.9f, Justification::centredLeft, Custom::Fonts::satoshiRegular().withStyle(Font::FontStyleFlags::underlined), Colour(255, 255, 255), Colour(255, 224, 101))

{
    bgImg.toBehind(this);

    isCracked = false;

    setHelpText(EASY_OBFUS(" "));
    EA::GUI::Utils::addAndMakeVisible(this, bgImg, backToSignIn1, backToSignIn2, buyNowBtn, contactSupport, dashboard);
    if(!isCracked)
        EA::GUI::Utils::addAndMakeVisible(this, line4, link4);
}

void TrialExpiredWindow::paintOverChildren(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float currWidth = bounds.getWidth();
    float currHeight = bounds.getHeight();

    float x = 245.f / thisCompWidth * currWidth;
    float y = 177.f / thisCompHeight * currHeight;
    float w = 511.f / thisCompWidth * currWidth;
    float h = 315.f / thisCompHeight * currHeight;
    float line = 1.f / thisCompWidth * currWidth;
    float corner = 8.f / thisCompWidth * currWidth;

    g.setColour(Colour(255, 255, 255).withAlpha(0.06f));

    g.fillRoundedRectangle(x, y, w, h, corner);
    g.drawRoundedRectangle(x, y, w, h, corner, line);

    g.setColour(Colour(255, 224, 101));
    x = 340.5f / thisCompWidth * currWidth;
    y = 195.f / thisCompHeight * currHeight;
    w = 320.f / thisCompWidth * currWidth;
    h = 20.f / thisCompHeight * currHeight;
    g.setFont(Custom::Fonts::satoshiBold().withHeight(19.f / thisCompHeight * currHeight).boldened());
    g.drawFittedText("YOUR 15 DAY FREE-TRIAL HAS EXPIRED", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);

    x = 338.f / thisCompWidth * currWidth;
    y = 235.f / thisCompHeight * currHeight;
    w = 325.f / thisCompWidth * currWidth;
    h = 50.f / thisCompHeight * currHeight;
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(22.f / thisCompWidth * currHeight));
    g.setColour(Colour(255, 255, 255).withAlpha(0.9f));
    g.drawFittedText("Your trial of Eternal Arps has ended -\n but your creative journey doesn't have to", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    y = 290.f / thisCompHeight * currHeight;
    g.drawFittedText("Unlock the full power of expressive,\nhuman-like arpeggios today.", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);

    y = 340.f / thisCompHeight * currHeight;
    g.setFont(Custom::Fonts::satoshiBold().withHeight(22.f / thisCompWidth * currHeight).boldened());
    g.drawFittedText("Ready to go beyond?", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);

    //Support Icon
    g.setColour(Colour(255, 255, 255));
    x = 440.33f / thisCompWidth * currWidth;
    y = 671.5f / thisCompHeight * currHeight;
    w = 13.33f / thisCompWidth * currWidth;
    h = 10.67f / thisCompHeight * currHeight;
    AffineTransform transform = supportIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
    g.fillPath(supportIcon, transform);

    // Dashboard Icon
    x = 442.f / thisCompWidth * currWidth;
    y = 699.f / thisCompHeight * currHeight;
    w = 8.f / thisCompWidth * currWidth;
    h = 11.f / thisCompHeight * currHeight;
    transform = dashboardIcon.getTransformToScaleToFit(x, y, w, h, true, Justification::centred);
    g.fillPath(dashboardIcon, transform);
}

void TrialExpiredWindow::resized()
{
    using namespace EA::GUI::Scaling;
    
    bgImg.setBounds(getLocalBounds());

    scale(backToSignIn1, { 425.5f/thisCompWidth, 132/thisCompHeight, 10/thisCompWidth, 16/thisCompHeight});
    scale(backToSignIn2, { 446.5f/thisCompWidth, 133/thisCompHeight, 138/thisCompWidth, 16/thisCompHeight});
    
    scale(buyNowBtn, { 369/thisCompWidth, 393/thisCompHeight, 263/thisCompWidth, 40/thisCompHeight});
    
    if (!isCracked)
    {
        scale(line4, { 340.5f / thisCompWidth, 451.f / thisCompHeight, 320.f / thisCompWidth, 18.f / thisCompHeight });
        scale(link4, { 630.f / thisCompWidth, 451.f / thisCompHeight, 30.f / thisCompWidth, 18.f / thisCompHeight });
    }
    
    scale(contactSupport, { 463 / thisCompWidth, 669 / thisCompHeight, 90 / thisCompWidth, 17 / thisCompHeight });
    scale(dashboard, { 463 / thisCompWidth, 695 / thisCompHeight, 111 / thisCompWidth, 17 / thisCompHeight });
}

void TrialExpiredWindow::buyNow()
{
    FileManager fileManager;
    StringArray userData = (fileManager.getRegFile().existsAsFile()) ? fileManager.getRegData() : fileManager.getTrialData();
    auto& userName = userData[0];

    /*URL url{EASY_OBFUS("https://www.pitchinnovations.com/add-to-cart/?plugin=grooveshaper&demo=expired")};

    if(userName.isNotEmpty())
        url = url.withParameter(EASY_OBFUS("username"), userName);

    if (isCracked)
        url = URL(EASY_OBFUS("https://www.pitchinnovations.com/add-to-cart/?plugin=grooveshaper"));*/

    URL url{ EASY_OBFUS("https://pitchinnovations.com/add-to-cart/ea") };
    url.launchInDefaultBrowser();
}

