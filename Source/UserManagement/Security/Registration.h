#pragma once
#include "JuceHeader.h"
#include "NetworkAuthorization.h"
#include "FileManager.h"
#include "KeyGen.h"
#include "../../Shared/State.h"
#include <Access/Uplink.h>

//Enum class that represents what the current status of the authorization.
enum class AuthStatus
{
    Succeded,
    FullVersionAvailable,
    ServerConnectionFailed,
    ParsingFailed,
    InAppropriateResult,
    InternetDown,
    WorkingMain,
    WorkingTrial,
    TrialEnded,
    MaxActivations,
    Trial,
    InappropriateMessage,
    WrongCredentials,
    InActivateSerialKey,
    WrongTrialCredentials,
    Deactivated,
    WrongOfflineResponseCode,
};

enum class BeatPortAuthStatus
{
    Success,
    FailureManagerAppNotFound,
    FailureNotLoggedIn,
    FailureNoActiveLicense,
    FailureCheckManagerApp,
    FailureDeveloperError,
    FailureOtherError,
    FailureToFindPayload,
    FailureVerifyClientSide
};

enum class AuthType
{
    PitchInnovations,
    BeatPort
};

using AuthCallback = std::function<void(AuthStatus)>;

// 
class Registration
{
public:
    explicit Registration(State&);

    void attemptToRegister(const juce::String& username, const juce::String& password);
    void attemptToActivateTrial(const juce::String& username, const juce::String& password = "");
    bool attemptToRegisterOffline(const String& responseCode);

    // Returns 443 as successfull call otherwise, unsuccessfull
    int attemptToPeriodicCheck();
    void sendCrackedUserDataToServer();
    void deRegisterAndLogOut();
    bool absurdFunctionCalledTwiceForConfusingHackers();
    
    void sendSessionDataToServer();

    // Called only on AuthStatus::Sucess
    void setSuccessRegCallback(std::function<void(AuthorizationOutput)> regCallbackToUse) {  createPluginWindowCb = std::move(regCallbackToUse);  }
    
    // Called on other AuthStatus other than AuthStatus::Sucess
    void setAuthCallback(const AuthCallback& funcToUse, void* setterToUse) { callbackOwnerObject = setterToUse; authStatusChanged = funcToUse; }
    
    void deRegisterAuthCallback(void* setter)
    {
        if(callbackOwnerObject == setter)
            authStatusChanged = [](AuthStatus) {};
    }

    void setBeatPortAuthCallback(const std::function<void(BeatPortAuthStatus)> toUse) { beatPortAuthStatusCallback = toUse; }
    juce::StringArray getCurrentData();
    int getTrialDaysLeft();
    bool isRegisteredCallingFromGUI();
    bool isRegistered();
    bool isNotRegistered();
    bool isBinaryCracked();
    void setRegistered(bool isRegistered);
    bool complexSetRegistered (int shouldRegister);

    bool isBetaExpired();
    void setBetaExpired(bool isExpired);

    State& state;
    
    std::atomic<bool> pluginExpired{ false }; // this is not updated suddenly; only updated after a random background check. If this is true, GUI becomes null
    AuthorizationOutput savedOutput;
    BeatPortAuthStatus savedBeatPortOutput;
    
    AuthType authType = AuthType::PitchInnovations;
    FileManager fileManager;
private:
    
    bool finishedAuth(AuthorizationOutput);
    bool finishedTrialAuth(AuthorizationOutput);
    
    void periodicCheck();
    void latestVersionUpdated();
    
    bool finishedBackgroundCheck(AuthorizationOutput);
    bool saveRegData(AuthorizationOutput);
    void splitIntoVec(String str, char spliter, std::vector<String>& vec);

    bool betaExpired;
    String static getPayloadString()
    {
        String s3;  s3 << 'u' << 'g' << 't' << 'T' << 'j';
        String s6;  s6 << 'a' << 't';
        String s0;  s0 << 'H' << 'g' << 'i' << 's';
        String s1;  s1 << 'w';
        String s5;  s5 << 'I' << 'a' << 'm' << 'T' << 'h';
        String s2;  s2 << 'n' << 'b' << 'j';
        String s4;  s4 << 'g' << 'n';

        String result = ((s0 + (s1 + s2)) + (s3 + (s4 + (s5 + s6))));

        jassert (result == "HgiswnbjugtTjgnIamThat");
        return result;
    }

    // Plugin Boutique Access DRM check + Pitch Innovations Registration check
    bool beatPortAccessCheck();
    
    // This function will be called while the plugin gets inserted. Responsible for activating the plugin either through Pitch Innovations Auth or through Beatport auth
    bool masterRegistrationCheckOnPluginInsertion();
    bool checkReg();
    void checkTrial();
    void saveTrialData(AuthorizationOutput output);
    juce::String encriptPassword(String pass);
    void setLatestVersionFromServer();
    juce::String wrapperType;
    
    inline static String removeSpecialChars(String input)
    {
        return input.removeCharacters(EASY_OBFUS("\n")).removeCharacters(EASY_OBFUS("\t")).removeCharacters(EASY_OBFUS("\r")).removeCharacters(EASY_OBFUS("\v"));
    }

    std::unique_ptr<NetworkAuthorization> auth;
    
    // Called only on AuthStatus::Sucess
    std::function<void(AuthorizationOutput)> createPluginWindowCb {[](AuthorizationOutput) {}};
    std::atomic<bool> registered {true}; // init values dont matter
    public:
    std::atomic<int> registeredInt{ 1471 }; // 1470 is registered. Any other value is not registered
    int wastedInt = 0;
    
    private:
    // Called on other AuthStatus other than AuthStatus::Sucess
    AuthCallback authStatusChanged {[](AuthStatus) {}};
    void* callbackOwnerObject = nullptr;
    
    // Called on BeatportStatus changes
    std::function<void(BeatPortAuthStatus)> beatPortAuthStatusCallback {[](BeatPortAuthStatus) {}};
    
    
    Access::Uplink uplink;
    // One-time initialization (e.g. move this to a constructor)
    static constexpr int k_PublicKeyLength = 32; // ed25519 public key length
    typedef std::array<unsigned char, k_PublicKeyLength> PublicKey;
    std::vector<PublicKey> publicKeys; // Known public keys for signed messages that we accept
};
