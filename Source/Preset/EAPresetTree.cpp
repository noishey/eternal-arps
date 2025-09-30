/*
  ==============================================================================

    EAPresetTree.cpp
    Created: 19 May 2023 5:01:56pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "EAPresetTree.h"
#include <ea_presets/Preset/PresetManager.h>

EAPresetTree::EAPresetTree(Base& baseToUse)
    : base(baseToUse)
    , dirs(base.getPresetsDirs())
    , getPresetDesc([&](File file) -> std::unique_ptr<Description> { return getPresetIfCompatible(file); })
{
}

void EAPresetTree::refreshAllPresetDirs(std::function<bool()> scanShouldStop)
{
    currentSelectedId = -4;

    children.clear();
    menu.clear();
    treeSize = 0;

    for (auto& dir : dirs)
    {
        if(scanShouldStop())
            break;

        children.create(base.getInfo(), dir.second, treeSize, currentSelectedId, menu, getPresetDesc, scanShouldStop);
    }
}

Description EAPresetTree::getPreset(int index)
{
    for (auto& child : children)
    {
        auto descs = child.getDescriptions();

        for (auto& desc : descs)
        {
            if(desc.index == index)
                return desc;
        }
    }

    return Description(File());
}

std::unique_ptr<Description> EAPresetTree::getPresetIfCompatible(File file)
{
    XmlDocument xmlFile(file);

    if (auto xml = xmlFile.getDocumentElement())
    {
        if (xml->hasTagName("Tree"))
        {
            auto* presetInfo = xml->getChildByName("Info");
            auto desc = std::make_unique<Description>();

            EA::Serializing::TreeLoader s(ValueTree::fromXml(*presetInfo));
            serializeObject(desc->info, s);

            if(base.isCompatible(desc->info))
                return desc;
        }
    }

    return nullptr;
}

void EAPresetTree::loadIndex(int index)
{
    currentSelectedId = index;

    Description presetToLoad = getPreset(index);
    EA::Presets::Helpers::loadFile(base, presetToLoad);
    base.getInfo().setLastSelectedFile(presetToLoad.file);
}

Descriptions EAPresetTree::getDescriptions()
{
    Descriptions descs;

    for (auto& child : children)
        descs.addFrom(child.getDescriptions());

    return descs;
}
