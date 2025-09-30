/*
  ==============================================================================

    SettingsWindow.h
    Created: 25 Jul 2023 12:13:44pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"
#include "../../Shared/PluginFonts.h"
#include "../../Shared/AnimatedToggleButton.h"
#include "Stepper.h"
#include "../../Shared/RadioButton.h"
#include "../../PluginProcessor.h"
#include "SettingsWindowUtils.h"

//==============================================================================

class SettingsWindow : public juce::Component
{
public:
    SettingsWindow(CommonGUIState& cgsToUse);

    void paint(juce::Graphics&) override;
    void resized() override;
    void mouseDown(const MouseEvent&) override;
    
    void updatePluginSize(int resizeIdx);
    void updateDefaultMode(int modeIdx);
    void updateSkin(int skinIdx);
    
    constexpr static float figmaWidth = 988.f;
    constexpr static float figmaHeight = 579.f;

    
    enum RadioButtonIds
    {
        skinButtons = 1001,
        tempo = 1002,
        sizePercent = 1003,
        defaultMode = 1004
    };

private:
    CommonGUIState& cgs;
    LookAndFeel_V3 lnf;
    PI::LockedLabel settingsLabel;

    //Tempo
    PI::LockedLabel tempoLabel;
    PI::LockedLabel tempoExternalLabel;
    RadioButton tempoExternalButton;
    PI::LockedLabel tempoInternalLabel;
    RadioButton tempoInternalButton;
    TempoStepper tempoStepper;

    //Skin
    PI::LockedLabel chooseSkinLabel;

    PI::LockedLabel skin1Label;
    RadioButton skin1Button;
    
    PI::LockedLabel skin2Label;
    RadioButton skin2Button;
    
    //deafault mode
    PI::LockedLabel defaultModeLabel;
    PI::LockedLabel triggerLabel;
    RadioButton triggerButton;
    PI::LockedLabel liveLabel;
    RadioButton liveButton;
    
    //Plugin Size
    PI::LockedLabel resizeLabel;
    RadioButton eightyPercentSizeBtn;
    RadioButton ninetyPercentSizeBtn;
    RadioButton centPercentSizeBtn;
    RadioButton oneTwentyPercentSizeBtn;

    //Split
    PI::LockedLabel splitLabel;
    TextEditor splitPointTextBox;
    
    //Key switch text boxes
    PI::LockedLabel keySwitchLabel;
    TextEditor presetMidiControlTextBoxes[5];
    
    //Arp settings
    PI::LockedLabel modWheeelAssignLabel;
    CCControlSel modWheelAssignMenu;
    PI::LockedLabel defaultVelocityLabel;
    DefaultVelocitySlider velocitySlider;
    
    PI::InstantImage modWheelIcon;
    PI::InstantImage velocityIcon;

    Rectangle<float> eightyPercentBounds{ 33.f, 221.f, 82.f, 34.f };
    Rectangle<float> ninetyPercentBounds{ 119.f, 221.f, 82.f, 34.f };
    Rectangle<float> centPercentBounds{ 205.f, 221.f, 82.f, 34.f };
    Rectangle<float> oneTwentyPercentBounds{ 291.f, 221.f, 82.f, 34.f };
    
    Rectangle<float> defaultVelocityOnOff{742.5f, 504.f, 13.f, 13.f};

    //Close Button
    SettingsCloseButton closeButton;

    Path arpsIcon = Drawable::parseSVGPath(EASY_OBFUS("M4.24264 0L8.48528 4.24264L4.24264 8.48528L0 4.24264L4.24264 0Z M4.24264 11L7.07107 13.8284L4.24264 16.6569L1.41421 13.8284L4.24264 11Z M12.2427 13L15.7782 16.5355L12.2427 20.0711L8.70714 16.5355L12.2427 13Z M12.2427 5L15.0711 7.82843L12.2427 10.6569L9.41425 7.82843L12.2427 5Z"));
    Path tempoIcon = Drawable::parseSVGPath(EASY_OBFUS("M11.1149 6.14069L10.5749 3.71369C10.4825 3.29851 10.2513 2.92722 9.91951 2.66112C9.5877 2.39502 9.17507 2.25 8.74974 2.25C8.3244 2.25 7.91177 2.39502 7.57996 2.66112C7.24815 2.92722 7.01698 3.29851 6.92461 3.71369L4.65586 13.9242C4.60712 14.1434 4.60824 14.3708 4.65914 14.5896C4.71004 14.8084 4.80942 15.0129 4.94994 15.1881C5.09046 15.3634 5.26854 15.5048 5.47103 15.602C5.67352 15.6992 5.89525 15.7497 6.11986 15.7497H11.3804C11.605 15.7497 11.8267 15.6992 12.0292 15.602C12.2317 15.5048 12.4098 15.3634 12.5503 15.1881C12.6908 15.0129 12.7902 14.8084 12.8411 14.5896C12.892 14.3708 12.8931 14.1434 12.8444 13.9242L12.4514 12.1564M8.75011 13.4997L15.5001 3.74969M14.7501 3.74969C14.7501 3.9486 14.8291 4.13937 14.9698 4.28002C15.1104 4.42067 15.3012 4.49969 15.5001 4.49969C15.699 4.49969 15.8898 4.42067 16.0304 4.28002C16.1711 4.13937 16.2501 3.9486 16.2501 3.74969C16.2501 3.55078 16.1711 3.36001 16.0304 3.21936C15.8898 3.07871 15.699 2.99969 15.5001 2.99969C15.3012 2.99969 15.1104 3.07871 14.9698 3.21936C14.8291 3.36001 14.7501 3.55078 14.7501 3.74969Z"));
    Path splitPointIcon = Drawable::parseSVGPath(EASY_OBFUS("M12.75 0.250669H2.25C1.425 0.250669 0.75 0.925669 0.75 1.75067V12.2507C0.75 13.0757 1.425 13.7507 2.25 13.7507H12.75C13.575 13.7507 14.25 13.0757 14.25 12.2507V1.75067C14.25 0.925669 13.575 0.250669 12.75 0.250669ZM9.5 8.87567H9.1875V12.2507H8.25V13.7507H6.75V12.2507H5.8125V8.87567L5.5 9.00067C5.9125 9.00067 5.8125 9.28817 5.8125 8.87567V0.25L6.75 0.250669H9.1875V8.5C9.1875 8.9125 9.0875 8.87567 9.5 8.87567ZM2.25 1.75067H3.75V8.12567C3.75 8.53817 4.0875 8.87567 4.5 8.87567H4.6875V12.2507H2.25V1.75067ZM12.75 12.2507H10.3125V8.87567H10.5C10.9125 8.87567 11.25 8.53817 11.25 8.12567V1.75067H12.75V12.2507Z"));
    Path powerIcon = Drawable::parseSVGPath(EASY_OBFUS("M5.594 3.29791C5.66206 3.26915 5.72378 3.22727 5.77566 3.17466C5.82753 3.12204 5.86853 3.05973 5.89631 2.99127C5.9241 2.92281 5.93813 2.84954 5.93761 2.77566C5.93708 2.70178 5.92201 2.62872 5.89325 2.56066C5.86449 2.49261 5.82261 2.43088 5.76999 2.37901C5.71738 2.32714 5.65506 2.28614 5.5866 2.25835C5.51814 2.23056 5.44488 2.21653 5.371 2.21706C5.29711 2.21758 5.22406 2.23265 5.156 2.26141C3.83104 2.82076 2.70044 3.75839 1.90563 4.957C1.11083 6.15561 0.687115 7.56198 0.6875 9.00016C0.6875 13.0389 3.96125 16.3127 8 16.3127C12.0388 16.3127 15.3125 13.0389 15.3125 9.00016C15.3129 7.56198 14.8892 6.15561 14.0944 4.957C13.2996 3.75839 12.169 2.82076 10.844 2.26141C10.7759 2.23265 10.7029 2.21758 10.629 2.21706C10.5551 2.21653 10.4819 2.23056 10.4134 2.25835C10.3449 2.28614 10.2826 2.32714 10.23 2.37901C10.1774 2.43088 10.1355 2.49261 10.1068 2.56066C10.078 2.62872 10.0629 2.70178 10.0624 2.77566C10.0619 2.84954 10.0759 2.92281 10.1037 2.99127C10.1315 3.05973 10.1725 3.12204 10.2243 3.17466C10.2762 3.22727 10.3379 3.26915 10.406 3.29791C11.7204 3.85435 12.802 4.84792 13.4679 6.11039C14.1337 7.37286 14.3428 8.82665 14.0597 10.2256C13.7766 11.6245 13.0188 12.8826 11.9145 13.7869C10.8102 14.6912 9.42729 15.186 8 15.1877C6.57132 15.1886 5.18633 14.6951 4.08015 13.7909C2.97397 12.8868 2.21476 11.6277 1.9314 10.2274C1.64804 8.82709 1.85798 7.37188 2.5256 6.10878C3.19322 4.84568 4.27736 3.85252 5.594 3.29791Z M7.3 1.2C7.3 0.8134 7.6134 0.5 8 0.5C8.3866 0.5 8.7 0.813401 8.7 1.2V8.8C8.7 9.1866 8.3866 9.5 8 9.5C7.6134 9.5 7.3 9.1866 7.3 8.8V1.2Z"));
    
    Path crossIcon = Drawable::parseSVGPath(EASY_OBFUS("M8.5 1.5L1.5 8.5M1.5 1.5L8.5 8.5"));

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SettingsWindow)
};
