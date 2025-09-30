#include "AuthorizationInput.h"

StringArray RB::getDeviceIdentifiers()
{
    StringArray ids;

#if JUCE_WINDOWS
    File f (File::getSpecialLocation (File::commonApplicationDataDirectory));
#else
    File f (EASY_OBFUS("~"));
#endif

    if (auto num = f.getFileIdentifier())
    {
        ids.add (String::toHexString ((int64) num));
    }
    else
    {
        for (auto& address : MACAddress::getAllAddresses())
            ids.add (address.toString());
    }

    jassert (! ids.isEmpty()); // Failed to create any IDs!
    return ids;
}

String RB::getUniqueMachineID()
{
    auto uniqueID = SystemStats::getUniqueDeviceID();

    auto platform = String::charToString(static_cast<juce_wchar> (OnlineUnlockStatus::MachineIDUtilities::getPlatformPrefix()));

    return platform + MD5((uniqueID + String(EASY_OBFUS("ea12nr")) + platform).toUTF8())
        .toHexString().substring(0, 9).toUpperCase();
}

AuthorizationInput::AuthorizationInput(String usernameToUse, String passwordToUse, String directoryToUse, AuthorzationPurpose purposeToUse)
    : username(std::move(usernameToUse))
    , password(std::move(passwordToUse))
    , directory(std::move(directoryToUse))
    , purpose(purposeToUse)
{
}

AuthorizationInput::AuthorizationInput(StringPairArray params, String directoryToUse, AuthorzationPurpose purposeToUse)
    : directory(std::move(directoryToUse))
    , signUpParams(std::move(params))
    , purpose(purposeToUse)
{
    username = removeSpecialChars(signUpParams.getValue(EASY_OBFUS("email"), "")).removeCharacters(" ");
    password = removeSpecialChars(signUpParams.getValue(EASY_OBFUS("password"), "")).removeCharacters(" ");
}

juce::URL AuthorizationInput::getURL()
{
    return juce::URL(address + directory).withParameters(getUserData());
}

StringPairArray AuthorizationInput::getUserData()
{
    juce::StringPairArray params;

    params.set(EASY_OBFUS("username"), removeSpecialChars(username.removeCharacters(" ")));

    if (purpose != AuthorzationPurpose::ToActivateTrial)
        params.set(EASY_OBFUS("secret"), removeSpecialChars(password));
    
    params.set(EASY_OBFUS("machineId"), RB::getUniqueMachineID());
    params.set(EASY_OBFUS("ip"), getIPAddress().removeCharacters(" "));
    params.set(EASY_OBFUS("plugin"), String(EASY_OBFUS("eternalarps")).removeCharacters(" "));
    params.set(EASY_OBFUS("os"), juce::SystemStats::getOperatingSystemName().removeCharacters(" "));
    params.set(EASY_OBFUS("version"), String(EASY_OBFUS(JucePlugin_VersionString)).removeCharacters(" "));
    params.set(EASY_OBFUS("devicename"), juce::SystemStats::getComputerName().removeCharacters(" "));

    return params;
}

String AuthorizationInput::getIPAddress() { return juce::IPAddress::getLocalAddress().toString(); }
