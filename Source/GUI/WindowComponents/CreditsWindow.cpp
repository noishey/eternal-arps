/*
  ==============================================================================

    CreditsWindow.cpp
    Created: 20 Jul 2023 7:57:52pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "CreditsWindow.h"

CreditsWindow::CreditsWindow(CommonGUIState& cgsToUse, Registration& regToUse, std::function<void()> logOutFunc, std::function<void()> createPluginWindowCb)
    :cgs(cgsToUse)
    , reg(regToUse)

    , bgImg(EASY_OBFUS("common-base.png"), true)
    , creditsImg(EASY_OBFUS("credits.png"), true)

    , piLogo(EASY_OBFUS("logo.png"), true)

    , version(String(EASY_OBFUS("VERSION : ")) + String(EASY_OBFUS(JucePlugin_VersionString)) + " " + cgs.wrapperTypeString.toUpperCase(), 0.8f, Justification::centred, Colours::white.withAlpha(0.4f), Custom::Fonts::satoshiRegular())

    , closeButton(cgs, createPluginWindowCb)
    
    , logOut(EASY_OBFUS("LOG OUT"), logOutFunc, 0.8f, Justification::centred, Custom::Fonts::satoshiRegular().withStyle(Font::FontStyleFlags::underlined), Colours::white.withAlpha(0.8f), Colour(255, 224, 101))

    , manual(EASY_OBFUS("Product Manual"), [&] { openManual(); }, 0.8f, Justification::centred, Custom::Fonts::satoshiRegular(), Colours::white, Colour(255, 224, 101))
    , slash1(EASY_OBFUS("|"), 0.8f, Justification::centred, Colours::white, Custom::Fonts::satoshiRegular())
    , learn(EASY_OBFUS("Learn More"), EASY_OBFUS("https://www.pitchinnovations.com/learn/"), 0.8f, Justification::centred, Custom::Fonts::satoshiRegular(), Colours::white, Colour(255, 224, 101))
    , slash2(EASY_OBFUS("|"), 0.8f, Justification::centred, Colours::white, Custom::Fonts::satoshiRegular())
    , support(EASY_OBFUS("Contact Support"), [&] { contactSupport(); }, 0.8f, Justification::centred, Custom::Fonts::satoshiRegular(), Colours::white, Colour(255, 224, 101))
    
    , createPluginWindow(std::move(createPluginWindowCb))
{
    setName(EASY_OBFUS("CreditsWindow"));
    setHelpText(EASY_OBFUS(" "));
   
    bgImg.toBehind(this);
    
    EA::GUI::Utils::addAndMakeVisible(this, bgImg, creditsImg, piLogo,version, closeButton, manual, slash1, learn, slash2, support);
    
    if (reg.authType == AuthType::PitchInnovations)
        addAndMakeVisible(logOut);
}

void CreditsWindow::resized()
{
    using namespace EA::GUI::Scaling;

    figmaAutoScale(this, bgImg, 0.f, 0.f, figmaWidth, figmaHeight);
    figmaAutoScale(this, creditsImg, 218.f, 80.f, 570.f, 570.f);
    
    figmaAutoScale(this, piLogo, 451.5f, 717.f, 86.f, 17.67f);

    figmaAutoScale(this, version, 400.f, 80.f, 200.f, 20.f);
    figmaAutoScale(this, closeButton, 905.f, 79.f, 70.f, 20.f);
    
    //Footer
    figmaAutoScale(this, manual, 323.f, 679, 124.f, 18.f);
    figmaAutoScale(this, slash1, 447.f, 679.f, 5.f, 18.f);
    figmaAutoScale(this, learn, 453.f, 679.f, 89.f, 18.f);
    figmaAutoScale(this, slash2, 542.f, 679.f, 5.f, 18.f);
    figmaAutoScale(this, support, 547.f, 679.f, 125.f, 18.f);
    
    if (reg.authType == AuthType::PitchInnovations)
        figmaAutoScale(this, logOut, 462.f, 651.f, 70.f, 15.f);
}

void CreditsWindow::paintOverChildren(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();

    //bottom box fill
    float x = 324.f / figmaWidth * cW;
    float y = 678.f / figmaHeight * cH;
    float w = 350.f / figmaWidth * cW;
    float h = 22.f / figmaHeight * cH;
    float corner = 10.5f / figmaWidth * cW;
    
    g.setColour(Colours::white.withAlpha(0.06f));
    g.fillRoundedRectangle(x, y, w, h, corner);

    //bottom box outline
    auto lineThickness = 1.f / figmaWidth * cW;
    
    g.setColour(Colours::white.withAlpha(0.12f));
    g.drawRoundedRectangle(x, y, w, h, corner - lineThickness, lineThickness);
    
}

void CreditsWindow::mouseDown(const MouseEvent& m) 
{ 
    float cW = getLocalBounds().toFloat().getWidth();
    float cH = getLocalBounds().toFloat().getHeight();

    float x1 = 400.f / figmaWidth * cW;
    float x2 = 587.f / figmaWidth * cW;
    float y1 = 0.f / figmaHeight * cH;
    float y2 = 49.f / figmaHeight * cH;

    if (m.x > x1 && m.x < x2 && m.y > y1 && m.y < y2)
        createPluginWindow();
}

void CreditsWindow::openManual()
{
    URL url(EASY_OBFUS("https://www.pitchinnovations.com/customer/account/download/Pitch_Innovations_EternalArps_Manual/"));
    url.launchInDefaultBrowser();
}

void CreditsWindow::contactSupport()
{
    URL supportMail(EASY_OBFUS("https://pitchinnovations.com/contact"));
    supportMail.launchInDefaultBrowser();
}


