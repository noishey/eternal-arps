/*=============================================================================

    SoundPresetBackendManager.h
    Created: 23 Feb 2024 8:48:50p
    Author:  Pitch Innovation

  =============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "../Processor/SubProcessors/HostManager.h"
#include "SoundPreset.h"
#include "SoundPresetTree.h"

struct SoundPresetBackendManager : public Thread
{
    SoundPresetBackendManager(HostManager& hostToUse);
    ~SoundPresetBackendManager() override;
    
    HostManager& hostManager;
    std::array<SoundPreset, 2> soundPresets
    {
        SoundPreset{hostManager, 0},
        SoundPreset{hostManager, 1},
    };
    
    SoundPresetTree soundPresetTreeA;
    SoundPresetTree soundPresetTreeB;
    std::atomic<TreeState> soundPresetRefreshState;
    std::atomic<bool> guiShouldUseTreeA;
    
    void run() override;
    void timerCallback();
    
    bool refreshingShouldStop();
    
    SoundPresetTree& getPresetTree(bool forBackgroundRefresh = false);
    void threadStarterAndStateBroadcaster();
    
    void startPresetRefresh();
    
    EA::Events::Broadcaster stateChangeBroadcaster;
    
    EA::Events::SharedTimerClient timer { [&] { timerCallback(); } };
};
