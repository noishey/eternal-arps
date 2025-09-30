/*
  ==============================================================================

    BMIDIManager.cpp
    Created: 12 Feb 2022 11:25:32am
    Author:  Suganthan

  ==============================================================================
*/

#include "BMIDIManager.h"
#include <ea_common/Security/StringObfuscate.h>

#if JUCE_WINDOWS

BMIDIManager::BMIDIManager(bool& virtualPortCreated, juce::String vPortStrToUse) : vPortStr(vPortStrToUse)
{	
	/*if (bmidiPortinstall.existsAsFile())
	{
		virtualPortCreated = false;
		bmidiPortinstall.startAsProcess("-addInOut \"pitchinnovations\" \"" + vPortStrToUse + "\" \"" + vPortStrToUse + "\"");
	}*/

    if(connect() == 0)
		virtualPortCreated = true;
	else 
		virtualPortCreated = false;
}

int BMIDIManager::connect()
{
	BMIDI_RESULT res;	
	
#ifdef TARGET_WIN
	// unlock the DLL.
	// Note: unlocking happens asynchronously. It usually takes just a millisecond, but depending on 
	// current CPU and RAM usage and number of CPU cores, it could theoretically take up to 1 second.
	// Only BMIDI_Connect() requires the unlocked state, all other BMIDI_* functions also work without
	// unlock. If BMIDI_Connect() fails because it's not unlocked, it returns BMIDI_ERROR_INVALID_PARAM.
	BMIDI_UNLOCK_init();
	// give unlock some time
	sleepMillis(1);
#endif

	juce::String message = vPortStr;
	message << EASY_OBFUS("Starting the standalone MIDI port\n");

    BMTRACE(message);
    
    //
	// verify driver
	//
	if (!BMIDI_isLibAvailable())
	{
		// this can only happen on Windows
		BMTRACE(EASY_OBFUS("ERROR: bmidilib2.dll is not available. Please run the BMIDI installer first.\n"));
		return 1;
	}
	if (!BMIDI_IsBusInstalled())
	{
		// this can only happen on Windows
		BMTRACE(EASY_OBFUS("ERROR: BMIDI bus is not installed. Please run the BMIDI installer first.\n"));
		return 2;
	}
	
	BMTRACE(EASY_OBFUS("- version 0x%08X, driver version 0x%08X\n\n"), BMIDI_GetVersion(), BMIDI_GetDriverVersion());
	
	//
	// get/add demo port
	//

	const BChar* PORT_NAME = vPortStr.toRawUTF8();

	BInt32 portIndex = BMIDI_GetPortIndexByName(APP_ID, PORT_NAME);
	if (portIndex < 0)
	{
		//
		// Add demo port
		//
		BMTRACE(EASY_OBFUS("Adding IN port: \"%s\"\n"), PORT_NAME);
		// NOTE: this is an asynchronous operation!
		res = BMIDI_AddPort(APP_ID, PORT_NAME, NULL, &portIndex);
		if (res != BMIDI_SUCCESS)
		{
			BMTRACE(EASY_OBFUS("ERROR: BMIDI_AddPort(): %s\n"), BMIDI_GetErrorString(res));
			return 3;
		}
	}
	else
	{
		message = vPortStr;
		message << EASY_OBFUS("MIDI Port already exists.\n");

		BMTRACE(message);
	}
    
	// dump all BMIDI ports in the system
	printPorts();
	
	//
	// connect to port
	//

	// retry up to 60 times (allow Windows to take up to 30 seconds)
	//
	// note: On Windows, typical time is 2 seconds from BMIDI_AddPort() to BMIDI_Connect() to succeed.
	//       If a port with that name had been added and removed before, it's merely 10milliseconds.
	for (int i = 0; i < 60; i++)
	{
		res = BMIDI_Connect(APP_ID, portIndex, BMIDI_IN, NULL, NULL, &handle);
		
		if ((res == BMIDI_ERROR_PORT_DOES_NOT_EXIST) || (res == BMIDI_UNKNOWN_ERROR_IO))
		{
			// note: On Windows, port creation is handled by the Windows driver installation,
			//       so it's possible that BMIDI reports existence (the private port), but
			//       Windows has not finished installing the public port. In that case,
			//       BMIDI_Connect() will return BMIDI_ERROR_PORT_DOES_NOT_EXIST.

			// check if the internal port still exists
			portIndex = BMIDI_GetPortIndexByName(APP_ID, PORT_NAME);
			if (portIndex < 0)
			{
				BMTRACE(EASY_OBFUS("ERROR: port got removed externally.\n"));
				break;
			}

			// sleep half a second to give Windows time to install the driver
			if (i == 0)
			{
				BMTRACE(EASY_OBFUS("waiting for public port to exist...\n"));
			}
			sleepMillis(500);
		}
		else if (res == BMIDI_ERROR_INVALID_PARAM)
		{
			// this can have different reasons, but it is possible that BMIDI_unlock()
			// has not yet completed. So, wait for a bit.
			sleepMillis(20);
		}
		else
		{
			break;
		}
	}

#ifdef TARGET_WIN
	// release the unlocker (to prevent memory leak)
	// Note that BMIDI_UNLOCK_release() can be called as often as you like after BMIDI_Connect().
	BMIDI_UNLOCK_release();
#endif

	/*
	if (res != BMIDI_SUCCESS)
	{
		BMTRACE(EASY_OBFUS("ERROR: BMIDI_Connect() error %d: %s\n"), res, BMIDI_GetErrorString(res));
		BMIDI_RemovePort(APP_ID, portIndex);
		return 4;
	}

	//
	// Send data to BMIDI Private STANDALONE port (IN direction)
	BMTRACE(EASY_OBFUS("Sending 2 short messages...\n");
	// NOTE ON
	BByte noteOn[] = { 0x90, 0x40, 0x7F };
	res = BMIDI_Send(handle, noteOn, 3);
	if (res != BMIDI_SUCCESS) BMTRACE(EASY_OBFUS("ERROR: BMIDI_Send(): %s\n"), BMIDI_GetErrorString(res));
	sleepMillis(200);
	BByte noteOff[] = { 0x80, 0x40, 0x40 };
	res = BMIDI_Send(handle, noteOff, 3);
	if (res != BMIDI_SUCCESS) BMTRACE("ERROR: BMIDI_Send(): %s.\n"), BMIDI_GetErrorString(res));	*/
	
	return 0;
}

int BMIDIManager::disconnect()
{
	const BChar* PORT_NAME = vPortStr.toRawUTF8();

    BMTRACE(EASY_OBFUS("\nDisconnecting...\n"));
	BMIDI_RESULT res = BMIDI_Disconnect(handle, BMIDI_INOUT);
	if (res != BMIDI_SUCCESS) BMTRACE(EASY_OBFUS("ERROR: BMIDI_Disconnect(): %s\n"), BMIDI_GetErrorString(res));

	String message = EASY_OBFUS("Removing ");
	message << vPortStr <<'\n';

	BMTRACE(message);
	// make sure we have the current port index (*might* change)
	BInt32 removePortIndex = BMIDI_GetPortIndexByName(APP_ID, PORT_NAME);
	res = BMIDI_RemovePort(APP_ID, removePortIndex);
	if (res != BMIDI_SUCCESS) BMTRACE(EASY_OBFUS("ERROR: BMIDI_RemovePort(): %s\n"), BMIDI_GetErrorString(res));

	return 0;
}

void BMIDIManager::sendBlockOfMessagesNow(const MidiBuffer& buffer)
{
	for (const auto metadata : buffer)
	{
		MidiMessage message = metadata.getMessage();
		
		unsigned char* converted = (unsigned char*) message.getRawData();

#if JUCE_DEBUG
		auto res = BMIDI_Send(handle, converted, message.getRawDataSize());		
		if (res != BMIDI_SUCCESS)
			BMTRACE(EASY_OBFUS("ERROR: BMIDI_Send(): %s\n"), BMIDI_GetErrorString(res));
#else 
		BMIDI_Send(handle, converted, message.getRawDataSize());
#endif
	}
}

// _________________________________________________________

void BMIDIManager::sleepMillis(unsigned int millis)
{
#ifdef TARGET_WIN
	Sleep(millis);
#else
	struct timespec time;
	time.tv_sec = millis / 1000;
	time.tv_nsec = (millis % 1000) * 1000000;
	nanosleep (&time, 0);
#endif
}

// _________________________________________________________

void BMIDIManager::printPorts()
{
	// dump all ports from all App ID's
	const BChar* APP_ID_ALL = "";
	BMTRACE(EASY_OBFUS("\n------------ BMIDI port dump  ------------\n"));

	int portCount = BMIDI_GetPortCount(APP_ID_ALL);
	if (portCount == 0)
	{
		BMTRACE(EASY_OBFUS("No BMIDI ports exist.\n"));
	}

	for (int i = 0; i< portCount; i++)
	{
		BMIDI_PORT_INFO portInfo;
		BMIDI_RESULT res;

		res = BMIDI_GetPortInfo(APP_ID_ALL, i, &portInfo);
		if (res != BMIDI_SUCCESS)
		{
			BMTRACE(EASY_OBFUS("WARNING: Unable to get port #%d info: %s\n"), i, BMIDI_GetErrorString(res));
			continue;
		}

		BMTRACE(EASY_OBFUS("Port #%d: \n"), i);
		if (portInfo.dir != BMIDI_OUT)
		{
			BMTRACE(EASY_OBFUS("  Input name : %s\n"), portInfo.inputPortName);
		}
		if (portInfo.dir != BMIDI_IN)
		{
			BMTRACE(EASY_OBFUS("  Output name: %s\n"), portInfo.outputPortName);
		}
		BMTRACE(EASY_OBFUS("  App ID     : %s\n"), portInfo.appID);
		BMTRACE(EASY_OBFUS("  Port ID    : %s\n"), portInfo.portID);

		if (i < portCount - 1)
		{
			BMTRACE(EASY_OBFUS("\n"));
		}
	}

	BMTRACE(EASY_OBFUS("------------ End of BMIDI port dump ------------\n"));
}

// _________________________________________________________

void BMIDIManager::BMTRACE(juce::String output, ...)
{
	DBG("BMIDI: " + output);
}

#endif
