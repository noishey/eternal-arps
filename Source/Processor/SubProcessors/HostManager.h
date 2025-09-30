/*
  ==============================================================================

    HostManager.h
    Created: 9 Jan 2022 11:41:56pm
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include <ea_plugin_utils/ea_plugin_utils.h>
#include <ea_audio_utils/ea_audio_utils.h>
#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>
using namespace juce;

#include <ea_data_structures/ea_data_structures.h>
#include <ea_plugin_utils/ea_plugin_utils.h>
#include "../../Hosting/CustomPluginDescription.h"
#include "../../Hosting/CustomKnownPluginList.h"
#include "../../Shared/ForwardingParameter.h"
#include "../../GUI/WindowComponents/HostedPluginWindow/HostedPluginWindow.h"
#include "../../Hosting/ForwardingProcessors.h"
#include "../../Hosting/DAWType.h"
#include "MultiMidiBuffer.h"

enum class HostType
{
    NoSound = 1,
    InternalSampler = 2,
    ExternalSynth = 3
};

//Responsible for managing / hosting the processor that the synth preset represents.
class HostManager : public AudioProcessorListener // Listens to the hosted synth
{
public:
    HostManager(ForwardingProcessors& fpToUse, PI::dsp::Sampler& sampler1, PI::dsp::Sampler& sampler2, PI::dsp::RoomReverb& reverb, AudioProcessor* ownerToUse, EA::Audio::BoolParam& stateChangeToUse, ForwardingParameters& forwardingParametersToUse);
    
    void defaultLinkForwardingParams();
    void setWrapperType(String format);

    void setNonRealtime(size_t idx, bool isNonRealtime) noexcept;
    void prepareToPlay(double sampleRate, int maximumExpectedSamplesPerBlock);

    // Plugin Editor related functions
    void showHidePluginEditor(size_t editorIdx, bool shouldEditorStayOpen);
    void showPluginEditor(size_t editorIdx);    // Opens the hosted plugin's GUI only if FC editor window is open
    bool isFREditorOpen();
    void bringFAEditorToFront(bool shouldGrabKeyboardFocus = false);
    void bringAllPluginWindowToFront();
    void bringPluginWindowToFront(size_t editorIdx);
    void closePluginEditor(size_t editorIdx, bool dontSendNotification = false);

    // Threadsafe way of getting the value
    String getIdentifierString(size_t idx);
    
    // Set these variables before serializing this object
    bool doesInvolvePresetFile = true;
    int idxToSerialize = -1;
    void serialize(EA::Reflector& ar);
    
    bool replacePlugin(bool isInitPreset, size_t idx); // Update lastCPD before calling this function
    bool setCPD(CustomPluginDescription cpd, size_t idx);
    bool setCPD(int synthListIndex, size_t idx);
    
    void setHostType(HostType type, size_t idx, bool isInitPreset = false);
    int getHostTypeInt(size_t idx);
    HostType getHostType(size_t idx) { return fpEditorProps[idx].hostType.load(); }
    void scanAsync(size_t idx);

    // Has to be set so that when Plugin window is closed, a checker will check if FA editor is open and will transfer the keyboard focus to it
    void setFREditor(Component* editorToUse);

    // Called when the FR window is closing
    void FREditorIsClosing();

    void processBlock(AudioBuffer<float>& buffer, MultiMidiBuffer& midiMessages, EA::Vector<float> volumeIndB, EA::Vector<float> pan, EA::Vector<float> reverbSend, std::atomic<bool> revMainToggle, EA::Vector<int> reverbToggle);

    bool isProcessorValid(AudioProcessor* processor);

    // Hosted Processor listener funcs
    void audioProcessorParameterChanged (AudioProcessor* processor, int parameterIndex, float newValue) override;
    void audioProcessorChanged (AudioProcessor* processor, const ChangeDetails& details) override;
    void audioProcessorParameterChangeGestureBegin(AudioProcessor* /*processor*/, int /*parameterIndex*/) override {}
    void audioProcessorParameterChangeGestureEnd(AudioProcessor* /*processor*/, int /*parameterIndex*/) override {}

    // Called by FC when something is changed and the DAW should offer the user to save while closing the project
    void forceSendSaveStateChangeAsync(ChangeDetails details = AudioPluginInstance::ChangeDetails{}.withNonParameterStateChanged (true));

    Component* ownerEditor = nullptr;
    
    struct ForwardingEditorProperties : public ComponentListener // Listens to the hosted synth's plugin window
    {
        Point<int> savedPluginWindowPos {-1, 200};
        CustomPluginDescription lastCPD;
        // Represents whether the hosted synth's GUI is open or closed
        bool hostedPluginWindowLastOpenState = true;
        std::unique_ptr<HostedPluginWindow> hostedPluginWindow;
        
        String identifierString, pluginState, pluginFileOrIdentifier, pluginToReload;
        
        std::atomic<HostType> hostType = HostType::NoSound;
        
        // Hosted synths editor listener func
        void componentMovedOrResized(Component& component, bool wasMoved, bool wasResized) override;
        
        String errorMessage = "";
    };
    
    void showErrorMessageForProblematicPlugin(size_t props);
    
    std::unordered_map<size_t, ForwardingEditorProperties> fpEditorProps;   /// Dict< ForwardingProcessors idx, ForwardingEditorProperties >
    
    CustomKnownPluginList synthList;
    
    AudioPluginFormatManager& getPluginFormatManager() { return pluginFormatManager; }
private:

    AudioProcessor* owner;
    EA::Audio::BoolParam& saveStateChange;
    ForwardingParameters& forwardingParameters;

    std::unique_ptr<Component::BailOutChecker> ownerEditorChecker;
    AudioPluginFormatManager pluginFormatManager;
public:
    ForwardingProcessors& forwardedProcessors;
    
private:
    PI::dsp::Sampler& sampler1;
    PI::dsp::Sampler& sampler2;
    PI::dsp::RoomReverb& reverb;

    // Lock to secure identifierString read writes
    CriticalSection key;

    std::atomic<bool> isPluginLoading{false};
    bool callOnce{ true };
};
