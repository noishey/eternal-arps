#pragma once
#include "AuthorizationInput.h"
#include <ea_common/Security/StringObfuscate.h>

//Enum class that is returned by the `NetworkAuthorization` and is only used for returning the corresponding replies.
enum class AuthResultType
{
    Success,
    Trial,
    MaxActivations,
    Expired,
    ParsingFailed,
    ServerConnectionFailed,
    InAppropriateResult,
    InternetDown,
    WrongCredentials,
    InActivateSerialKey,
    InappropriateMessage,
    Deactivated,
    WrongOfflineResponseCode,
};

struct AuthorizationOutput
{
    explicit AuthorizationOutput(String usernameToUse, String passwordToUse)
    : username(usernameToUse)
    , password(passwordToUse)
    {
    }
    
    String activeDevices = EASY_OBFUS("0");
    String totalActivationsAvailable  = EASY_OBFUS("0");
    String latestVersion  = EASY_OBFUS("1.0.0");
    
    int trialDaysLeft = 0;
    
    bool shouldShowActivationCountWindow = false;
    
    AuthResultType result = AuthResultType::InappropriateMessage;
    
    String username = "";
    String password = "";
};

//A class responsible for connecting with the server with the credentials, parses the reply and returns the result with corresponding AuthResultType object.
class NetworkAuthorization
    : public juce::Thread
    , public juce::AsyncUpdater
{
public:
    NetworkAuthorization(AuthorizationInput infoToUse, std::function<void(AuthorizationOutput)> resultFuncToUse);
    ~NetworkAuthorization() override;
    
private:
    
    void handleAsyncUpdate() override { resultFunc(savedOutput); }
    void run() override;

    AuthorizationOutput getResult(const String& textResult);
    
    String createConnection(const juce::URL& url);
    bool isGoogleLoading();
    
    AuthorizationInput input;
    AuthorizationOutput savedOutput;
    
    std::function<void(AuthorizationOutput)> resultFunc;
};
