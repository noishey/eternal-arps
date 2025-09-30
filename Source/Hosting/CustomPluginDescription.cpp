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

#include "CustomPluginDescription.h"

CustomPluginDescription::CustomPluginDescription(PluginDescription&& incoming)
{
    name = std::move(incoming.name);
    descriptiveName = std::move(incoming.descriptiveName);
    pluginFormatName = std::move(incoming.pluginFormatName);
    category = std::move(incoming.category);
    manufacturerName = std::move(incoming.manufacturerName);
    version = std::move(incoming.version);
    fileOrIdentifier = std::move(incoming.fileOrIdentifier);
    lastFileModTime = std::move(incoming.lastFileModTime);
    lastInfoUpdateTime = std::move(incoming.lastInfoUpdateTime);
    deprecatedUid = std::move(incoming.deprecatedUid);
    uniqueId = std::move(incoming.uniqueId);
    isInstrument = std::move(incoming.isInstrument);
    numInputChannels = std::move(incoming.numInputChannels);
    numOutputChannels = std::move(incoming.numOutputChannels);
    hasSharedContainer = std::move(incoming.hasSharedContainer);
}

CustomPluginDescription::CustomPluginDescription(PluginDescription& incoming)
{
    name = incoming.name;
    descriptiveName = incoming.descriptiveName;
    pluginFormatName = incoming.pluginFormatName;
    category = incoming.category;
    manufacturerName = incoming.manufacturerName;
    version = incoming.version;
    fileOrIdentifier = incoming.fileOrIdentifier;
    lastFileModTime = incoming.lastFileModTime;
    lastInfoUpdateTime = incoming.lastInfoUpdateTime;
    deprecatedUid = incoming.deprecatedUid;
    uniqueId = incoming.uniqueId;
    isInstrument = incoming.isInstrument;
    numInputChannels = incoming.numInputChannels;
    numOutputChannels = incoming.numOutputChannels;
    hasSharedContainer = incoming.hasSharedContainer;
}


CustomPluginDescription& CustomPluginDescription::operator=(const PluginDescription& incoming)
{
    name = incoming.name;
    descriptiveName = incoming.descriptiveName;
    pluginFormatName = incoming.pluginFormatName;
    category = incoming.category;
    manufacturerName = incoming.manufacturerName;
    version = incoming.version;
    fileOrIdentifier = incoming.fileOrIdentifier;
    lastFileModTime = incoming.lastFileModTime;
    lastInfoUpdateTime = incoming.lastInfoUpdateTime;
    deprecatedUid = incoming.deprecatedUid;
    uniqueId = incoming.uniqueId;
    isInstrument = incoming.isInstrument;
    numInputChannels = incoming.numInputChannels;
    numOutputChannels = incoming.numOutputChannels;
    hasSharedContainer = incoming.hasSharedContainer;

    return *this;
}

CustomPluginDescription& CustomPluginDescription::operator=(PluginDescription&& incoming)
{
    name = std::move(incoming.name);
    descriptiveName = std::move(incoming.descriptiveName);
    pluginFormatName = std::move(incoming.pluginFormatName);
    category = std::move(incoming.category);
    manufacturerName = std::move(incoming.manufacturerName);
    version = std::move(incoming.version);
    fileOrIdentifier = std::move(incoming.fileOrIdentifier);
    lastFileModTime = std::move(incoming.lastFileModTime);
    lastInfoUpdateTime = std::move(incoming.lastInfoUpdateTime);
    deprecatedUid = std::move(incoming.deprecatedUid);
    uniqueId = std::move(incoming.uniqueId);
    isInstrument = std::move(incoming.isInstrument);
    numInputChannels = std::move(incoming.numInputChannels);
    numOutputChannels = std::move(incoming.numOutputChannels);
    hasSharedContainer = std::move(incoming.hasSharedContainer);

    return *this;
}

PluginDescription CustomPluginDescription::getPluginDescription()
{
    return PluginDescription(*this);
}

std::unique_ptr<XmlElement> CustomPluginDescription::createXml() const
{
    auto e = std::make_unique<XmlElement> ("PLUGIN");

    e->setAttribute ("name", name);

    if (descriptiveName != name)
        e->setAttribute ("descriptiveName", descriptiveName);

    e->setAttribute ("format", pluginFormatName);
    e->setAttribute ("category", category);
    e->setAttribute ("manufacturer", manufacturerName);
    e->setAttribute ("version", version);
    e->setAttribute ("file", fileOrIdentifier);
    e->setAttribute ("uniqueId", String::toHexString (uniqueId));
    e->setAttribute ("isInstrument", isInstrument);
    e->setAttribute ("fileTime", String::toHexString (lastFileModTime.toMilliseconds()));
    e->setAttribute ("infoUpdateTime", String::toHexString (lastInfoUpdateTime.toMilliseconds()));
    e->setAttribute ("numInputs", numInputChannels);
    e->setAttribute ("numOutputs", numOutputChannels);
    e->setAttribute ("isShell", hasSharedContainer);        

    return e;
}

bool CustomPluginDescription::loadFromXml (const XmlElement& xml)
{
    if (xml.hasTagName ("PLUGIN"))
    {
        name                = xml.getStringAttribute ("name");
        descriptiveName     = xml.getStringAttribute ("descriptiveName", name);
        pluginFormatName    = xml.getStringAttribute ("format");
        category            = xml.getStringAttribute ("category");
        manufacturerName    = xml.getStringAttribute ("manufacturer");
        version             = xml.getStringAttribute ("version");
        fileOrIdentifier    = xml.getStringAttribute ("file");
        isInstrument        = xml.getBoolAttribute ("isInstrument", false);
        lastFileModTime     = Time (xml.getStringAttribute ("fileTime").getHexValue64());
        lastInfoUpdateTime  = Time (xml.getStringAttribute ("infoUpdateTime").getHexValue64());
        numInputChannels    = xml.getIntAttribute ("numInputs");
        numOutputChannels   = xml.getIntAttribute ("numOutputs");
        hasSharedContainer  = xml.getBoolAttribute ("isShell", false);

        //deprecatedUid       = xml.getStringAttribute ("uid").getHexValue32();
        uniqueId            = xml.getStringAttribute ("uniqueId", "0").getHexValue32();

        return true;
    }

    return false;
}

String CustomPluginDescription::getPluginDescSuffix(const CustomPluginDescription&, int uid)
{
    return "-" + String::toHexString (uid);
}

bool CustomPluginDescription::matchesIdentifierString (const String& identifierString) const
{
    return identifierString.endsWithIgnoreCase (getPluginDescSuffix(*this, uniqueId));
}

String CustomPluginDescription::createIdentifierString() const
{
    return pluginFormatName + "-" + name + getPluginDescSuffix(*this, uniqueId);
}
