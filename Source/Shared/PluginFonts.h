/*
  ==============================================================================

    PluginFonts.h
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <ea_common/ea_common.h>
#include <juce_graphics/juce_graphics.h>
#include "../JUCE User Modules/pi_gui/GeneralUtilities/FontManager.h"

namespace Custom
{
    using EA::Binaries::getResource;

    struct Fonts
    {
        static juce::Font getFont(const void* data, const int size);
        static juce::Font getFontWithSize(const void* data, const int size, float height);

        //Jet Brains Mono
        static juce::Font jetBrainsRegular(float fontSize = 15.f, EA::Binaries::BinaryInfo data = getResource("JetBrainsMono-Regular.ttf")); 
        static juce::Font jetBrainsBold(float fontSize = 15.f, EA::Binaries::BinaryInfo data = getResource("JetBrainsMono-Bold.ttf"));
        static juce::Font jetBrainsLight(float fontSize = 15.f, EA::Binaries::BinaryInfo data = getResource("JetBrainsMono-Light.ttf"));

        //Satoshi
        static juce::Font satoshiRegular(float fontSize = 15.f, EA::Binaries::BinaryInfo data = getResource("Satoshi-Regular.ttf"));
        static juce::Font satoshiLight(float fontSize = 15.f, EA::Binaries::BinaryInfo data = getResource("Satoshi-Light.ttf"));
        static juce::Font satoshiBold(float fontSize = 15.f, EA::Binaries::BinaryInfo data = getResource("Satoshi-Bold.ttf"));
        static juce::Font satoshiMedium(float fontSize = 15.f, EA::Binaries::BinaryInfo data = getResource("Satoshi-Medium.ttf"));
    };
}
