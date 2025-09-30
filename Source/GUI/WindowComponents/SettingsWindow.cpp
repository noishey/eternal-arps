/*
  ==============================================================================

    SettingsWindow.cpp
    Created: 25 Jul 2023 12:13:44pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "SettingsWindow.h"

//==============================================================================
SettingsWindow::SettingsWindow(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    
    , settingsLabel(EASY_OBFUS("SETTINGS"), 1.f, Justification::left, Colour(255, 255, 255).withAlpha(0.6f), Custom::Fonts::satoshiLight().withExtraKerningFactor(0.13f))
    
    , tempoLabel(EASY_OBFUS("TEMPO (BPM) :"), 1.f, Justification::left, Colour(243, 209, 82).withAlpha(0.72f), Custom::Fonts::satoshiRegular().withExtraKerningFactor(0.10f))
    , tempoExternalLabel(EASY_OBFUS("External (DAW) :"), 1.f, Justification::left, Colour(255, 255, 255), Custom::Fonts::satoshiRegular())
    , tempoExternalButton(1, cgs.fromGUI.tempoSrc)
    , tempoInternalLabel(EASY_OBFUS("Internal :"), 1.f, Justification::left, Colour(255, 255, 255), Custom::Fonts::satoshiRegular())
    , tempoInternalButton(2, cgs.fromGUI.tempoSrc)
    , tempoStepper(cgs)

    , chooseSkinLabel(EASY_OBFUS("CHOOSE SKIN :"), 1.f, Justification::left, Colour(243, 209, 82).withAlpha(0.72f), Custom::Fonts::satoshiRegular().withExtraKerningFactor(0.10f))
    , skin1Label(EASY_OBFUS("Eternal Sage :"), 1.f, Justification::left, Colour(255, 255, 255), Custom::Fonts::satoshiLight().withExtraKerningFactor(0.05f).italicised())
    , skin1Button(1, cgs.skinIdx)
    , skin2Label(EASY_OBFUS("Eternal Midnight :"), 1.f, Justification::left, Colour(255, 255, 255), Custom::Fonts::satoshiLight().withExtraKerningFactor(0.05f).italicised())
    , skin2Button(2, cgs.skinIdx)
    , defaultModeLabel(EASY_OBFUS("DEFAULT INPUT MODE :"), 1.f, Justification::left, Colour(243, 209, 82).withAlpha(0.72f), Custom::Fonts::satoshiRegular().withExtraKerningFactor(0.10f))
    , triggerLabel(EASY_OBFUS("Trigger"), 1.f, Justification::left, Colour(255, 255, 255), Custom::Fonts::satoshiLight().withExtraKerningFactor(0.05f).italicised())
    , triggerButton(0, cgs.defaultMode)
    , liveLabel(EASY_OBFUS("Live"), 1.f, Justification::left, Colour(255, 255, 255), Custom::Fonts::satoshiLight().withExtraKerningFactor(0.05f).italicised())
    , liveButton(2, cgs.defaultMode)
    , resizeLabel(EASY_OBFUS("RESIZE WINDOW :"), 1.f, Justification::left, Colour(243, 209, 82).withAlpha(0.72f), Custom::Fonts::satoshiRegular().withExtraKerningFactor(0.10f))
    , eightyPercentSizeBtn(1, cgs.pluginSize)
    , ninetyPercentSizeBtn(2, cgs.pluginSize)
    , centPercentSizeBtn(3, cgs.pluginSize)
    , oneTwentyPercentSizeBtn(4, cgs.pluginSize)
    
    , splitLabel(EASY_OBFUS("SET SPLIT POINT"), 1.f, Justification::left, Colour(243, 209, 82).withAlpha(0.72f), Custom::Fonts::satoshiRegular().withExtraKerningFactor(0.10f))
    , keySwitchLabel(EASY_OBFUS("EDIT KEY SWITCHES"), 1.f, Justification::left, Colour(243, 209, 82).withAlpha(0.72f), Custom::Fonts::satoshiRegular().withExtraKerningFactor(0.10f))

    , modWheeelAssignLabel(EASY_OBFUS("MOD WHEEL ASSIGN"), 1.f, Justification::left, Colour(243, 209, 82).withAlpha(0.72f), Custom::Fonts::satoshiRegular().withExtraKerningFactor(0.10f))
    , modWheelAssignMenu(cgs)
    , defaultVelocityLabel(EASY_OBFUS("DEFAULT VELOCITY"), 1.f, Justification::left, Colour(243, 209, 82).withAlpha(0.72f), Custom::Fonts::satoshiRegular().withExtraKerningFactor(0.10f))
    , modWheelIcon("modwheelIcon.png", true)
    , velocityIcon("velocityIcon.png", true)
    , closeButton(cgs)
{
    setWantsKeyboardFocus(true);
    
    EA::GUI::Utils::addAndMakeVisible(this, settingsLabel, tempoLabel, tempoExternalLabel, tempoExternalButton, tempoInternalLabel, tempoInternalButton, tempoStepper);
    EA::GUI::Utils::addAndMakeVisible(this, chooseSkinLabel, skin1Label, skin1Button, skin2Label, skin2Button);
    EA::GUI::Utils::addAndMakeVisible(this, defaultModeLabel, triggerLabel, triggerButton, liveLabel, liveButton);
    EA::GUI::Utils::addAndMakeVisible(this, resizeLabel, eightyPercentSizeBtn, ninetyPercentSizeBtn, centPercentSizeBtn, oneTwentyPercentSizeBtn);
    EA::GUI::Utils::addAndMakeVisible(this, splitLabel, splitPointTextBox);
    EA::GUI::Utils::addAndMakeVisible(this, modWheeelAssignLabel, modWheelAssignMenu, defaultVelocityLabel, velocitySlider, modWheelIcon, velocityIcon, keySwitchLabel, closeButton);

    skin1Button.setRadioGroupId(skinButtons);
    skin2Button.setRadioGroupId(skinButtons);

    skin1Button.onClick = [this] { updateSkin(1); };
    skin2Button.onClick = [this] { updateSkin(2); };

    tempoExternalButton.setRadioGroupId(tempo);
    tempoInternalButton.setRadioGroupId(tempo);

    eightyPercentSizeBtn.setRadioGroupId(sizePercent);
    ninetyPercentSizeBtn.setRadioGroupId(sizePercent);
    centPercentSizeBtn.setRadioGroupId(sizePercent);
    oneTwentyPercentSizeBtn.setRadioGroupId(sizePercent);

    eightyPercentSizeBtn.onClick = [this] { updatePluginSize(1); };
    ninetyPercentSizeBtn.onClick = [this] { updatePluginSize(2); };
    centPercentSizeBtn.onClick = [this] { updatePluginSize(3); };
    oneTwentyPercentSizeBtn.onClick = [this] { updatePluginSize(4); };
    
    triggerButton.setRadioGroupId(defaultMode);
    liveButton.setRadioGroupId(defaultMode);
    
    triggerButton.onClick = [this] { updateDefaultMode(0); };
    liveButton.onClick = [this] { updateDefaultMode(2); };
    
    if (JUCEApplicationBase::isStandaloneApp())
    {
        tempoExternalButton.setClickingTogglesState(false);
        tempoExternalLabel.setTextColour(Colour(255, 255, 255).withAlpha(0.5f));
    }

    tempoExternalButton.onClick = [&] { if (tempoExternalButton.getClickingTogglesState()) { cgs.fromGUI.tempoSrc = 1; cgs.pushFromGUItoProcessor(); }};
    tempoInternalButton.onClick = [&] { cgs.fromGUI.tempoSrc = 2; cgs.pushFromGUItoProcessor(); };

    //2. Split Point
    splitPointTextBox.setColour(TextEditor::ColourIds::backgroundColourId, Colours::white.withAlpha(0.f));
    splitPointTextBox.setColour(TextEditor::ColourIds::textColourId, Colours::white);
    splitPointTextBox.setFont(Custom::Fonts::satoshiRegular());
    splitPointTextBox.setJustification(Justification::centred);
    splitPointTextBox.setSelectAllWhenFocused(true);
    splitPointTextBox.setInputRestrictions(4, "-abcdefgABCDEFG0123456789#");
    splitPointTextBox.setText(cgs.state.getNoteName(cgs.state.splitPoint.second), dontSendNotification);
    
    splitPointTextBox.onReturnKey = [&] { splitPointTextBox.giveAwayKeyboardFocus(); };
    splitPointTextBox.onFocusLost = [&]() 
    {
        String inputText = splitPointTextBox.getText().trim();
        auto newSplitPoint = cgs.state.getNoteNumber(inputText);

        if (newSplitPoint == -1) {

            if (!inputText.containsAnyOf("-abcdefgABCDEFG#"))
            {
                auto directNumber = inputText.getIntValue();
                if (directNumber > -1 && directNumber < 128)
                    cgs.state.splitPoint.second = directNumber;
            }
        }
        else
            cgs.state.splitPoint.second = newSplitPoint;
        
        splitPointTextBox.setText(cgs.state.getNoteName(cgs.state.splitPoint.second), dontSendNotification);
        splitPointTextBox.setHighlightedRegion(Range<int>(0, 0));
    };
    
    //KeySwitch text editors
    for (int i = 0; i < 5; ++i)
    {
        auto& textBox = presetMidiControlTextBoxes[i];
        textBox.setColour(TextEditor::ColourIds::backgroundColourId, Colours::white.withAlpha(0.f));
        textBox.setColour(TextEditor::ColourIds::textColourId, Colours::white);
        textBox.setFont(Custom::Fonts::satoshiRegular().withHeight(13.f));
        textBox.setJustification(Justification::centred);
        textBox.setSelectAllWhenFocused(true);
        textBox.setInputRestrictions(4, "-abcdefgABCDEFG0123456789#");
        textBox.setText(MidiMessage::getMidiNoteName(cgs.state.presetMidiControls[i], true, true, 3), dontSendNotification);
        
        textBox.onReturnKey = [&] { textBox.giveAwayKeyboardFocus(); };
        textBox.onFocusLost = [&, i] ()
        {
            String inputText = textBox.getText().trim();
            auto newMidiNote = cgs.state.getNoteNumber(inputText);
            
            if (newMidiNote == -1) {
                if (!inputText.containsAnyOf("-abcdefgABCDEFG#"))
                {
                    auto directNumber = inputText.getIntValue();
                    if (directNumber > -1 && directNumber < 128)
                        cgs.state.presetMidiControls[i] = directNumber;
                }
            }
            else {
                cgs.state.presetMidiControls[i] = newMidiNote;
            }
            
            textBox.setText(MidiMessage::getMidiNoteName(cgs.state.presetMidiControls[i], true, true, 3), dontSendNotification);
            textBox.setHighlightedRegion(Range<int>(0, 0));
        };
        addAndMakeVisible(textBox);
    }
    
    //Velocity Slider
    velocitySlider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);
    velocitySlider.setColour(Slider::textBoxTextColourId, Colours::white);
    velocitySlider.setRange({ 1, 127 }, 1);
    velocitySlider.setValue(cgs.state.params.velocity.get(), dontSendNotification);
    velocitySlider.onValueChange = [&] {
        cgs.state.params.velocity->beginChangeGesture();
        cgs.state.params.velocity.set(velocitySlider.getValue());
        cgs.state.params.velocity->endChangeGesture();
        velocitySlider.repaint();
        };
    velocitySlider.setEnabled(cgs.state.useDefaultVelocity.load());
    if (!velocitySlider.isEnabled())
    {
        velocitySlider.setInterceptsMouseClicks(false, false);
        velocitySlider.setAlpha(0.5f);
    }

    PI::callAsyncIfCompExists(this, [&] { if (isShowing() || isOnDesktop()) grabKeyboardFocus(); });
}

void SettingsWindow::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float cW = bounds.getWidth();
    float cH = bounds.getHeight();

    float corner = 5.f / figmaWidth * cW;
    float thickness = 1.f / figmaWidth * cW;
    float x = 0.f / figmaWidth * cW;
    float y = 0.f / figmaHeight * cH;
    float w = 406.f / figmaWidth * cW;
    float h = 659.f / figmaHeight * cH;
    
    auto rescaled = [&](Rectangle<float>& area)
        {
            Rectangle<float> rect{ area.getX() / figmaWidth * cW, area.getY() / figmaHeight * cH, area.getWidth() / figmaWidth * cW, area.getHeight() / figmaHeight * cH };
            return rect;
        };
    
    //background
    if (cgs.skinIdx == 1)
    {
        ColourGradient gradient(Colour(17, 22, 21), x, y, Colour(13, 16, 17), x + w, y, false);
        g.setGradientFill(gradient);
    }
    else if(cgs.skinIdx == 2)
    {
        ColourGradient gradientDark(Colour(19, 20, 20), x, y, Colour(23, 23, 23), x + w, y, false);
        g.setGradientFill(gradientDark);
    }
    g.fillRoundedRectangle(bounds, corner);
    
    //Titles
    x = 215.f / figmaWidth * cW;
    y = 81.f / figmaHeight * cH;
    w = 137.f / figmaWidth * cW;
    h = 20.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.72f));
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.07f));
    g.drawFittedText("Global Settings", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    x = 666.f / figmaWidth * cW;
    w = 110.f / figmaWidth * cW;
    g.drawFittedText("Arp Settings", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    
    x = 630.f / figmaWidth * cW;
    y = 81.f / figmaHeight * cH;
    w = 15.7f / figmaWidth * cW;
    h = 20.f / figmaHeight * cH;
    auto affineTransformPath = arpsIcon.getTransformToScaleToFit({ x, y, w, h }, true, Justification::centred);
    g.fillPath(arpsIcon, affineTransformPath);
    
   // skin previews
    x = 357.f / figmaWidth * cW;
    y = 152.f / figmaHeight * cH;
    w = 24.f / figmaWidth * cW;
    h = 24.f / figmaHeight * cH;
    float line = 1.f / figmaWidth * cW;
    ColourGradient gradient(Colour(13, 16, 17), x, y, Colour(44, 56, 53), x + w, y, false);
    g.setGradientFill(gradient);
    g.fillRoundedRectangle(x, y, w, h, corner);
    g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
    g.drawRoundedRectangle(x, y, w, h, corner, line);
    
    y = 185.f / figmaHeight * cH;
    ColourGradient gradientDark(Colour(13, 16, 17), x, y, Colour(18, 23, 21), x + w, y, false);
    g.setGradientFill(gradientDark);
    g.fillRoundedRectangle(x, y, w, h, corner);
    g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
    g.drawRoundedRectangle(x, y, w, h, corner, line);

    
    //inner bgs
    x = 117.f / figmaWidth * cW;
    y = 112.f / figmaHeight * cH;
    w = 333.f / figmaWidth * cW;
    h = 109.f / figmaHeight * cH;
    line = 1.f / figmaWidth * cW;
    for(int i = 0; i < 3; i++)
    {
        g.setColour(Colour(255, 255, 255).withAlpha(0.03f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
        g.drawRoundedRectangle(x, y, w, h, corner, line);
        y += 127.f / figmaHeight * cH;
    }
    
    x = 536.f / figmaWidth * cW;
    y = 369.f / figmaHeight * cH;
    w = 334.f / figmaWidth * cW;
    h = 42.f / figmaHeight * cH;
    for(int i = 0; i < 3; i++)
    {
        g.setColour(Colour(255, 255, 255).withAlpha(0.03f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        
        g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
        g.drawRoundedRectangle(x, y, w, h, corner, line);
        y += 60.f / figmaHeight * cH;
    }
    
    x = 492.f / figmaWidth * cW;
    y = 81.f / figmaHeight * cH;
    w = 2.f / figmaWidth * cW;
    h = 466.f / figmaHeight * cH;
    g.fillRect(x, y, w, h);
    
    //split point text box bg
    x = 822.5f / figmaWidth * cW;
    y = 383.f / figmaHeight * cH;
    w = 36.f / figmaWidth * cW;
    h = 18.f / figmaHeight * cH;
    g.fillRoundedRectangle(x, y, w, h, corner);

    x = 536.f / figmaWidth * cW;
    y = 112.f / figmaHeight * cH;
    w = 333.f / figmaWidth * cW;
    h = 109.f / figmaHeight * cH;
    line = 1.f / figmaWidth * cW;
    for(int i = 0; i < 2; i++)
    {
        g.setColour(Colour(255, 255, 255).withAlpha(0.03f));
        g.fillRoundedRectangle(x, y, w, h, corner);
        g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
        g.drawRoundedRectangle(x, y, w, h, corner, line);
        y += 128.f / figmaHeight * cH;
    }
    //Resize - Texts
    g.setColour(Colour(255, 255, 255));;
    x = 130.f / figmaWidth * cW;
    y = 422.f / figmaHeight * cH;
    w = 30.f / figmaWidth * cW;
    h = 16.f / figmaHeight * cH;

    g.setFont(Custom::Fonts::satoshiRegular().withHeight(h));
    g.drawFittedText("80%", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    x = 210.f / figmaWidth * cW;
    g.drawFittedText("90%", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    x = 290.f / figmaWidth * cW;
    g.drawFittedText("100%", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    x = 370.f / figmaWidth * cW;
    g.drawFittedText("120%", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    
    //Default mode strings
    x = 613.f / figmaWidth * cW;
    y = 288.f / figmaHeight * cH;
    w = 250.f / figmaWidth * cW;
    h = 14.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.7f));
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.07f));
    g.drawFittedText("(Based On Selected Input Chord)", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    x = 590.f / figmaWidth * cW;
    y = 320.f / figmaHeight * cH;
    g.drawFittedText("(Based On Input MIDI)", (int)x, (int)y, (int)w, (int)h, Justification::centredLeft, 1);
    
    //Tempo icon
    g.setColour(Colour(243, 209, 82).withAlpha(0.72f));
    x = 213.f / figmaWidth * cW;
    y = 253.f / figmaHeight * cH;
    w = 11.63f / figmaWidth * cW;
    h = 13.5f / figmaHeight * cH;
    AffineTransform transform = tempoIcon.getTransformToScaleToFit(x, y, w, h, true);
    g.strokePath(tempoIcon, PathStrokeType(thickness), transform);
    
    //split point icon
    g.setColour(Colour(243, 209, 82).withAlpha(0.72f));
    x = 545.5f / figmaWidth * cW;
    y = 383.f / figmaHeight * cH;
    w = 15.f / figmaWidth * cW;
    h = 15.f / figmaHeight * cH;
    transform = splitPointIcon.getTransformToScaleToFit(x, y, w, h, true);
    g.fillPath(splitPointIcon, transform);
    
    x = 552.5f / figmaWidth * cW;
    y = 382.f / figmaHeight * cH;
    w = 0.75f / figmaWidth * cW;
    h = 18.f / figmaHeight * cH;
    g.fillRect(x, y, w, h);
    
    g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
    x = 574.5f / figmaWidth * cW;
    y = 181.f / figmaHeight * cH;
    w = 34.f / figmaWidth * cW;
    h = 15.f / figmaHeight * cH;
    for(int i = 0; i < 5; i++)
    {
        g.fillRoundedRectangle(x, y, w, h, corner);
        x += 55.5f / figmaWidth * cW;
    }
    
    //some labels
    x = 569.f / figmaWidth * cW;
    y = 164.f / figmaHeight * cH;
    w = 46.f / figmaWidth * cW;
    h = 15.f / figmaHeight * cH;
    g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(h).withExtraKerningFactor(0.07f));
    g.drawFittedText("Pattern 1", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    x = 624.f / figmaWidth * cW;
    g.drawFittedText("Pattern 2", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    x = 680.f / figmaWidth * cW;
    g.drawFittedText("Pattern 3", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    x = 735.f / figmaWidth * cW;
    g.drawFittedText("Pattern 4", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    x = 790.f / figmaWidth * cW;
    g.drawFittedText("Pattern 5", (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    
    //default velocity on/off
    (velocitySlider.isEnabled())
        ? g.setColour(Colour(180, 159, 76))
        : g.setColour(Colour(180, 76, 76));
    affineTransformPath = powerIcon.getTransformToScaleToFit(rescaled(defaultVelocityOnOff), true);
    g.fillPath(powerIcon, affineTransformPath);
}

void SettingsWindow::resized()
{
    using namespace EA::GUI::Scaling;
    
    //Global Settings
    figmaAutoScale(this, settingsLabel, 448.f, 15.5f, 500.f, 20.f);

    figmaAutoScale(this, tempoLabel, 239.5f, 251.f, 148.f, 16.f);
    figmaAutoScale(this, tempoExternalLabel, 138.f, 318.f, 119.f, 16.f);
    figmaAutoScale(this, tempoExternalButton, 405.f, 314.f, 24.f, 24.f);
    figmaAutoScale(this, tempoInternalLabel, 138.f, 285.f, 119.f, 16.f);
    figmaAutoScale(this, tempoInternalButton, 405.f, 281.f, 24.f, 24.f);
    figmaAutoScale(this, tempoStepper, 326.f, 284.f, 58.f, 20.f);
 
    //Choose Skin
    figmaAutoScale(this, chooseSkinLabel, 226.f, 124.f, 500.f, 16.f);
    
    figmaAutoScale(this, skin1Label, 138.f, 156.f, 119.f, 16.f);
    figmaAutoScale(this, skin1Button, 405.f, 152.f, 24.f, 24.f);
    
    figmaAutoScale(this, skin2Label, 138.f, 189.5f, 130.f, 16.f);
    figmaAutoScale(this, skin2Button, 405.f, 185.f, 24.f, 24.f);
    
    //default mode
    figmaAutoScale(this, defaultModeLabel, 620, 254.f, 189.f, 16.f);
    figmaAutoScale(this, triggerLabel, 560.f, 286.f, 254.f, 16.f);
    figmaAutoScale(this, triggerButton, 820.f, 285.f, 24.f, 24.f);
    figmaAutoScale(this, liveLabel, 560.f, 319.f, 24.f, 16.f);
    figmaAutoScale(this, liveButton, 820.f, 318.f, 24.f, 24.f);
    
    //Plugin resize buttons
    figmaAutoScale(this, resizeLabel, 220.f, 380.f, 200.f, 16.f);

    figmaAutoScale(this, eightyPercentSizeBtn, 81.f + 90, 421.f, 20.f, 20.f);
    figmaAutoScale(this, ninetyPercentSizeBtn, 81.f + 90 + 80.f, 421.f, 20.f, 20.f);
    figmaAutoScale(this, centPercentSizeBtn, 81.f + 90 + 160.f, 421.f, 20.f, 20.f);
    figmaAutoScale(this, oneTwentyPercentSizeBtn, 81.f + 90 + 240.f, 421.f, 20.f, 20.f);

    
    //split
    figmaAutoScale(this, splitLabel, 575.5f, 382.f, 150.f, 16.f);
    figmaAutoScale(this, splitPointTextBox, 822.5f, 382.5f, 36.f, 18.f);
    
    figmaAutoScale(this, modWheeelAssignLabel, 568.5f, 442.f, 180.f, 16.f);
    figmaAutoScale(this, modWheelAssignMenu, 762.5f, 442.f, 99.f, 18.f);
    figmaAutoScale(this, defaultVelocityLabel, 565.5f, 502.f, 180.f, 16.f);
    figmaAutoScale(this, velocitySlider, 762.5f, 502.f, 99.f, 18.f);
    
    figmaAutoScale(this, modWheelIcon, 540.5f, 440.f, 20.f, 21.f);
    figmaAutoScale(this, velocityIcon, 540.5f, 500.f, 20.f, 20.f);
    
    figmaAutoScale(this, keySwitchLabel, 627.5f, 123.f, 239.f, 16.f);
    for (int i = 0; i < 5; ++i)
     {
         figmaAutoScale(this, presetMidiControlTextBoxes[i], 573.5f + i * 55.5f, 180.f, 34.f, 15.f);
     }
    //close button
    figmaAutoScale(this, closeButton, 904.f, 18.f, 70.f, 20.f);
}

void SettingsWindow::mouseDown(const MouseEvent& me)
{
    auto bounds = getLocalBounds().toFloat();
    auto cW = bounds.getWidth();
    auto cH = bounds.getHeight();

    auto mousePosition = me.getPosition();
    auto IsMouseInsideBounds = [&](Rectangle<float> boundsToCheck) {
        auto x = boundsToCheck.getX() / figmaWidth * cW;
        auto y = boundsToCheck.getY() / figmaHeight * cH;
        auto w = boundsToCheck.getWidth() / figmaWidth * cW;
        auto h = boundsToCheck.getHeight() / figmaHeight * cH;

        if (Rectangle<int>{ (int)x, (int)y, (int)w, (int)h }.contains(mousePosition))
            return true;
        return false;
        };

    if (tempoStepper.numDisplay.hasKeyboardFocus(true))
        tempoStepper.manuallyTweakTempo();
    
    //Resize 
    if (IsMouseInsideBounds(eightyPercentBounds))
        eightyPercentSizeBtn.triggerClick();
    
    else if (IsMouseInsideBounds(ninetyPercentBounds))
        ninetyPercentSizeBtn.triggerClick();
    
    else if (IsMouseInsideBounds(centPercentBounds))
        centPercentSizeBtn.triggerClick();
    
    else if (IsMouseInsideBounds(oneTwentyPercentBounds))
        oneTwentyPercentSizeBtn.triggerClick();
    
    if (IsMouseInsideBounds(defaultVelocityOnOff))
    {
        bool isEnabled = cgs.state.useDefaultVelocity.load();
        cgs.state.useDefaultVelocity.store(!isEnabled);
        
        velocitySlider.setEnabled(!isEnabled);
        velocitySlider.setInterceptsMouseClicks(!isEnabled, !isEnabled);
        velocitySlider.setAlpha(isEnabled ? 0.5f : 1.0f);
        repaint();
    }
}

void SettingsWindow::updatePluginSize(int resizeIdx)
{
    cgs.pluginSize = resizeIdx;
    cgs.saveGlobalSettings();
}

void SettingsWindow::updateDefaultMode(int modeIdx)
{
    cgs.defaultMode = modeIdx;
    cgs.saveGlobalSettings();
}

void SettingsWindow::updateSkin(int skinIdx)
{
    cgs.skinIdx = skinIdx;
    cgs.saveGlobalSettings();
    cgs.window = 0;
}
    
