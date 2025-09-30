/*
  ==============================================================================

    PreeTreeElement.h
    Created: 3 May 2024 11:57:41am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

//Holds info from preset
struct PreeTreeElement
{
    PreeTreeElement(String nameToUse)
        : name(nameToUse)
    {}

    PreeTreeElement(String nameToUse, String descToUse, String authorToUse, int idToSet, bool isAPreset = true)
        : isPreset(isAPreset)
        , presetId(idToSet)
        , name(nameToUse)
        , description(descToUse)
        , author(authorToUse)
    {}

    bool isPreset = false;
    bool isFav = false;
    int presetId = 0;
    File presetFile;
    String path;
    bool hasSubTree()
    {
        if (subTree.size() > 0)
            return true;
        return false;
    }
    bool elementContainsPreset()
    {
        for (auto& e : subTree)
            if (e.isPreset)
                return true;

        return false;
    }
    String name;
    String description;
    String author;

    EA::Vector<String> tags;

    EA::Vector <PreeTreeElement> subTree;
};
