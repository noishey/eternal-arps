/*
  ==============================================================================

    HostManager.cpp
    Created: 9 Jan 2022 11:41:56pm
    Author:  Suganthan

  ==============================================================================
*/

#include "HostManager.h"
#include "../../PluginEditor.h"

HostManager::HostManager(ForwardingProcessors& fpToUse, PI::dsp::Sampler& sampler1ToUse, PI::dsp::Sampler& sampler2ToUse, PI::dsp::RoomReverb& reverbToUse, AudioProcessor* ownerToUse, EA::Audio::BoolParam& stateChangeToUse, ForwardingParameters& forwardingParametersToUse)
    : owner(ownerToUse)
    , saveStateChange(stateChangeToUse)
    , forwardingParameters(forwardingParametersToUse)
    , forwardedProcessors(fpToUse)
    , sampler1(sampler1ToUse)
    , sampler2(sampler2ToUse)
    , reverb(reverbToUse)
{
    pluginFormatManager.addDefaultFormats();
    setFREditor(nullptr);
}

bool HostManager::replacePlugin(bool, size_t idx)
{
    bool result = true;
    auto& hp = forwardedProcessors[idx];
    auto& props = fpEditorProps[idx];
    auto& hostedPluginWindowLastOpenState = props.hostedPluginWindowLastOpenState;
    
    setWrapperType(props.lastCPD.pluginFormatName);
    
    if (auto instance = pluginFormatManager.createPluginInstance(props.lastCPD, owner->getSampleRate(), hp.lastBlockSize, props.errorMessage))
    {
        hp.setProcessor(instance.release(), this);
        
        // The hostedPluginWindow cannot open without FC editor is open. It can stay without it though.
        
        if(isFREditorOpen() && hostedPluginWindowLastOpenState)
        {
            if (auto* messageThread = MessageManager::getInstanceWithoutCreating())
            {
                if(!messageThread->hasStopMessageBeenSent())
                    PI::callAsyncIfCompExists(ownerEditor, [&, idx] { showPluginEditor(idx);} );
            }
        }
    }
    else
        showErrorMessageForProblematicPlugin(idx);
    
    return result;
}

void HostManager::defaultLinkForwardingParams()
{
//    if (auto* hostedProcessor = hostedInstrument.getPlugin())
//    {
//        auto& hpParams = hostedProcessor->getParameters();
//        int i = 0, j = 0;
//
//        while(i < forwardingParameters.size() && j < hpParams.size())
//        {
//            if (hpParams[j]->isAutomatable())
//            {
//                auto* parama = hpParams[j];
//                String paramN = parama->getName(100);
//
//                forwardingParameters[i]->setFCProcessor(hostedInstrument.owner);
//                forwardingParameters[i]->linkParam(hpParams[j]);
//
//                i++;
//            }
//
//            j++;
//        }
//    }
}

void HostManager::setWrapperType(String format)
{
    AudioProcessor::WrapperType wrapperType{};

    if (format.equalsIgnoreCase("VST"))             wrapperType = AudioProcessor::WrapperType::wrapperType_VST;
    else if (format.equalsIgnoreCase("VST3"))       wrapperType = AudioProcessor::WrapperType::wrapperType_VST3;
    else if (format.equalsIgnoreCase("AudioUnit"))  wrapperType = AudioProcessor::WrapperType::wrapperType_AudioUnit;

    AudioProcessor::setTypeOfNextNewPlugin(wrapperType);
}

void HostManager::setNonRealtime(size_t idx, bool isNonRealtime) noexcept
{
    auto& hp = forwardedProcessors[idx];
    
    if (fpEditorProps[idx].hostType.load() == HostType::ExternalSynth &&  hp.hasActivePlugin())
        hp.setNonRealtime(isNonRealtime);
}

void HostManager::prepareToPlay(double sampleRate, int maximumExpectedSamplesPerBlock)
{
    forwardedProcessors.ForEach([&](EA::Audio::ForwardingProcessor& hp)
    {
        hp.prepareToPlay(sampleRate, maximumExpectedSamplesPerBlock);
    });
    
    sampler1.prepareToPlay(sampleRate, maximumExpectedSamplesPerBlock);
    sampler2.prepareToPlay(sampleRate, maximumExpectedSamplesPerBlock);
}

void HostManager::showHidePluginEditor(size_t idx, bool)
{
    if (auto& pluginWindow = fpEditorProps[idx].hostedPluginWindow)
    {
        pluginWindow->closeButtonPressed();
    }
    else
    {
        showPluginEditor(idx);
    }
}

void HostManager::showPluginEditor(size_t idx)
{
    auto& hp = forwardedProcessors[idx];
    auto& hpEditorProps = fpEditorProps[idx];
    auto& hostedPluginWindow = hpEditorProps.hostedPluginWindow;
    
    bool hostHasEditor = hpEditorProps.hostType == HostType::ExternalSynth && hp.hasActivePlugin();
    
    if (hostHasEditor && !hostedPluginWindow)
    {
        if (auto* instance = hp.getPlugin())
        {
            hostedPluginWindow.reset(new HostedPluginWindow(
                                                            instance
                                                            , hpEditorProps.savedPluginWindowPos
                                                            , forwardingParameters
                                                            , [&]() { bringFAEditorToFront(false); }
                                                            , [&, idx]()
                                                            {
                                                                bringFAEditorToFront(true);
                                                                
                                                                if(isFREditorOpen())
                                                                    fpEditorProps[idx].hostedPluginWindowLastOpenState = false;
                                                                
                                                                closePluginEditor(idx);
                                                            }
                                                            , [&, idx]
                                                            {
                                                                fpEditorProps[idx].hostedPluginWindowLastOpenState = true;
                                                            }));
            
            if (hostedPluginWindow)
                hostedPluginWindow->addComponentListener(&hpEditorProps);
        }
    }
}

bool HostManager::isFREditorOpen()
{
    if(ownerEditorChecker && !ownerEditorChecker->shouldBailOut())
    {
        auto* faEditor = dynamic_cast<EternalArpsEditor*>(ownerEditor);

        if(faEditor && faEditor->isShowing())
            return true;
    }

    return false;
}

void HostManager::bringFAEditorToFront(bool shouldGrabKeyboardFocus)
{
    if (isFREditorOpen())
    {
        ownerEditor->toFront(shouldGrabKeyboardFocus);
        ownerEditor->keyStateChanged(true);
    }
}

void HostManager::bringAllPluginWindowToFront()
{
    forwardedProcessors.ForEachWithIdx([&] (EA::Audio::ForwardingProcessor& , size_t idx)
    {
        bringPluginWindowToFront(idx);
    });
}

void HostManager::bringPluginWindowToFront(size_t idx)
{
    if (auto& pluginWindow = fpEditorProps[idx].hostedPluginWindow)
        pluginWindow->toFront(false);
}

void HostManager::closePluginEditor(size_t idx, bool dontSendNotification)
{
    if (auto& pluginWindow = fpEditorProps[idx].hostedPluginWindow)
        pluginWindow.reset();
    
    if(! dontSendNotification)
        forceSendSaveStateChangeAsync();
}

String HostManager::getIdentifierString(size_t idx)
{
    ScopedLock lock(key);

    return fpEditorProps[idx].identifierString;
}

static void scanAndLoadCPD (int result, HostManager* scanner, size_t idx)
{
    if (result != 0)
        scanner->scanAsync(idx);
}

void HostManager::scanAsync(size_t idx)
{
    OwnedArray<CustomPluginDescription> foundTypes;
    auto& props = fpEditorProps[idx];
    
    if (props.pluginFileOrIdentifier == "")
        props.pluginFileOrIdentifier = props.pluginToReload;

    for (auto format : pluginFormatManager.getFormats())
    {
        if (format->fileMightContainThisPluginType (props.pluginFileOrIdentifier)
            && synthList.scanAndAddFile (props.pluginFileOrIdentifier, true, foundTypes, *format, true))
        {
            if(!foundTypes.isEmpty())
            {
                props.lastCPD = *foundTypes.getLast();
                setHostType(HostType::ExternalSynth, idx);

                if (props.hostType == HostType::ExternalSynth)
                {
                    MemoryBlock mem;
                    mem.fromBase64Encoding(props.pluginState);
                    
                    forwardedProcessors[idx].setStateInformation(mem.getData(), int(mem.getSize()));
                }
            }

            break;
        }
    }
}

void HostManager::serialize(EA::Reflector& ar) // call forwardingParameters.unLinkAll() before calling this serialize
{
    ScopedLock lock(key);
    isPluginLoading = true;
    
    if (ar.isLoading())
    {
        forwardedProcessors.ForEachWithIdx([&] (EA::Audio::ForwardingProcessor& fp, size_t idx)
        {
            if (idxToSerialize != int(idx))
                return;
            
            bool shouldScanAsync = false;
            auto& props = fpEditorProps[idx];
            int hostTypeInt = 0;
            
            if(auto eachPlugin = ar.createChild("forwardingProcessor"))
            {
                // only on daw saves this is saved
                if (! doesInvolvePresetFile)
                {
                    eachPlugin->add("savedPluginWindowPosX", props.savedPluginWindowPos.x);
                    eachPlugin->add("savedPluginWindowPosY", props.savedPluginWindowPos.y);
                    eachPlugin->add("hostedPluginWindowLastOpenState", props.hostedPluginWindowLastOpenState);
                }
                
                eachPlugin->add("identifierString", props.identifierString);
                eachPlugin->add("pluginFileOrIdentifier", props.pluginFileOrIdentifier);
                eachPlugin->add("hostType", hostTypeInt);
                eachPlugin->add("pluginState", props.pluginState);

                if(props.identifierString.isNotEmpty())
                {
                    // Usually the synthlist will be filled on an async update, so if the setStateInformation() has been called right after the plugin loading, we have to identify and manually refresh it
                    if (synthList.listStatus == ListStatus::shouldRefresh)
                        synthList.refreshExternalPluginListIfNeeded();
                    
                    auto hostTypeNew = static_cast<HostType>(hostTypeInt);
                    CustomPluginDescription newCPD;

                    if (auto cpd = synthList.getTypeForIdentifierString(props.identifierString))
                        newCPD = *cpd.get();
                    
                    else if (props.pluginFileOrIdentifier.isNotEmpty() && hostTypeInt == 3)
                    {
                        shouldScanAsync = true;
                        props.pluginToReload = props.pluginFileOrIdentifier;
                        
                        if (!RB::getDAWType().isLogic())
                            AlertWindow::showOkCancelBox(MessageBoxIconType::QuestionIcon, EASY_OBFUS_TRANS("Plugin Scan needed"), EASY_OBFUS_TRANS("The plugin you are trying to load has not been scanned yet. Click \"Ok\" to load the plugin with its saved state."), String(), String(), nullptr, ModalCallbackFunction::withParam (scanAndLoadCPD, this, idx));
                        else
                            props.errorMessage = EASY_OBFUS_TRANS("Plugin Scan needed");
                    }

                    // Lets not open the hosted plugin window if a file scan occurred, because it might come in way
                    if (shouldScanAsync)
                        props.hostedPluginWindowLastOpenState = false;
                    else
                    {
                        bool pluginChanged = newCPD.createIdentifierString() != props.lastCPD.createIdentifierString();
                        
                        if (pluginChanged || getHostType(idx) != hostTypeNew)
                        {
                            props.lastCPD = std::move(newCPD);
                            setHostType(hostTypeNew, idx);
                        }

                        if (props.hostType == HostType::ExternalSynth && fp.getPlugin() != nullptr)
                        {
                            MemoryBlock mem;
                            mem.fromBase64Encoding(props.pluginState);
                            fp.setStateInformation(mem.getData(), int(mem.getSize()));
                            
                            if (auto forwardingParamsRef = ar.createChild("forwardingParameters"))
                            {
                                for (int i = 0; i < forwardingParameters.size(); ++i)
                                {
                                    if (auto fpParam = ar.createChild("index_" + String(i)))
                                    {
                                        int linkedParamIdx = -1;
                                        String Str_linkedParamIndex = String(linkedParamIdx);
                                        fpParam->add(String("linkedParamIndex"), Str_linkedParamIndex);
                                        
                                        linkedParamIdx = Str_linkedParamIndex.getIntValue();
                                        
                                        if(linkedParamIdx > -1)
                                        {
                                            auto& synthParameters = fp.getPlugin()->getParameters();
                                            
                                            if (linkedParamIdx < synthParameters.size())
                                                forwardingParameters.uniqueLinkParam(synthParameters[linkedParamIdx], i, idx);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        });
    }
    else
    {
        forwardedProcessors.ForEachWithIdx([&] (EA::Audio::ForwardingProcessor& fp, size_t idx)
        {
            if (idxToSerialize != int(idx))
                return;
            
            auto& props = fpEditorProps[idx];
            
            if (auto eachPlugin = ar.createChild("forwardingProcessor"))
            {
                int hostTypeInt = getHostTypeInt(idx);
                props.identifierString = props.lastCPD.createIdentifierString();
                props.pluginFileOrIdentifier = props.lastCPD.fileOrIdentifier;
             
                // only on daw saves this is saved
                if (! doesInvolvePresetFile)
                {
                    eachPlugin->add("savedPluginWindowPosX", props.savedPluginWindowPos.x);
                    eachPlugin->add("savedPluginWindowPosY", props.savedPluginWindowPos.y);
                    eachPlugin->add("hostedPluginWindowLastOpenState", props.hostedPluginWindowLastOpenState);
                }
                
                eachPlugin->add("identifierString", props.identifierString);
                eachPlugin->add("pluginFileOrIdentifier", props.pluginFileOrIdentifier);
                eachPlugin->add("hostType", hostTypeInt);
            
                if(fp.hasActivePlugin())
                {
                    MemoryBlock mem;
                    fp.getStateInformation(mem);
                    props.pluginState = mem.toBase64Encoding();
                    eachPlugin->add("pluginState", props.pluginState);
                    
                    if (auto forwardingParamsRef = ar.createChild("forwardingParameters"))
                    {
                        for (int i = 0; i < forwardingParameters.size(); ++i)
                        {
                            if (auto* param = forwardingParameters.get(i))
                            {
                                if(param->getFPIndex() == idx)
                                {
                                    int linkedParamIndex = param->getLinkedParamIndex();

                                    if (linkedParamIndex > -1)
                                    {
                                        if (auto fpParam = ar.createChild("index_" + String(i)))
                                        {
                                            String Str_linkedParamIndex = String(linkedParamIndex);
                                            fpParam->add(String("linkedParamIndex"), Str_linkedParamIndex);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        });
    }

    isPluginLoading = false;
}

bool HostManager::setCPD(CustomPluginDescription cpd, size_t idx)
{
    ScopedLock lock(key);

    auto& props = fpEditorProps[idx];
    
    if (props.identifierString != cpd.createIdentifierString())
    {
        props.identifierString = cpd.createIdentifierString();
        props.pluginFileOrIdentifier = cpd.fileOrIdentifier;
        props.lastCPD = std::move(cpd);

        return true;
    }

    return false;
}

bool HostManager::setCPD(int synthListIndex, size_t idx)
{
    CustomPluginDescription cpd = *synthList.getTypeForIndex(synthListIndex).get();
    return setCPD(cpd, idx);
}

void HostManager::setHostType(HostType type, size_t idx, bool isInitPreset)
{
    closePluginEditor(idx);
    forwardingParameters.unLinkAll();
    auto& props = fpEditorProps[idx];
    auto& fp = forwardedProcessors[idx];
    
    // This below line prevents the audio callback from accessing the externalSynth or internal synth till we replace/prepare those.
    props.hostType = HostType::NoSound;
    fp.setProcessor(nullptr, this);

    if (type == HostType::ExternalSynth)
    {
        if(! replacePlugin(isInitPreset, idx))
            return;

        defaultLinkForwardingParams();
    }
    
    props.hostType = type;
}

void HostManager::forceSendSaveStateChangeAsync(ChangeDetails details)
{
    if (isPluginLoading)
        return;

    audioProcessorChanged(owner, details);
}

void HostManager::showErrorMessageForProblematicPlugin(size_t idx)
{
    auto& props = fpEditorProps[idx];
    
    if (props.errorMessage != "")
    {
        if (props.errorMessage == EASY_OBFUS_TRANS ("Plugin Scan needed"))
        {
            if (AlertWindow::showOkCancelBox(MessageBoxIconType::QuestionIcon, EASY_OBFUS_TRANS("Plugin Scan needed"), EASY_OBFUS_TRANS("The plugin you are trying to load has not been scanned yet. Click \"Ok\" to load the plugin with its saved state."), String(), String(), nullptr))
            {
                scanAndLoadCPD(1, this, idx);
            }
        }
        
        else
        {
            //if (!GS::getDAWType().isLogic()) {}
            if (props.errorMessage == EASY_OBFUS_TRANS ("No compatible plug-in format exists for this plug-in"))
            {
                props.errorMessage.clear();
                props.errorMessage << props.lastCPD.name + EASY_OBFUS_TRANS(" was not found in the specified path. Please reinstall and run the Plugin Scanner. If the problem persists, contact support@pitchinnovations.com");
            }
            
            AlertWindow::showMessageBox(MessageBoxIconType::WarningIcon, EASY_OBFUS_TRANS("Synth Matrix was unable to load ")+ props.lastCPD.name, props.errorMessage, "Okay", nullptr);
        }
        
        props.errorMessage = "";
    }
}

int HostManager::getHostTypeInt(size_t idx)
{
    return static_cast<int>(fpEditorProps[idx].hostType.load());
}

void HostManager::setFREditor(Component* editorToUse)
{
    ownerEditor = editorToUse;
    
    if(ownerEditor) ownerEditorChecker = std::make_unique<Component::BailOutChecker>(ownerEditor);
    else            ownerEditorChecker.reset();
    
    forwardedProcessors.ForEachWithIdx([&] (auto&, auto idx)
    {
        auto& props = fpEditorProps[idx];
        auto& hostedPluginWindow = props.hostedPluginWindow;
    
        // sometimes editor will have nullptr, we shall check once again if it is open
        if(isFREditorOpen() && props.hostedPluginWindowLastOpenState && hostedPluginWindow == nullptr)
        {
            if (auto messageThread = MessageManager::getInstanceWithoutCreating())
            {
                if(!messageThread->hasStopMessageBeenSent())
                    PI::callAsyncIfCompExists(ownerEditor, [&, idx] { showPluginEditor(idx);} );
            }
        }
    });
}

void HostManager::FREditorIsClosing()
{
    forwardedProcessors.ForEachWithIdx([&] (auto&, auto idx) {
        closePluginEditor(idx, true);
    });
}

void HostManager::processBlock(AudioBuffer<float>& buffer, MultiMidiBuffer& multiBuffer, EA::Vector<float> volumeIndB, EA::Vector<float> pan, EA::Vector<float> reverbSend, std::atomic<bool> revMainToggle, EA::Vector<int> reverbToggle)
{
    AudioBuffer<float> processBuffer {2, buffer.getNumSamples()}, reverbBufferIn {2, buffer.getNumSamples()}, reverbBufferOut {2, buffer.getNumSamples()};

    processBuffer.clear();
    reverbBufferIn.clear();
    reverbBufferOut.clear();
    
    for (size_t i = 0; i < forwardedProcessors.size(); i++)
    {
        auto& fp = forwardedProcessors[i];
        auto& props = fpEditorProps[i];
        processBuffer.clear();
        
        switch (props.hostType)
        {
        case HostType::InternalSampler:
            {
                if (i == 0)
                    sampler1.processBlockMix(processBuffer, multiBuffer[int(i)], volumeIndB[int(i)], pan[int(i)]);
                else if (i == 1)
                    sampler2.processBlockMix(processBuffer, multiBuffer[int(i)], volumeIndB[int(i)], pan[int(i)]);
            
                if (reverbToggle[int(i)])
                    EA::Audio::Buffers::quickMixBuffers(processBuffer, reverbBufferIn, Decibels::decibelsToGain(reverbSend[int(i)]));
                
                EA::Audio::Buffers::quickMixBuffers(processBuffer, buffer, 1.f);

                break;
            }
        case HostType::ExternalSynth:
            {
                fp.processBlockMix(processBuffer, multiBuffer[int(i)], volumeIndB[int(i)], pan[int(i)]);
                
                if (reverbToggle[int(i)])
                    EA::Audio::Buffers::quickMixBuffers(processBuffer, reverbBufferIn, Decibels::decibelsToGain(reverbSend[int(i)]));
                
                EA::Audio::Buffers::quickMixBuffers(processBuffer, buffer, 1.f);
                
                break;
            }
        case HostType::NoSound:
        default:                        break;
        }
    }
    
    // Reverb Process
    if (revMainToggle)
    {
        reverb.process(reverbBufferIn.getReadPointer(0), reverbBufferIn.getReadPointer(1), reverbBufferOut.getWritePointer(0), reverbBufferOut.getWritePointer(1), buffer.getNumSamples());
        EA::Audio::Buffers::quickMixBuffers(reverbBufferOut, buffer, 1.f);
    }
}

bool HostManager::isProcessorValid(AudioProcessor* processor)
{
    return !isPluginLoading && processor && !processor->isNonRealtime() && !processor->isSuspended();
}

void HostManager::audioProcessorParameterChanged(AudioProcessor* processor, int parameterIndex, float)
{
    if (forwardingParameters.skipParameterNumber == parameterIndex || isPluginLoading)
        return;

    if (forwardingParameters.learningAtIndex == -1)
    {
        // if this is called due to a change in the synth's parameter that is already linked with a forwarding parameter, no need to proceed further
        for (auto& param : forwardingParameters)
        {
            if (param->getLinkedParamIndex() == parameterIndex)
                return;
        }

        audioProcessorChanged(processor, AudioProcessorListener::ChangeDetails{}.withParameterInfoChanged(true));
    }
    else
    {
        auto& paramList = processor->getParameters();
        std::optional<size_t> fpIdx;
        
        forwardedProcessors.ForEachWithIdx([&](EA::Audio::ForwardingProcessor& fp, size_t idx)
        {
            if(fp.getPlugin() == processor)
                fpIdx = idx;
        });
        
        forwardingParameters.uniqueLinkParam(paramList[parameterIndex], forwardingParameters.learningAtIndex, fpIdx);
        forwardingParameters.learnNextOrStop(parameterIndex);
    }
}

void HostManager::audioProcessorChanged(AudioProcessor* processor, const ChangeDetails& details)
{
    if (callOnce && isProcessorValid(processor))
    {
        std::function<void()> queueMeIn = [&, details]()
        {
            if (owner && !owner->isNonRealtime() && !owner->isSuspended())
            {
                owner->updateHostDisplay(details);

                // needed for hosts like FL Studio and Reaper
                bool value = saveStateChange.get();
                saveStateChange.set(!value);

                callOnce = true;
            }
        };

        if (auto messageThread = MessageManager::getInstanceWithoutCreating())
        {
            if(!messageThread->hasStopMessageBeenSent())
            {
                MessageManager::callAsync(queueMeIn);
                callOnce = false;
            }
        }
    }
}

void HostManager::ForwardingEditorProperties::componentMovedOrResized(Component& /*component*/, bool wasMoved, bool /*wasResized*/)
{
    if (wasMoved)
        savedPluginWindowPos = hostedPluginWindow->getScreenPosition();
}
