/*
  ==============================================================================

    PluginFonts.cpp
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "PluginFonts.h"

namespace Custom
{

    juce::Font Fonts::getFont(const void* data, const int size)
    {
        return FontManager::getInstance()->getOrCreateFont(data, size);
    }

    juce::Font Fonts::getFontWithSize(const void* data, const int size, float height)
    {
        auto font = getFont(data, size);
        font.setHeight(height);

        return font;
    }

    // Jet Brains Mono
    juce::Font Fonts::jetBrainsRegular(float fontSize, EA::Binaries::BinaryInfo data) { return getFontWithSize(data.data, data.size, fontSize); }
    juce::Font Fonts::jetBrainsBold(float fontSize, EA::Binaries::BinaryInfo data) { return getFontWithSize(data.data, data.size, fontSize); }
    juce::Font Fonts::jetBrainsLight(float fontSize, EA::Binaries::BinaryInfo data) { return getFontWithSize(data.data, data.size, fontSize); }

    // Satoshi
    juce::Font Fonts::satoshiRegular(float fontSize, EA::Binaries::BinaryInfo data) { return getFontWithSize(data.data, data.size, fontSize); }
    juce::Font Fonts::satoshiLight(float fontSize, EA::Binaries::BinaryInfo data) { return getFontWithSize(data.data, data.size, fontSize); }
    juce::Font Fonts::satoshiBold(float fontSize, EA::Binaries::BinaryInfo data) { return getFontWithSize(data.data, data.size, fontSize); }
    juce::Font Fonts::satoshiMedium(float fontSize, EA::Binaries::BinaryInfo data) { return getFontWithSize(data.data, data.size, fontSize); }
}
