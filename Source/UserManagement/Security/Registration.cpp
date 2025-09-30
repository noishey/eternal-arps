#include "Registration.h"
// base64
#include "base64/base64.h"
// ed25519
#include "ed25519/ed25519.h"

Registration::Registration(State& stateToUse) : state(stateToUse), savedOutput("", "")
{
    if(absurdFunctionCalledTwiceForConfusingHackers())
        absurdFunctionCalledTwiceForConfusingHackers();

    {
        // Public key initialization
        // Known authority public keys
        using namespace std::literals::string_view_literals;
        
#if JUCE_DEBUG
        static constexpr std::array k_PublicKeys2 = {
         "v04EBF8WeeDIinYY/1WF8M357pk2sh31/E4gkkpmILs="sv  //Issued key as of 13/07/2023
        };
#endif
        
        const std::array<std::basic_string_view<char, std::char_traits<char>>, 1> k_PublicKeys { EASY_OBFUS("v04EBF8WeeDIinYY/1WF8M357pk2sh31/E4gkkpmILs=")};
        
        // Convert base64 public keys to byte arrays
        for (const auto& e : k_PublicKeys) {    
            std::array<uint8_t, 1024> buf;
            if (int keyLength = (int)base64_decode(e.data(), e.length(), buf.data(), buf.max_size()); keyLength != k_PublicKeyLength) {
                assert(false); // Developer error: Invalid ed25519 public key length
            }
            else {
                PublicKey pk;
                std::copy(buf.begin(), buf.begin() + pk.max_size(), std::begin(pk));
                publicKeys.push_back(pk);
            }
        }
        
#if JUCE_DEBUG
        jassert(k_PublicKeys[0] == k_PublicKeys2[0]);
#endif
    }
    // Product identifier
    //uplink.setProductId(EASY_OBFUS("d27a17cc-b291-48cc-9d21-bc4f07ad544a"));// beatport product id :: temporary disabled
    
    if (absurdFunctionCalledTwiceForConfusingHackers())
        absurdFunctionCalledTwiceForConfusingHackers();

    masterRegistrationCheckOnPluginInsertion();
}

bool Registration::finishedAuth(AuthorizationOutput output)
{
    authType = AuthType::PitchInnovations;
    savedOutput = output;
    auto result = output.result;

    OBF_BEGIN
    
    IF (result == AuthResultType::Success)
        saveRegData(output);
        authStatusChanged(AuthStatus::Succeded);
        complexSetRegistered(N(133));
        EA::Threads::callAsync([&] { createPluginWindowCb(savedOutput); });
    ENDIF
    IF (result == AuthResultType::Trial)
        saveTrialData(output);
        authStatusChanged(AuthStatus::Trial);
        complexSetRegistered(N(133));
    ENDIF
    IF (result == AuthResultType::MaxActivations)
        authStatusChanged(AuthStatus::MaxActivations);
        saveTrialData(output);
        complexSetRegistered(N(5));
    ENDIF
    IF (result == AuthResultType::Expired)
        authStatusChanged(AuthStatus::TrialEnded);
        saveTrialData(output);
        complexSetRegistered(N(6));
    ENDIF
    IF (result == AuthResultType::ParsingFailed)
        authStatusChanged(AuthStatus::ParsingFailed);
        complexSetRegistered(N(7));
    ENDIF
    IF (result == AuthResultType::ServerConnectionFailed)
        authStatusChanged(AuthStatus::ServerConnectionFailed);
        saveTrialData(output);
        complexSetRegistered(N(443));
    ENDIF
    IF (result == AuthResultType::InternetDown)
        authStatusChanged(AuthStatus::InternetDown);
        complexSetRegistered(N(598));
    ENDIF
    IF (result == AuthResultType::InAppropriateResult)
        authStatusChanged(AuthStatus::InAppropriateResult);
        complexSetRegistered(N(545));
    ENDIF
    IF (result == AuthResultType::WrongCredentials)
        authStatusChanged(AuthStatus::WrongCredentials);
        complexSetRegistered(N(45));
    ENDIF
    IF(result == AuthResultType::InActivateSerialKey)
        authStatusChanged(AuthStatus::InActivateSerialKey);
    complexSetRegistered(N(45));
    ENDIF
    IF (result == AuthResultType::Deactivated)
        authStatusChanged(AuthStatus::Deactivated);
        saveTrialData(output);
        complexSetRegistered(N(43));
    ENDIF
    IF (result == AuthResultType::InappropriateMessage)
        authStatusChanged(AuthStatus::InappropriateMessage);
        complexSetRegistered(N(355));
    ENDIF
    IF (result == AuthResultType::WrongOfflineResponseCode)
        authStatusChanged(AuthStatus::WrongOfflineResponseCode);
        complexSetRegistered(N(345));
    ENDIF
    
    OBF_END
    
    return false;
}

bool Registration::finishedTrialAuth(AuthorizationOutput output)
{
    authType = AuthType::PitchInnovations;
    savedOutput = output;
    auto result = output.result;

    OBF_BEGIN

        IF(result == AuthResultType::Success)
    authStatusChanged(AuthStatus::FullVersionAvailable);
    complexSetRegistered(N(5));
    ENDIF
        IF(result == AuthResultType::Trial)
        saveTrialData(output);
    authStatusChanged(AuthStatus::Trial);
    complexSetRegistered(N(133));
    ENDIF
        IF(result == AuthResultType::MaxActivations)
        authStatusChanged(AuthStatus::MaxActivations);
    saveTrialData(output);
    complexSetRegistered(N(5));
    ENDIF
        IF(result == AuthResultType::Expired)
        authStatusChanged(AuthStatus::TrialEnded);
    saveTrialData(output);
    complexSetRegistered(N(6));
    ENDIF
        IF(result == AuthResultType::ParsingFailed)
        authStatusChanged(AuthStatus::ParsingFailed);
    complexSetRegistered(N(7));
    ENDIF
        IF(result == AuthResultType::ServerConnectionFailed)
        authStatusChanged(AuthStatus::ServerConnectionFailed);
    saveTrialData(output);
    complexSetRegistered(N(443));
    ENDIF
        IF(result == AuthResultType::InternetDown)
        authStatusChanged(AuthStatus::InternetDown);
    complexSetRegistered(N(598));
    ENDIF
        IF(result == AuthResultType::InAppropriateResult)
        authStatusChanged(AuthStatus::InAppropriateResult);
    complexSetRegistered(N(545));
    ENDIF
        IF(result == AuthResultType::WrongCredentials)
        authStatusChanged(AuthStatus::WrongTrialCredentials);
    complexSetRegistered(N(45));
    ENDIF
        IF(result == AuthResultType::Deactivated)
        authStatusChanged(AuthStatus::Deactivated);
    saveTrialData(output);
    complexSetRegistered(N(43));
    ENDIF
        IF(result == AuthResultType::InappropriateMessage)
        authStatusChanged(AuthStatus::InappropriateMessage);
    complexSetRegistered(N(355));
    ENDIF
        IF(result == AuthResultType::WrongOfflineResponseCode)
        authStatusChanged(AuthStatus::WrongOfflineResponseCode);
    complexSetRegistered(N(345));
    ENDIF

        OBF_END

        return false;
}

bool Registration::finishedBackgroundCheck(AuthorizationOutput output)
{
    auto result = output.result;
    return false;

    jassert(result == AuthResultType::Success);
    
    OBF_BEGIN

    IF (result == AuthResultType::Deactivated)
    {
        MessageManager::callAsync([&] { fileManager.deleteRegFiles(); });
    }
    ENDIF
    IF(result == AuthResultType::ServerConnectionFailed)
    {
        MessageManager::callAsync([&, fm = fileManager]
            {
                File authFile = fm.getRegFile();
                if (!authFile.exists())
                    authFile = fm.getTrialFile();

                Time lastCheckTime = authFile.getLastModificationTime();
                RelativeTime interval = RelativeTime::days(2); // settings 2 day interval for next Background check

                fm.visitRegFiles(lastCheckTime + interval);
            });
    }
    ENDIF
    IF(result == AuthResultType::WrongCredentials)
    {
        pluginExpired = true;

        MessageManager::callAsync([&, regFile  = fileManager.getRegFile(), data = output]
                                  {
                                    if(registered)
                                        sendCrackedUserDataToServer();
            
                                    regFile.deleteFile(); saveTrialData(data); });
    }
    ENDIF
    IF(result == AuthResultType::Success ||
            result == AuthResultType::Trial)        
    {
        MessageManager::callAsync([&] { fileManager.visitRegFiles(); });
    }
    ENDIF
    OBF_END
    
    return false;
}

void Registration::sendCrackedUserDataToServer()
{
    File regFile = fileManager.getRegFile();

    const StringArray userData = !regFile.existsAsFile() ? fileManager.getTrialData() : fileManager.getRegData();
    auto& userName = userData[0];
    auto& serial = userData[1];

    auto password = Encryption::decrypt(EncryptionKeys::passwordSerialKey(), serial);
    
    if (userName == "email" && password == "offlineRegistered") // if activated offline
        return;

    if (userName == "")
        userName.replace("", "unknown", true);
    if (password == "")
        password.replace("", "unknown", true);

   
    auth.reset(new NetworkAuthorization({ userName, password
                                                , EASY_OBFUS("plugins/authentication/fetchdata/loueternalarps.php")
                                                , AuthorzationPurpose::ToSendCrackedUserData }
    , [&](AuthorizationOutput) {}));

}

bool Registration::saveRegData(AuthorizationOutput output)
{
    auto machineID = RB::getUniqueMachineID();
    
    auto userName = removeSpecialChars(output.username).removeCharacters(" ");
    auto password = removeSpecialChars(output.password);

    auto response = Encryption::encrypt(EncryptionKeys::responseKey(), machineID + userName + password);
    auto serial = encriptPassword(password);

    fileManager.saveRegData(userName, serial, response);
    EA::Threads::callAsync([&] { fileManager.writeToRegFile();} );
    
    return false;
}

void Registration::attemptToRegister(const String& userName, const String& password)
{
    if (password.isEmpty())
    {
        authStatusChanged(AuthStatus::WrongCredentials);
        complexSetRegistered(N(45));
    }
    else
    {
        authStatusChanged(AuthStatus::WorkingMain);
        auto func = [&](AuthorizationOutput result) { finishedAuth(result); };

        auth.reset(new NetworkAuthorization({ userName, password
                                                , EASY_OBFUS("plugins/authentication/fetchdata/eternalarps.php")
                                                , AuthorzationPurpose::ToRegister }
        , func));
    }
}

void Registration::attemptToActivateTrial(const String& username, const String& password)
{
    if (username.isEmpty())
    {
        authStatusChanged(AuthStatus::WrongTrialCredentials);
        complexSetRegistered(N(45));
    }
    else
    {
        authStatusChanged(AuthStatus::WorkingTrial);

        auto func = [&](AuthorizationOutput result) { finishedTrialAuth(result); };

        auth.reset(new NetworkAuthorization({ username, password
                                                , EASY_OBFUS("plugins/authentication/fetchdata/eternalarps.php")
                                                , AuthorzationPurpose::ToActivateTrial }
        , func));
    }
}

bool Registration::attemptToRegisterOffline(const String& responseCode)
{
    String decryptedMachineID = Encryption::decrypt(EncryptionKeys::offlineResponseKey(), responseCode);

    OBF_BEGIN
    IF (decryptedMachineID == RB::getUniqueMachineID())
    {
        AuthorizationOutput output {EASY_OBFUS("email"), EASY_OBFUS("offlineRegistered")};
        output.result = AuthResultType::Success;
        
        finishedAuth(output);
                   
       RETURN(true);
    }
    ENDIF
    OBF_END

    return false;
}

int Registration::attemptToPeriodicCheck()
{
    bool trial = false;
    File regFile = fileManager.getRegFile();

    OBF_BEGIN
    // tackles macos direct assembly level hacking
    pluginExpired = isBinaryCracked();
    
    IF (pluginExpired.load())
    {
        sendCrackedUserDataToServer();
        RETURN(N(443));
    }
    ELSE
    {
        trial = !regFile.existsAsFile();
        
        IF (trial)
            regFile = fileManager.getTrialFile();
        ENDIF

        const Time lastCheckTime = regFile.getLastModificationTime();
        const Time currentTime = Time::getCurrentTime();
        const RelativeTime duration = RelativeTime::days(17);
        
        IF ((currentTime - lastCheckTime) > duration)
        {
            const StringArray userData = trial ? fileManager.getTrialData() : fileManager.getRegData();

            auto& userName = userData[0];
            auto& serial = userData[1];

            auto password = Encryption::decrypt(EncryptionKeys::passwordSerialKey(), serial);

            IF (userName != EASY_OBFUS("email") && password != EASY_OBFUS("offlineRegistered")) // if this was not activated offline
            {
                auto func = [&](AuthorizationOutput result) { finishedBackgroundCheck(result); };
                
                auth.reset(new NetworkAuthorization( { userName, password
                                                        , EASY_OBFUS("plugins/authentication/fetchdata/easecuritycheck.php")
                                                        , AuthorzationPurpose::ToBackgroundCheck }
                                                    , func));

            }
            RETURN(N(443));
            ENDIF
        }
        ENDIF
    }
    ENDIF

    RETURN(N(1));
    OBF_END
}

void Registration::periodicCheck()
{
    auto file = FileManager::getFileNamed("version", EASY_OBFUS_JS("txt"));

    if(!file.existsAsFile())
        file.create();
    
    Time lastCheckTime = file.getLastModificationTime();
    Time currentTime = Time::getCurrentTime();
    const RelativeTime duration = RelativeTime::days(15);

    if ((currentTime - lastCheckTime) > duration)
    {
        //sendSessionDataToServer();
        setLatestVersionFromServer();
        file.setLastModificationTime(currentTime);
    }
}

void Registration::latestVersionUpdated()
{
    String currentVersion = String(EASY_OBFUS(JucePlugin_VersionString)).removeCharacters(" ");
    //currentVersion = "0.0.0"; // FOR TESTING PURPOSE

    std::vector<String> currentVerVec, latestVerVec;

    splitIntoVec(currentVersion, '.', currentVerVec);
    splitIntoVec(state.latestVersion, '.', latestVerVec);

    if (currentVerVec.size() != 3 || latestVerVec.size() != 3) return;

    for (std::vector<juce::String>::size_type i = 0; i < 2; i++)
    {
        int currentVerNo = currentVerVec[i].getIntValue();
        int latestVerNo = latestVerVec[i].getIntValue();
        if (currentVerNo < latestVerNo)
        {
            state.isUpdateAvailable = true;
            return;
        }
        else if (currentVerNo > latestVerNo)
        {
            state.isUpdateAvailable = false;
            return;
        }
    }
    state.isUpdateAvailable = false;
}

void Registration::splitIntoVec(String str, char spliter, std::vector<String>& vec)
{
    using namespace std;
    stringstream stream(str.toStdString());
    string word;

    while (getline(stream, word, spliter))
        vec.push_back(String(word));
}

void Registration::setLatestVersionFromServer()
{
    StringArray userData = (fileManager.getRegFile().existsAsFile()) ? fileManager.getRegData() : fileManager.getTrialData();
    auto& userName = userData[0];
    auto& serial = userData[1];

    auto password = Encryption::decrypt(EncryptionKeys::passwordSerialKey(), serial);

    auto func = [&](AuthorizationOutput output) {
                                                if (output.result == AuthResultType::Success || output.result == AuthResultType::Trial)
                                                {
                                                    state.latestVersion = output.latestVersion;
                                                    latestVersionUpdated();
                                                }
                                            };

    auth.reset(new NetworkAuthorization( { userName, password
                                            , EASY_OBFUS("plugins/authentication/fetchdata/eternalarps.php")
                                            , AuthorzationPurpose::ToVersionCheck }
                                        , func));
}

bool Registration::beatPortAccessCheck()
{
    authType = AuthType::BeatPort;
    
    ///
    /// Supports an optional payload to be included into the signed message, limited to k_PayloadMaxLength bytes,
    /// alphanumeric characters and 3 special characters according to the following regular expression for Base64:
    /// [a-zA-Z0-9/+=]. As such, it may be a Base64 string but it may also be another conforming string.
    ///
    /// If you use a payload, it is recommended to use a string that is persistent and rarely changes.
    ///
    /// If not used, pass in an empty payload.
    ///

    BeatPortAuthStatus toReturn = BeatPortAuthStatus::FailureVerifyClientSide;
    std::string payload = getPayloadString().toStdString();
    const auto result = uplink.validate(payload);
    OBF_BEGIN
    IF (!result.status.isSuccess())
    {
        if (result.status.isFailureManagerAppNotFound())        toReturn = BeatPortAuthStatus::FailureManagerAppNotFound;
        else if (result.status.isFailureNotLoggedIn())          toReturn = BeatPortAuthStatus::FailureNotLoggedIn;
        else if (result.status.isFailureNoActiveLicense())      toReturn = BeatPortAuthStatus::FailureNoActiveLicense;
        else if (result.status.isFailureCheckManagerApp())      toReturn = BeatPortAuthStatus::FailureCheckManagerApp;
        else if (result.status.isFailureDeveloperError())       toReturn = BeatPortAuthStatus::FailureDeveloperError;
        else                                                    toReturn = BeatPortAuthStatus::FailureOtherError;
    }
    ELSE
    {
        // Try to find payload, just as a test
        IF (result.message.find(payload) == std::string::npos)
            toReturn =  BeatPortAuthStatus::FailureToFindPayload;
        ELSE
        {
            // Verify the message against any of the known authority public keys
            for (const auto& pk : publicKeys)
            {
                // Verify Ed25519 signed message
                IF (ed25519_verify(result.signature.data(), (const unsigned char*)(result.message.c_str()), result.message.size(), pk.data()) > 0)
                    toReturn = BeatPortAuthStatus::Success;
                ENDIF
            }
        }
        ENDIF
    }
    ENDIF
    IF(toReturn == BeatPortAuthStatus::Success ||
       toReturn == BeatPortAuthStatus::FailureManagerAppNotFound ||
       toReturn == BeatPortAuthStatus::FailureNotLoggedIn ||
       toReturn == BeatPortAuthStatus::FailureNoActiveLicense)
    {
        complexSetRegistered(N(133));
    }
    ENDIF
    OBF_END
    
    beatPortAuthStatusCallback(toReturn);
    savedBeatPortOutput = toReturn;
    
    return false;
}

bool Registration::masterRegistrationCheckOnPluginInsertion()
{
    auto regFile = fileManager.getRegFile();
    auto trialFile = fileManager.getTrialFile();
    
    OBF_BEGIN
    IF (regFile.existsAsFile())
    {
        checkReg();
        periodicCheck();
    }
    ELSE
    {
        complexSetRegistered(N(1456)); // Missing of this line paved the way for the version 1 crack. The hacker just changed the init of Registered bool to true. This line will make it false.

        IF (uplink.isBeatportAccess() && false) //DISABLING BEATPORT
            beatPortAccessCheck();
        
        ELSE
        {
            IF (trialFile.existsAsFile())
                checkTrial();
            ENDIF
        }
        ENDIF
    }
    ENDIF
    OBF_END
    
    return true;
}

bool Registration::checkReg()
{
    auto userData = fileManager.getRegData();

    String userName = userData[0];
    String serial = userData[1];
    String response = userData[2];

    auto password = Encryption::decrypt(EncryptionKeys::passwordSerialKey(), serial);

    OBF_BEGIN
    IF (SerialNumbers::checkResponse(userName, password, RB::getUniqueMachineID(), response)) // new one
    {
        complexSetRegistered(N(133));
    }
    ENDIF
    IF (isNotRegistered())
        attemptToRegister(userName, password);
    ENDIF
    OBF_END
    
    return false;
    
}

void Registration::saveTrialData(AuthorizationOutput output)
{
    auto userName = removeSpecialChars(output.username).removeCharacters(" ");
    auto password = encriptPassword(output.password);

    fileManager.saveTrialData(userName, password);
    fileManager.writeToTrialFile();
}

void Registration::checkTrial()
{
    auto userData = fileManager.getTrialData();

    auto userName = userData[0];
    auto serial = userData[1];

    auto password = Encryption::decrypt(EncryptionKeys::passwordSerialKey(), serial);

    attemptToActivateTrial(userName, password);
}

juce::StringArray Registration::getCurrentData()
{
    auto userName = savedOutput.username;
    auto password = savedOutput.password;
    
    userName = removeSpecialChars(userName).removeCharacters(" ");
    password = removeSpecialChars(password);

    return juce::StringArray(userName, password);
}

void Registration::setRegistered(bool isRegistered)
{
    registered.store(isRegistered);
}

// Send 133 to register, other wise sets the registered to false
bool Registration::complexSetRegistered (int shouldRegister)
{
    OBF_BEGIN
    
    int value = shouldRegister;
    registeredInt = shouldRegister + N(1337);

    IF(V(value) == N(133))
        setRegistered(true);
    ELSE
        setRegistered(false);
    ENDIF
    
    IF(registeredInt.load() != N(1470) && PI::RandomBool::get()) // if the registered int is not 1470, set registered to false
        setRegistered(false); // ;)
    ENDIF
    OBF_END
    return false;
}

bool Registration::isBetaExpired()
{
    return betaExpired;
}

void Registration::setBetaExpired(bool isExpired)
{
    betaExpired = isExpired;
}

int Registration::getTrialDaysLeft()
{
    return savedOutput.trialDaysLeft;
}

// Call from processor
bool Registration::isRegistered()
{
    return registered;
}

bool Registration::isRegisteredCallingFromGUI()
{
    OBF_BEGIN
    int i = registered ? N(10) : wastedInt;

    IF(V(i) == N(13))
        RETURN(false);
    ENDIF
    
    IF(V(i) == N(10))
        RETURN(true);
    ENDIF
    
    RETURN(false);
    OBF_END
}

// Call from GUI
bool Registration::isNotRegistered()
{
    OBF_BEGIN
    int i = registered ? N(14) : N(33);
    
    IF(V(i) == N(33))
        RETURN(true);
    ENDIF
    
    IF(V(i) == N(14))
        RETURN(false);
    ENDIF
    
    RETURN(true);
    OBF_END
}

bool Registration::isBinaryCracked()
{
    OBF_BEGIN
    IF(authType == AuthType::BeatPort)
    {
        IF(registered)
        {
            IF(!uplink.isBeatportAccess())
                jassertfalse;
                RETURN(true);
            ENDIF
        }
        ENDIF
    }
    ENDIF
    
    //else if(authType == AuthType::PitchInnovations)
    
    IF(registered)
    {
        IF((!fileManager.getRegFile().existsAsFile()))
        {
            IF((!fileManager.getTrialFile().existsAsFile()))
                jassertfalse;
                RETURN(true);
            ENDIF
        }
        ENDIF
    }
    ENDIF
    RETURN(false);
    OBF_END
}

String Registration::encriptPassword(String password)
{
    auto passwordTrimmed = removeSpecialChars(password);
    return Encryption::encrypt(EncryptionKeys::passwordSerialKey(), passwordTrimmed);
}

void Registration::deRegisterAndLogOut()
{
    if (fileManager.getRegFile().existsAsFile())
        fileManager.getRegFile().deleteFile();
    if (fileManager.getTrialFile().existsAsFile())
        fileManager.getTrialFile().deleteFile();
    
    savedOutput.username = "";
    savedOutput.password = "";

    setRegistered(false);
}

bool Registration::absurdFunctionCalledTwiceForConfusingHackers()
{
    bool tmep = registered.load(); // to confuse hackers
    registered.store(!tmep);
    wastedInt++;
    return registered.load();
}

void Registration::sendSessionDataToServer()
{
    //load Local File, (session data)
    auto file = FileManager::getFileNamed(EASY_OBFUS_JS("session"), EASY_OBFUS_JS("JSON"));

    if (var() == JSON::parse(file))
        return; //Invalid JSON

    String sessionData = file.loadFileAsString();

    //Initialise for REST API Call
    URL sessionUrl(EASY_OBFUS("https://www.pitchinnovations.com/"));
    aw::RestRequest request(sessionUrl);
    
    request.header("Content-Type", "application/json");
    request.put("plugins/authentication/fetchdata/gsdataanalytics.php?type=jsa"); // CHANGE THIS URL, IF NEED TO SEND USER's DATA TO SERVER
    request.url = request.url.withPOSTData(sessionData);

    //send Data to Server
    aw::RestRequest::executeOnADedicatedNetworkThread(request, [](aw::RestRequest::Response){});

    //Delete Existing Data - After Sending to Server
    file.deleteFile();
}
