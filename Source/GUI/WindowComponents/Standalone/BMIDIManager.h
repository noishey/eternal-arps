/*
  ==============================================================================

    BMIDIManager.h
    Created: 12 Feb 2022 11:25:32am
    Author:  Suganthan

  ==============================================================================
*/

#pragma once

#include <juce_core/juce_core.h>
#include <juce_audio_basics/juce_audio_basics.h>

#if JUCE_WINDOWS
#include <bmidilib2.h>

#ifdef TARGET_WIN
#ifndef _CRT_SECURE_NO_WARNINGS
    #define _CRT_SECURE_NO_WARNINGS
#endif
#include <windows.h>
#include <bmidilib_unlock.h>
#endif

#include <time.h> // nanosleep()
#include <ea_common/Security/StringObfuscate.h>

using namespace juce;

class BMIDIManager
{
public:
    BMIDIManager(bool& virtualPortCreated, juce::String vPortStrToUse);
    //~BMIDIManager();

    File bmidiPortinstall = File::getSpecialLocation(File::commonApplicationDataDirectory).getChildFile(EASY_OBFUS("Bome Software\\Bome Virtual MIDI\\apps\\portinstall.exe"));

    // Func declarations
    int connect();
    int disconnect();

    void sendBlockOfMessagesNow(const MidiBuffer& buffer);

    void sleepMillis(unsigned int millis);
    void printPorts();
    void BMTRACE(juce::String, ... );

private:
    // constants

    // The BMIDI port name (as it appears in other MIDI programs)
    const juce::String vPortStr;

    BMIDI_HANDLE handle = NULL;    

    // The App ID. Change this for your application!
    // See the BMIDI documentation for more information.
    const BChar* APP_ID = EASY_OBFUS("pitchinnovations");

};

#endif

