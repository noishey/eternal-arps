/*
  ==============================================================================

   This file is part of the JUCE library.
   Copyright (c) 2020 - Raw Material Software Limited

   JUCE is an open source library subject to commercial or open-source
   licensing.

   By using JUCE, you agree to the terms of both the JUCE 6 End-User License
   Agreement and JUCE Privacy Policy (both effective as of the 16th June 2020).

   End User License Agreement: www.juce.com/juce-6-licence
   Privacy Policy: www.juce.com/juce-privacy-policy

   Or: You may also use this code under the terms of the GPL v3 (see
   www.gnu.org/licenses).

   JUCE IS PROVIDED "AS IS" WITHOUT ANY WARRANTY, AND ALL WARRANTIES, WHETHER
   EXPRESSED OR IMPLIED, INCLUDING MERCHANTABILITY AND FITNESS FOR PURPOSE, ARE
   DISCLAIMED.

  ==============================================================================
*/

#pragma once
#include <juce_core/juce_core.h>
#include <juce_audio_processors/juce_audio_processors.h>

using namespace juce;

//==============================================================================
/**
    A small class to represent some facts about a particular type of plug-in.

    This class is for storing and managing the details about a plug-in without
    actually having to load an instance of it.

    A CustomKnownPluginList contains a list of CustomPluginDescription objects.

    @see CustomKnownPluginList

    @tags{Audio}
*/

class CustomPluginDescription : public PluginDescription
{
public:
    //==============================================================================
    CustomPluginDescription() = default;

    CustomPluginDescription (const CustomPluginDescription&) = default;
    CustomPluginDescription (CustomPluginDescription&&) = default;
    
    CustomPluginDescription (PluginDescription&&);
    CustomPluginDescription (PluginDescription&);

    CustomPluginDescription& operator= (const CustomPluginDescription&) = default;
    CustomPluginDescription& operator= (CustomPluginDescription&&) = default;    

    CustomPluginDescription& operator= (const PluginDescription&);
    CustomPluginDescription& operator= (PluginDescription&&);

    PluginDescription getPluginDescription();

    //==============================================================================
    /** Creates an XML object containing these details.

        @see loadFromXml
    */
    std::unique_ptr<XmlElement> createXml() const;

    /** Reloads the info in this structure from an XML record that was previously
        saved with createXML().

        Returns true if the XML was a valid plug-in description.
    */
    bool loadFromXml (const XmlElement& xml);

    void static convertTo(OwnedArray<CustomPluginDescription>& from, OwnedArray<PluginDescription>& to)
    {
        for (auto& desc : from)
        {
            auto toAdd = desc->getPluginDescription();
            to.add(&toAdd);
        }
    }

    void static convertFrom( OwnedArray<PluginDescription>& from, OwnedArray<CustomPluginDescription>& to)
    {
        for (auto& desc : from)
        {
            //CustomPluginDescription newItem = *desc;
            to.add(new CustomPluginDescription(*desc));
        }
    }

    static String getPluginDescSuffix (const CustomPluginDescription& d, int uid);

    bool matchesIdentifierString (const String& identifierString) const;

    String createIdentifierString() const;

private:
    //==============================================================================
    JUCE_LEAK_DETECTOR (CustomPluginDescription)
};
