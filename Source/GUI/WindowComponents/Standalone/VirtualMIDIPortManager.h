/*
  ==============================================================================

    VirtualMIDIPortManager.h
    Created: 22 Jan 2023 6:31:10pm
    Author:  Suganthan

  ==============================================================================
*/

#pragma once

#include "BMIDIManager.h"

// An object of this class is sent to CustomAudioProcessorPlayer in which the sendToVirtualMIDIportIfEnabled() function will be called to send its MIDI output data
// The PI::AudioDeviceSelectorComponent is aware of virtualMIDIPortManager and will call useVirtualPort() when user enables the virtual MIDI port
// The VirtualMIDIPortManager::shouldUseVirtualPort value is saved in PluginName.settings

struct VirtualMIDIPortManager
{
    VirtualMIDIPortManager();

    juce::String getMIDIOutPortName() { return name; }

    #if JUCE_MAC || JUCE_IOS

        bool sendToVirtualMIDIportIfEnabled(const juce::MidiBuffer& incomingMidi, double sampleRate)
        {
            if (isVirtualPortAvailableAndShouldBeUsed())
            {
                if (virtualPort->isBackgroundThreadRunning())
                {
                    virtualPort->sendBlockOfMessages(incomingMidi,
                        juce::Time::getMillisecondCounterHiRes(),
                        sampleRate);

                    return true;
                }
                else
                {
                    virtualPort->sendBlockOfMessagesNow(incomingMidi);

                    return true;
                }                
            }

            return false;
        }

    #elif JUCE_WINDOWS        

        bool sendToVirtualMIDIportIfEnabled(const MidiBuffer& buffer, double)
        {
            if (isVirtualPortAvailableAndShouldBeUsed())
            {
                bmidiManager->sendBlockOfMessagesNow(buffer);
                return true;
            }
            
            return false;
        }

    #endif

    void useVirtualPort(bool shouldUse) 
    {
        shouldUseVirtualPort = shouldUse; 
    }

    bool isVirtualPortAvailableAndShouldBeUsed()     
    {
        if (virtualPortCreated)
            return shouldUseVirtualPort;

        return false;
    }

private:
    bool shouldUseVirtualPort = false, virtualPortCreated = false;

    #if JUCE_MAC || JUCE_IOS

        void init()
        {
            virtualPort = juce::MidiOutput::createNewDevice(getMIDIOutPortName());
            
            if (virtualPort != nullptr)
            {
                virtualPortCreated =  true;
                virtualPort->startBackgroundThread();
            }
            else
                virtualPortCreated = false;
        }

        std::unique_ptr<juce::MidiOutput> virtualPort;

    #elif JUCE_WINDOWS

        void init()
        {
            bmidiManager.reset();

            auto temp = std::make_unique<BMIDIManager>(virtualPortCreated, name);

            if (virtualPortCreated)
                bmidiManager = std::move(temp);
        }

        std::unique_ptr<BMIDIManager> bmidiManager;

    #endif

    juce::String name;
};
