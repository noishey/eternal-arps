#pragma once
#include <juce_product_unlocking/juce_product_unlocking.h>
#include <ea_common/Security/StringObfuscate.h>

using namespace juce;

namespace RB 
{
    StringArray getDeviceIdentifiers();
    String getUniqueMachineID();
}

enum AuthorzationPurpose
{
    ToRegister,
    ToActivateTrial,
    ToBackgroundCheck,
    ToVersionCheck,
    ToSendCrackedUserData,
};

//A class that contains credentials info and the server request URL information.
struct AuthorizationInput
{
    AuthorizationInput(String usernameToUse, String passwordToUse, String directoryToUse, AuthorzationPurpose purposeToUse);
    AuthorizationInput(StringPairArray params, String addressToUse, AuthorzationPurpose purposeToUse); // only used on Trial SignUp

    juce::URL getURL();
    StringPairArray getUserData();
    static String getIPAddress();
    
    String username, password;

    String const address = EASY_OBFUS("https://www.pitchinnovations.com/");
    String directory;
    StringPairArray signUpParams{};
    
    AuthorzationPurpose purpose;
    
    inline static String removeSpecialChars(String strInput)
    {
        return strInput.removeCharacters(EASY_OBFUS("\n")).removeCharacters(EASY_OBFUS("\t")).removeCharacters(EASY_OBFUS("\r")).removeCharacters(EASY_OBFUS("\v"));
    }
};
