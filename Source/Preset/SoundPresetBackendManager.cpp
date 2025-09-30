/*
  ==============================================================================

    SoundPresetBackendManager.cpp
    Created: 23 Feb 2024 8:48:50pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include "SoundPresetBackendManager.h"

SoundPresetBackendManager::SoundPresetBackendManager(HostManager& hostManagerToUse)
                                                : Thread(String("soundPresetBackgroundRefresh"))
                                                , hostManager(hostManagerToUse)
                                                , soundPresetTreeA(hostManager.synthList)
                                                , soundPresetTreeB(hostManager.synthList)
                                                , soundPresetRefreshState(TreeState::init)
                                                , guiShouldUseTreeA(false)
{
    startPresetRefresh();
}

void SoundPresetBackendManager::startPresetRefresh()
{
    soundPresetRefreshState = TreeState::shouldRefresh;
    EA::Threads::callAsync([&] { threadStarterAndStateBroadcaster(); });
}


SoundPresetTree& SoundPresetBackendManager::getPresetTree(bool forBackgroundRefresh)
{
    // if the alternate tree is used for main usage, the other tree will be used for background refreshing
    bool result = guiShouldUseTreeA.load();

    if (forBackgroundRefresh)
        result = !result;

    if (result)
        return soundPresetTreeA;

    return soundPresetTreeB;
}


void SoundPresetBackendManager::threadStarterAndStateBroadcaster()
{
    if (soundPresetRefreshState == TreeState::shouldRefresh)
    {
        stateChangeBroadcaster.trigger(); //populateMenu(refresher.getPresetTree());

        startThread(Priority::normal);
        notify();
    }

    else if (soundPresetRefreshState == TreeState::exchangeTrees)
    {
        guiShouldUseTreeA = !(guiShouldUseTreeA.load());
        soundPresetRefreshState = TreeState::refreshComplete;

        stateChangeBroadcaster.trigger(); //treeRefreshCompleted();
    }
}

void SoundPresetBackendManager::timerCallback()
{
    auto& synthList = hostManager.synthList;
    
    if (synthList.refreshExternalPluginListIfNeeded())
        startPresetRefresh();
}

SoundPresetBackendManager::~SoundPresetBackendManager()
{
    stopThread(1000);
}

void SoundPresetBackendManager::run()
{
    while (!threadShouldExit())
    {
        if (soundPresetRefreshState == TreeState::shouldRefresh)
        {
            soundPresetRefreshState = TreeState::refreshing;

            // This synth list will only be called on an async load, lets wait
            auto& status = hostManager.synthList.listStatus;
            while (!refreshingShouldStop() && (status == ListStatus::Refreshing || status == ListStatus::shouldRefresh))
                wait(50);

            getPresetTree(true).refreshAllPresetDirs([&]()->bool { return refreshingShouldStop(); });

            if (!refreshingShouldStop())
            {
                soundPresetRefreshState = TreeState::exchangeTrees;
                EA::Threads::callAsync([&] { threadStarterAndStateBroadcaster(); });
            }
        }
        else
            wait(-1);
    }
}

bool SoundPresetBackendManager::refreshingShouldStop()
{
    wait(1); // Wait for some time to see if some one tells this thread should stop or a new refresh request has been given
    return threadShouldExit() || soundPresetRefreshState != TreeState::refreshing;
}
