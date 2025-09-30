#include "NetworkAuthorization.h"
#include <ea_common/Security/StringObfuscate.h>
#include <pi_utilities/pi_utilities.h>

NetworkAuthorization::NetworkAuthorization(AuthorizationInput inputToUse, std::function<void(AuthorizationOutput)> resultFuncToUse)
    : Thread(EASY_OBFUS("n"))
    , input(inputToUse)
    , savedOutput (input.username, input.password)
    , resultFunc(std::move(resultFuncToUse))
{
    startThread();
}

void NetworkAuthorization::run()
{
    if (bool useRestAPIMethod = true) // User Data as JSON in body of the URL page - New Method
    {
        auto userData = input.getUserData();

        aw::RestRequest request(input.address);
        request.header("Content-Type", "application/json");
        request.put(input.directory + "?type=jsa");

        for (auto& key : userData.getAllKeys())
        {
            request.field(key, userData[key]);
            //DBG(key + " " + userData[key]); //DEBUG
        }

        //DBG("DEBUG url: " + request.getURL().toString(true)); // DEBUG

        auto response = request.execute(); // this run() will be executed by a dedicated thread, so no problem

        // BASED ON input.purpose, execute the corresponsing func
        if (input.purpose == AuthorzationPurpose::ToSendCrackedUserData)
        {
            DBG(response.bodyAsString);
            PILOGSimple("d01dh9v06u3oibgu0294");//cracked user's data sent to server
        }
        else if (input.purpose == AuthorzationPurpose::ToRegister ||
            input.purpose == AuthorzationPurpose::ToActivateTrial ||
            input.purpose == AuthorzationPurpose::ToVersionCheck ||
            input.purpose == AuthorzationPurpose::ToBackgroundCheck)
        {
            if (input.purpose == AuthorzationPurpose::ToRegister)
                PILOGSimple("nod38n1axrbj0s5y263b"); //registration
            if (input.purpose == AuthorzationPurpose::ToActivateTrial)
                PILOGSimple("nod38n1axrbj0s5y2542"); //trial activation
            if (input.purpose == AuthorzationPurpose::ToVersionCheck)
                PILOGSimple("divievjj0cns2w5i04sw"); //version check
            if (input.purpose == AuthorzationPurpose::ToBackgroundCheck)
                PILOGSimple("403ix62kwdbwuljdnxug"); //background check

            savedOutput = getResult(response.bodyAsString);
        }
    }
    else // User Data as URL Parameters - Old Method
    {
        if(input.purpose == AuthorzationPurpose::ToRegister ||
           input.purpose == AuthorzationPurpose::ToActivateTrial ||
           input.purpose == AuthorzationPurpose::ToVersionCheck ||
           input.purpose == AuthorzationPurpose::ToBackgroundCheck )
        {
            auto url = input.getURL();
            auto resultText = createConnection(url);
            
            savedOutput = getResult(resultText);
        }
        else if(input.purpose == AuthorzationPurpose::ToSendCrackedUserData)
        {
            auto url = input.getURL();
            
            juce::StringPairArray responseHeaders;
            int statusCode = 0;
            
            DBG("FCDEBUG url: " + url.toString(true));
            
            if (auto stream = url.createInputStream(juce::URL::InputStreamOptions(juce::URL::ParameterHandling::inAddress)
                                                    .withConnectionTimeoutMs(10000)
                                                    .withResponseHeaders(&responseHeaders)
                                                    .withStatusCode(&statusCode)
                                                    .withNumRedirectsToFollow(5)))
            {
                auto out = stream->readEntireStreamAsString();
                DBG("FCDEBUG Crack: " + out);
                return;
            }
        }
    }
    
    // If the processor object got created and deleted quickly by another thread, this will check if the object is being deleted or it should exit and will not trigger the async
    if(threadShouldExit())
        return;

    triggerAsyncUpdate();
    signalThreadShouldExit();
}

AuthorizationOutput NetworkAuthorization::getResult(const String& textResult)
{
    AuthorizationOutput output {input.username, input.password};
    
    if (textResult == "")
    {
        if (isGoogleLoading())
            output.result = AuthResultType::ServerConnectionFailed;
        else
            output.result = AuthResultType::InternetDown;
    }
    else
    {
        auto xml = juce::XmlDocument::parse(textResult);

        if (xml == nullptr)
            output.result = AuthResultType::ParsingFailed;
        else if (xml != nullptr)
        {
            PILOGSimple("1bmmyr66eth10sp4blkw"); //xml parsing successful
            auto resultTag = xml->getChildByName(EASY_OBFUS("result"));

            if (resultTag == nullptr)
                output.result = AuthResultType::InAppropriateResult;
            else
            {
                if (auto messageTag = resultTag->getChildByName(EASY_OBFUS("message")))
                {
                    auto text = messageTag->getAllSubText();

                    if (text == EASY_OBFUS("exceed"))
                        output.result = AuthResultType::MaxActivations;

                    else if (text == EASY_OBFUS("invalid")) 
                    {
                        bool newSerialKey = false;
                        if (auto serialKeyTag = resultTag->getChildByName(EASY_OBFUS("serialnotregistered"))) 
                            if (serialKeyTag->getAllSubText().trim() == EASY_OBFUS("yes"))
                                newSerialKey = true;

                        output.result = (newSerialKey) ? AuthResultType::InActivateSerialKey : AuthResultType::WrongCredentials;
                    }

                    else if (text == EASY_OBFUS("deactivated"))
                        output.result = AuthResultType::Deactivated;

                    else if (text == EASY_OBFUS("success"))
                    {
                        if (input.purpose == AuthorzationPurpose::ToActivateTrial) //this is just a double check
                        {
                            if (auto fullVersionTag = resultTag->getChildByName(EASY_OBFUS("fullplugin")))
                                if (fullVersionTag->getAllSubText().trim() == EASY_OBFUS("yes"))
                                    output.result = AuthResultType::Success; //FULL VERSION AVAILABLE
                        }
                        else
                        {
                            output.result = AuthResultType::Success; //FULL VERSION ACTIVATION
                            PILOGSimple("lyjtzxu9ucl9sc8db3z8"); //successfully activated
                        }

                        if(auto versionTag = resultTag->getChildByName(EASY_OBFUS("version")))
                            output.latestVersion = versionTag->getAllSubText();

                        //Check for Trial
                        if (auto trialTag = resultTag->getChildByName(EASY_OBFUS("trial")))
                        {
                            auto trialText = trialTag->getAllSubText();
                            if (trialText == EASY_OBFUS("active"))
                            {
                                if (auto trialDays = resultTag->getChildByName(EASY_OBFUS("trial_days")))
                                {
                                    output.trialDaysLeft = trialDays->getAllSubText().getIntValue();
                                    output.result = output.trialDaysLeft == 0 ? AuthResultType::Expired : AuthResultType::Trial;
                                }
                            }
                            else if (trialText == EASY_OBFUS("expired"))
                                output.result = AuthResultType::Expired;
                        }
                        else if (auto statusTag = resultTag->getChildByName(EASY_OBFUS("status")))
                            if (statusTag->getAllSubText() == EASY_OBFUS("deactivated"))
                                output.result = AuthResultType::Deactivated;

                        if (input.purpose == AuthorzationPurpose::ToRegister)
                        {
                            //****** Activation Count ******
                            auto totalInstance = resultTag->getChildByName(EASY_OBFUS("allowed"));
                            auto ActivatedInstance = resultTag->getChildByName(EASY_OBFUS("installed"));

                            if (totalInstance != nullptr && ActivatedInstance != nullptr)
                            {
                                output.totalActivationsAvailable = totalInstance->getAllSubText();
                                output.activeDevices = ActivatedInstance->getAllSubText();

                                if (output.totalActivationsAvailable.isNotEmpty() && output.activeDevices.isNotEmpty())
                                    output.shouldShowActivationCountWindow = true;
                            }
                        }
                    }
                }
            }
        }
    }
    
    return output;
}

String NetworkAuthorization::createConnection(const juce::URL& url)
{
    juce::StringPairArray responseHeaders;
    int statusCode = 0;

    DBG("FCDEBUG url: " + url.toString(true));

    if (auto stream = url.createInputStream(juce::URL::InputStreamOptions(juce::URL::ParameterHandling::inAddress)
            .withConnectionTimeoutMs(10000)
            .withResponseHeaders(&responseHeaders)
            .withStatusCode(&statusCode)
            .withNumRedirectsToFollow(5)))
    {
        auto out = stream->readEntireStreamAsString();
        DBG("FCDEBUG stream out: " + out);
        PILOGSimple("x9hfkgtewca0l27ixzn9"); //successful server call
        return out;
    }
    else if(isGoogleLoading())
            return EASY_OBFUS("GooglePinged");

    return EASY_OBFUS("InternetDown");
}

bool NetworkAuthorization::isGoogleLoading()
{
    juce::URL google(EASY_OBFUS("https://google.com"));
    DBG("FCDEBUG url: " + google.toString(true));

    if (auto stream2 = google.createInputStream(juce::URL::InputStreamOptions(juce::URL::ParameterHandling::inAddress)
        .withConnectionTimeoutMs(1000)
        .withNumRedirectsToFollow(5)))
    {
        auto out = stream2->readEntireStreamAsString();
        DBG("FCDEBUG stream out: " + out);
        PILOGSimple("hhf61zcu7wew1xopaw4a");//Google loads
        return true;
    }
    return false;
}
NetworkAuthorization::~NetworkAuthorization()
{
    stopThread(10000);
}
