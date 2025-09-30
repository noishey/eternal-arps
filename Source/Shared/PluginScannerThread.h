/*
  ==============================================================================

    PluginScannerThread.h
    Created: 5 Nov 2024 4:01:39pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../Processor/SubProcessors/HostManager.h"

class PluginScannerThread : public Thread
{
public:
    PluginScannerThread(HostManager& hostManagerToUse, std::atomic<bool>& loadingPluginToUse, StringArray fileStringsToUse)
        : Thread("PluginScannerThread")
        , hostManager(hostManagerToUse)
        , loadingPlugin(loadingPluginToUse)
        , fileStrings(fileStringsToUse)
    {}
    
    void run() override
    {
        juce::MessageManager::callAsync([&]
        {
            OwnedArray<CustomPluginDescription> typesFound;
            hostManager.synthList.scanAndAddDragAndDroppedFiles (hostManager.getPluginFormatManager(), fileStrings, typesFound);
            juce::Timer::callAfterDelay(1000, [&] { loadingPlugin.store(false); });
        });
    }
    
    HostManager& hostManager;
    std::atomic<bool>& loadingPlugin;
    StringArray fileStrings;
};
