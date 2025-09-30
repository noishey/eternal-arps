/*
  ==============================================================================

   This file is part of the JUCE library.
   Copyright (c) 2022 - Raw Material Software Limited

   JUCE is an open source library subject to commercial or open-source
   licensing.

   By using JUCE, you agree to the terms of both the JUCE 7 End-User License
   Agreement and JUCE Privacy Policy.

   End User License Agreement: www.juce.com/juce-7-licence
   Privacy Policy: www.juce.com/juce-privacy-policy

   Or: You may also use this code under the terms of the GPL v3 (see
   www.gnu.org/licenses).

   JUCE IS PROVIDED "AS IS" WITHOUT ANY WARRANTY, AND ALL WARRANTIES, WHETHER
   EXPRESSED OR IMPLIED, INCLUDING MERCHANTABILITY AND FITNESS FOR PURPOSE, ARE
   DISCLAIMED.

  ==============================================================================
*/

#pragma once
#include <juce_audio_plugin_client/detail/juce_CreatePluginFilter.h>
#include "AudioDeviceSelectorComp.h"
#include "BMIDIManager.h"
#include "CustomAudioProcessorPlayer.h"
#include "../../Backgrounds/PluginLnF.h"
#include "../../Backgrounds/Colors.h"

namespace PI
{
    using namespace juce;
//==============================================================================
/**
    An object that creates and plays a standalone instance of an AudioProcessor.

    The object will create your processor using the same createPluginFilter()
    function that the other plugin wrappers use, and will run it through the
    computer's audio/MIDI devices using AudioDeviceManager and AudioProcessorPlayer.

    @tags{Audio}
*/

class StandalonePluginHolder    : private AudioIODeviceCallback,
                                  private Timer,
                                  private Value::Listener
{
public:
    //==============================================================================
    /** Structure used for the number of inputs and outputs. */
    struct PluginInOuts   { short numIns, numOuts; };

    //==============================================================================
    /** Creates an instance of the default plugin.

        The settings object can be a PropertySet that the class should use to store its
        settings - the takeOwnershipOfSettings indicates whether this object will delete
        the settings automatically when no longer needed. The settings can also be nullptr.

        A default device name can be passed in.

        Preferably a complete setup options object can be used, which takes precedence over
        the preferredDefaultDeviceName and allows you to select the input & output device names,
        sample rate, buffer size etc.

        In all instances, the settingsToUse will take precedence over the "preferred" options if not null.
    */
    StandalonePluginHolder (VirtualMIDIPortManager& virtualMIDIPortManagerToUse,
                            PropertySet* settingsToUse,
                            bool takeOwnershipOfSettings = true,
                            const String& preferredDefaultDeviceName = String(),
                            const AudioDeviceManager::AudioDeviceSetup* preferredSetupOptions = nullptr,
                            const juce::Array<PluginInOuts>& channels = juce::Array<PluginInOuts>()
                            )

        : settings (settingsToUse, takeOwnershipOfSettings),
          virtualMIDIPortManager (virtualMIDIPortManagerToUse),
          player(virtualMIDIPortManagerToUse),
          channelConfiguration (channels)
    {
        shouldMuteInput.addListener (this);
        shouldMuteInput = ! isInterAppAudioConnected();

        createPlugin();

        auto inChannels = (channelConfiguration.size() > 0 ? channelConfiguration[0].numIns
                                                           : processor->getMainBusNumInputChannels());

        if (preferredSetupOptions != nullptr)
            options.reset (new AudioDeviceManager::AudioDeviceSetup (*preferredSetupOptions));

        auto audioInputRequired = (inChannels > 0);

        if (audioInputRequired && RuntimePermissions::isRequired (RuntimePermissions::recordAudio)
            && ! RuntimePermissions::isGranted (RuntimePermissions::recordAudio))
            RuntimePermissions::request (RuntimePermissions::recordAudio,
                                         [this, preferredDefaultDeviceName] (bool granted) { init (granted, preferredDefaultDeviceName); });
        else
        {
            #if JUCE_WINDOWS && JUCE_USE_WINRT_MIDI
                delayedInit = true; startTimer(200);
            #else 
                init (audioInputRequired, preferredDefaultDeviceName);
            #endif
        }
    }

    void init (bool enableAudioInput, const String& preferredDefaultDeviceName)
    {
        setupAudioDevices (enableAudioInput, preferredDefaultDeviceName, options.get());
    
        lastMidiInputDevices = MidiInput::getAvailableDevices();

        #if JUCE_DEBUG
             reloadPluginState();
        #endif

        startPlaying();

        startTimer (500);
    }

    ~StandalonePluginHolder() override
    {
        stopTimer();

        deletePlugin();
        shutDownAudioDevices();
    }

    //==============================================================================
    virtual void createPlugin()
    {
        processor = createPluginFilterOfType(AudioProcessor::wrapperType_Standalone);
        processor->disableNonMainBuses();
        processor->setRateAndBufferSizeDetails (44100, 512);

        processorHasPotentialFeedbackLoop = (getNumInputChannels() > 0 && getNumOutputChannels() > 0);
    }

    virtual void deletePlugin()
    {
        stopPlaying();
        processor = nullptr;
    }

    int getNumInputChannels() const
    {
        if (processor == nullptr)
            return 0;

        return (channelConfiguration.size() > 0 ? channelConfiguration[0].numIns
                                                : processor->getMainBusNumInputChannels());
    }

    int getNumOutputChannels() const
    {
        if (processor == nullptr)
            return 0;

        return (channelConfiguration.size() > 0 ? channelConfiguration[0].numOuts
                                                : processor->getMainBusNumOutputChannels());
    }

    //==============================================================================
    Value& getMuteInputValue()                           { return shouldMuteInput; }
    bool getProcessorHasPotentialFeedbackLoop() const    { return processorHasPotentialFeedbackLoop; }
    void valueChanged (Value& value) override            { muteInput = (bool) value.getValue(); }

    //==============================================================================

    //==============================================================================
    void startPlaying()
    {
        player.setProcessor (processor.get());

       #if JucePlugin_Enable_IAA && JUCE_IOS
        if (auto device = dynamic_cast<iOSAudioIODevice*> (deviceManager.getCurrentAudioDevice()))
        {
            processor->setPlayHead (device->getAudioPlayHead());
            device->setMidiMessageCollector (&player.getMidiMessageCollector());
        }
       #endif
    }

    void stopPlaying()
    {
        player.setProcessor (nullptr);
    }

    //==============================================================================
    /** Shows an audio properties dialog box modally. */
    void showAudioSettingsDialog()
    {
        DialogWindow::LaunchOptions o;

        int maxNumInputs = 0, maxNumOutputs = 0;

        if (channelConfiguration.size() > 0)
        {
            auto& defaultConfig = channelConfiguration.getReference (0);

            maxNumInputs  = jmax (0, (int) defaultConfig.numIns);
            maxNumOutputs = jmax (0, (int) defaultConfig.numOuts);
        }

        if (auto* bus = processor->getBus (true, 0))
            maxNumInputs = jmax (0, bus->getDefaultLayout().size());

        if (auto* bus = processor->getBus (false, 0))
            maxNumOutputs = jmax (0, bus->getDefaultLayout().size());

        auto content = std::make_unique<SettingsComponent> (*this, deviceManager, maxNumInputs, maxNumOutputs);
        content->setSize (600, 650);
        content->setToRecommendedSize();

        o.content.setOwned (content.release());

        o.dialogTitle                   = EASY_OBFUS_TRANS("Audio/MIDI Settings");
        o.dialogBackgroundColour        = audioMidiOptionsLnF.findColour (ResizableWindow::backgroundColourId);
        o.escapeKeyTriggersCloseButton  = true;
        o.useNativeTitleBar             = false;
        o.resizable                     = false;

        
        if (auto* dialogWindowToLaunch = o.launchAsync()) 
            dialogWindowToLaunch->setLookAndFeel(&audioMidiOptionsLnF);
    }

    void saveAudioDeviceState()
    {
        if (settings != nullptr)
        {
            auto xml = deviceManager.createStateXml();

            settings->setValue (EASY_OBFUS("audioSetup"), xml.get());

           #if ! (JUCE_IOS || JUCE_ANDROID)
            settings->setValue (EASY_OBFUS("shouldMuteInput"), (bool) shouldMuteInput.getValue());
           #endif

            settings->setValue(EASY_OBFUS("shouldUseVirtualPort"), virtualMIDIPortManager.isVirtualPortAvailableAndShouldBeUsed());
        }
    }

    void reloadAudioDeviceState (bool enableAudioInput,
                                 const String& preferredDefaultDeviceName,
                                 const AudioDeviceManager::AudioDeviceSetup* preferredSetupOptions)
    {
        std::unique_ptr<XmlElement> savedState;

        if (settings != nullptr)
        {
            savedState = settings->getXmlValue (EASY_OBFUS("audioSetup"));

           #if ! (JUCE_IOS || JUCE_ANDROID)
            shouldMuteInput.setValue (settings->getBoolValue (EASY_OBFUS("shouldMuteInput"), true));
           #endif

            virtualMIDIPortManager.useVirtualPort(settings->getBoolValue(EASY_OBFUS("shouldUseVirtualPort"), true));
        }

        auto inputChannels  = getNumInputChannels();
        auto outputChannels = getNumOutputChannels();

        if (inputChannels == 0 && outputChannels == 0 && processor->isMidiEffect())
        {
            // add a dummy output channel for MIDI effect plug-ins so they can receive audio callbacks
            outputChannels = 1;
        }

        deviceManager.initialise (enableAudioInput ? inputChannels : 0,
                                  outputChannels,
                                  savedState.get(),
                                  true,
                                  preferredDefaultDeviceName,
                                  preferredSetupOptions);
    }

    //==============================================================================
    void savePluginState()
    {
        if (settings != nullptr && processor != nullptr)
        {
            MemoryBlock data;
            processor->getStateInformation (data);

            settings->setValue (EASY_OBFUS("StandalonePluginState"), data.toBase64Encoding());
        }
    }

    void reloadPluginState()
    {
        if (settings != nullptr)
        {
            MemoryBlock data;

            if (data.fromBase64Encoding (settings->getValue (EASY_OBFUS("StandalonePluginState"))) && data.getSize() > 0)
                processor->setStateInformation (data.getData(), (int) data.getSize());
        }
    }

    //==============================================================================
    void switchToHostApplication()
    {
       #if JUCE_IOS
        if (auto device = dynamic_cast<iOSAudioIODevice*> (deviceManager.getCurrentAudioDevice()))
            device->switchApplication();
       #endif
    }

    bool isInterAppAudioConnected()
    {
       #if JUCE_IOS
        if (auto device = dynamic_cast<iOSAudioIODevice*> (deviceManager.getCurrentAudioDevice()))
            return device->isInterAppAudioConnected();
       #endif

        return false;
    }

    Image getIAAHostIcon (int size)
    {
       #if JUCE_IOS && JucePlugin_Enable_IAA
        if (auto device = dynamic_cast<iOSAudioIODevice*> (deviceManager.getCurrentAudioDevice()))
            return device->getIcon (size);
       #else
        ignoreUnused (size);
       #endif

        return {};
    }

    static StandalonePluginHolder* getInstance();

    //==============================================================================
    OptionalScopedPointer<PropertySet> settings;
    std::unique_ptr<AudioProcessor> processor;
    AudioDeviceManager deviceManager;
    bool isAudioDeviceStopped = false, noMIDIInputsEnabled = false, noMIDIOutputEnabled = false, oneTimeNotification = false;
    String oneTimeNotificationString = EASY_OBFUS("INIT");
    int updateNotification = 0;
    VirtualMIDIPortManager& virtualMIDIPortManager;
    PI::AudioProcessorPlayer player;
    juce::Array<PluginInOuts> channelConfiguration;

    // avoid feedback loop by default
    bool processorHasPotentialFeedbackLoop = true;
    std::atomic<bool> muteInput { true };
    Value shouldMuteInput;
    AudioBuffer<float> emptyBuffer;

    std::unique_ptr<AudioDeviceManager::AudioDeviceSetup> options;
    juce::Array<MidiDeviceInfo> lastMidiInputDevices;

    std::unique_ptr<FileChooser> stateFileChooser;

    bool delayedInit = false;

    // Used by options window and settings component
    PI::DocumentWindowLnF audioMidiOptionsLnF;

private:
    /*  This class can be used to ensure that audio callbacks use buffers with a
        predictable maximum size.

        On some platforms (such as iOS 10), the expected buffer size reported in
        audioDeviceAboutToStart may be smaller than the blocks passed to
        audioDeviceIOCallbackWithContext. This can lead to out-of-bounds reads if the render
        callback depends on additional buffers which were initialised using the
        smaller size.

        As a workaround, this class will ensure that the render callback will
        only ever be called with a block with a length less than or equal to the
        expected block size.
    */
    class CallbackMaxSizeEnforcer  : public AudioIODeviceCallback
    {
    public:
        explicit CallbackMaxSizeEnforcer (AudioIODeviceCallback& callbackIn)
            : inner (callbackIn) {}

        void audioDeviceAboutToStart (AudioIODevice* device) override
        {
            maximumSize = device->getCurrentBufferSizeSamples();
            storedInputChannels .resize ((size_t) device->getActiveInputChannels() .countNumberOfSetBits());
            storedOutputChannels.resize ((size_t) device->getActiveOutputChannels().countNumberOfSetBits());

            inner.audioDeviceAboutToStart (device);
        }

        void audioDeviceIOCallbackWithContext (const float* const* inputChannelData,
                                               int numInputChannels,
                                               float* const* outputChannelData,
                                               int numOutputChannels,
                                               int numSamples,
                                               const AudioIODeviceCallbackContext& context) override
        {
            jassertquiet ((int) storedInputChannels.size()  == numInputChannels);
            jassertquiet ((int) storedOutputChannels.size() == numOutputChannels);

            int position = 0;

            while (position < numSamples)
            {
                const auto blockLength = jmin (maximumSize, numSamples - position);

                initChannelPointers (inputChannelData,  storedInputChannels,  position);
                initChannelPointers (outputChannelData, storedOutputChannels, position);

                inner.audioDeviceIOCallbackWithContext (storedInputChannels.data(),
                                                        (int) storedInputChannels.size(),
                                                        storedOutputChannels.data(),
                                                        (int) storedOutputChannels.size(),
                                                        blockLength,
                                                        context);

                position += blockLength;
            }
        }

        void audioDeviceStopped() override
        {
            inner.audioDeviceStopped();
        }

    private:
        struct GetChannelWithOffset
        {
            int offset;

            template <typename Ptr>
            auto operator() (Ptr ptr) const noexcept -> Ptr { return ptr + offset; }
        };

        template <typename Ptr, typename Vector>
        void initChannelPointers (Ptr&& source, Vector&& target, int offset)
        {
            std::transform (source, source + target.size(), target.begin(), GetChannelWithOffset { offset });
        }

        AudioIODeviceCallback& inner;
        int maximumSize = 0;
        std::vector<const float*> storedInputChannels;
        std::vector<float*> storedOutputChannels;
    };

    CallbackMaxSizeEnforcer maxSizeEnforcer { *this };

    //==============================================================================
    class SettingsComponent : public Component
    {
    public:
        SettingsComponent (StandalonePluginHolder& pluginHolder,
                           AudioDeviceManager& deviceManagerToUse,
                           int maxAudioInputChannels,
                           int maxAudioOutputChannels)
            : owner (pluginHolder),
              deviceSelector (deviceManagerToUse,
                              pluginHolder.virtualMIDIPortManager,
                              0, maxAudioInputChannels,
                              0, maxAudioOutputChannels,
                              true,
                              (pluginHolder.processor.get() != nullptr && pluginHolder.processor->producesMidi()),
                              true, false),
              shouldMuteLabel  (EASY_OBFUS("Feedback Loop:"), EASY_OBFUS("Feedback Loop:")),
              shouldMuteButton (EASY_OBFUS("Mute audio input"))
        {
            setOpaque (true);

            shouldMuteButton.setClickingTogglesState (true);
            shouldMuteButton.getToggleStateValue().referTo (owner.shouldMuteInput);

            addAndMakeVisible (deviceSelector);

            if (owner.getProcessorHasPotentialFeedbackLoop())
            {
                addAndMakeVisible (shouldMuteButton);
                addAndMakeVisible (shouldMuteLabel);

                shouldMuteLabel.attachToComponent (&shouldMuteButton, true);
                shouldMuteLabel.setJustificationType(Justification::centredRight);
            }
        }

        void paint (Graphics& g) override
        {
            g.fillAll (Colors::keyColourGrey());
        }

        void resized() override
        {
            const ScopedValueSetter<bool> scope (isResizing, true);

            auto r = getLocalBounds();

            if (owner.getProcessorHasPotentialFeedbackLoop())
            {
                auto itemHeight = deviceSelector.getItemHeight();
                auto extra = r.removeFromTop (itemHeight);

                auto seperatorHeight = (itemHeight >> 1);
                shouldMuteButton.setBounds (juce::Rectangle<int> (extra.proportionOfWidth (0.25f), seperatorHeight,
                                                            extra.proportionOfWidth (0.70f), deviceSelector.getItemHeight()));

                r.removeFromTop (seperatorHeight);
            }

            deviceSelector.setBounds (r);
        }

        void childBoundsChanged (Component* childComp) override
        {
            if (! isResizing && childComp == &deviceSelector)
                setToRecommendedSize();
        }

        void setToRecommendedSize()
        {
            const auto extraHeight = [&]
            {
                if (! owner.getProcessorHasPotentialFeedbackLoop())
                    return 0;

                const auto itemHeight = deviceSelector.getItemHeight();
                const auto separatorHeight = (itemHeight >> 1);
                return itemHeight + separatorHeight;
            }();

            setSize (getWidth(), deviceSelector.getHeight() + extraHeight);
        }

    private:
        //==============================================================================
        StandalonePluginHolder& owner;
        PI::AudioDeviceSelectorComponent deviceSelector;
        Label shouldMuteLabel;
        ToggleButton shouldMuteButton;
        bool isResizing = false;

        //==============================================================================
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SettingsComponent)
    };

    //==============================================================================
    void audioDeviceIOCallbackWithContext (const float* const* inputChannelData,
                                           int numInputChannels,
                                           float* const* outputChannelData,
                                           int numOutputChannels,
                                           int numSamples,
                                           const AudioIODeviceCallbackContext& context) override
    {
        if (muteInput)
        {
            emptyBuffer.clear();
            inputChannelData = emptyBuffer.getArrayOfReadPointers();
        }

        player.audioDeviceIOCallbackWithContext (inputChannelData,
                                                 numInputChannels,
                                                 outputChannelData,
                                                 numOutputChannels,
                                                 numSamples,
                                                 context);
    }

    void audioDeviceAboutToStart (AudioIODevice* device) override
    {
        emptyBuffer.setSize (device->getActiveInputChannels().countNumberOfSetBits(), device->getCurrentBufferSizeSamples());
        emptyBuffer.clear();

        player.audioDeviceAboutToStart (device);
        player.setMidiOutput (deviceManager.getDefaultMidiOutput());

        isAudioDeviceStopped = false; updateNotification++;
    }

    void audioDeviceStopped() override
    {
        player.setMidiOutput (nullptr);
        player.audioDeviceStopped();
        emptyBuffer.setSize (0, 0);

        isAudioDeviceStopped = true; updateNotification++;
    }

    //==============================================================================
    void setupAudioDevices (bool enableAudioInput,
                            const String& preferredDefaultDeviceName,
                            const AudioDeviceManager::AudioDeviceSetup* preferredSetupOptions)
    {
        deviceManager.addAudioCallback (&maxSizeEnforcer);
        deviceManager.addMidiInputDeviceCallback ({}, &player);

        reloadAudioDeviceState (enableAudioInput, preferredDefaultDeviceName, preferredSetupOptions);
    }

    void shutDownAudioDevices()
    {
        saveAudioDeviceState();

        deviceManager.removeMidiInputDeviceCallback ({}, &player);
        deviceManager.removeAudioCallback (&maxSizeEnforcer);
    }

    void timerCallback() override
    {
        auto newMidiInputDevices = MidiInput::getAvailableDevices();
        auto* defaultOutput = deviceManager.getDefaultMidiOutput();

        // Happens on Windows when WINRT MIDI is enabled
        if (delayedInit)
        {
            auto newMidiOutputDevices = MidiInput::getAvailableDevices();
            
            // The WINRT engine is not ready yet. Wait.
            if (newMidiInputDevices.isEmpty() && newMidiOutputDevices.isEmpty()) return;
            
            init(true, String()); 
            delayedInit = false; 
        }

        // Auto MIDI updatation - Disable the unplugged ones, will enable the newly connected MIDI keyboard automatically
        if (newMidiInputDevices != lastMidiInputDevices)
        {
            auto isThisANewlyConnectedValidDevice = [&](MidiDeviceInfo& newDevice) -> bool
            {
                return (!lastMidiInputDevices.contains(newDevice)) &&
                    (!newDevice.name.containsIgnoreCase(virtualMIDIPortManager.getMIDIOutPortName())) &&
                    (!newDevice.name.containsIgnoreCase(EASY_OBFUS("loopmidi"))) &&
                    (!newDevice.name.containsIgnoreCase(EASY_OBFUS("port"))) &&
                    (!newDevice.name.containsIgnoreCase(EASY_OBFUS("iac"))) &&
                    (!newDevice.name.containsIgnoreCase(EASY_OBFUS("bus")));
            };

            auto isThisAnUnpluggedDeviceThatWasPreviouslyEnabled = [&](MidiDeviceInfo& oldDevice) -> bool
            {
                return !newMidiInputDevices.contains(oldDevice);
            };

            // Detects if any MIDI devices are unplugged
            for (auto& oldDevice : lastMidiInputDevices)
            {
                if (isThisAnUnpluggedDeviceThatWasPreviouslyEnabled(oldDevice))
                {
                    // Disable old device which was enabled and now unavailable
                    deviceManager.setMidiInputDeviceEnabled(oldDevice.identifier, false);

                    if (defaultOutput != nullptr && defaultOutput->getIdentifier() == oldDevice.identifier)
                        
                        #if JUCE_USE_WINRT
                            deviceManager.setDefaultMidiOutputDevice(EASY_OBFUS("4SetToNoOutput2133")); // dummy text sent to just make the callback
                        #else 
                            deviceManager.setDefaultMidiOutputDevice ({});
                        #endif
                }
            }

            // Detects if any MIDI devices are newly plugged in
            for (auto& newDevice : newMidiInputDevices)
            {
                if (isThisANewlyConnectedValidDevice(newDevice))
                {
                    // Enable the new device
                    deviceManager.setMidiInputDeviceEnabled(newDevice.identifier, true);
                }
            }

            // Send out notifications when a MIDI device is unplugged
            String unplugStr, pluggedInStr;
            int putComma = 0;

            auto addEntry = [&](juce::String& str, const juce::String& newStr)
            {
                if (putComma > 0) str += ", ";
                str += newStr;
                putComma++;
            };

            // Detects if any MIDI devices are unplugged
            for (auto& oldDevice : lastMidiInputDevices)
            {
                if (isThisAnUnpluggedDeviceThatWasPreviouslyEnabled(oldDevice))
                    addEntry(unplugStr, oldDevice.name);
            }

            // Correcting grammar
            if(unplugStr.isNotEmpty()) 
                unplugStr += (putComma > 1) ? " have been unplugged. " : " has been unplugged. ";

            putComma = 0;
            for (auto& newDevice : newMidiInputDevices)
            {
                if (isThisANewlyConnectedValidDevice(newDevice))
                    addEntry(pluggedInStr, newDevice.name);
            }

            if (pluggedInStr.isNotEmpty()) 
                pluggedInStr += ( putComma > 1 ? " have been plugged in. " : " has been plugged in. ");

            if (unplugStr.isNotEmpty() || pluggedInStr.isNotEmpty())
            {
                updateNotification++;
                oneTimeNotification = true;
                oneTimeNotificationString = unplugStr + pluggedInStr;
            }            
            
            lastMidiInputDevices = newMidiInputDevices;
        }

        // Disables the selected midi output device from the midi input available   ======================================================================

        auto outputIdentifier = deviceManager.getDefaultMidiOutputIdentifier();

        #if JUCE_USE_WINRT_MIDI && JUCE_WINDOWS
            //if ((!noMIDIOutputEnabled) && (!noMIDIInputsEnabled))
            deviceManager.setMidiInputDeviceEnabled(outputIdentifier, false); 
        #else 
            String outputName = "Not available";

            if (defaultOutput) outputName = defaultOutput->getName();

            for (auto& input : newMidiInputDevices)
            {
                if (input.name == outputName)
                    deviceManager.setMidiInputDeviceEnabled(input.identifier, false);
            }
        #endif 
        

        // Check if atleast one MIDI input is enabled   ======================================================================
        
        auto atleastOneMIDIisEnabled = [&] () -> bool
        {
            for (auto& item : newMidiInputDevices)
            {
                if (deviceManager.isMidiInputDeviceEnabled(item.identifier))
                    return true;
            }

            return false;
        };

        // Refresh Notification if necessary  =======================================================================================
        
        if (noMIDIInputsEnabled == atleastOneMIDIisEnabled())
        {
            noMIDIInputsEnabled = !atleastOneMIDIisEnabled();
            updateNotification++;
        }
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StandalonePluginHolder)
};

//==============================================================================
/**
    A class that can be used to run a simple standalone application containing your filter.

    Just create one of these objects in your JUCEApplicationBase::initialise() method, and
    let it do its work. It will create your filter object using the same createPluginFilter() function
    that the other plugin wrappers use.

    @tags{Audio}
*/
class StandaloneFilterWindow    : public DocumentWindow,
                                  private Button::Listener
{
public:
    //==============================================================================
    typedef StandalonePluginHolder::PluginInOuts PluginInOuts;

    //==============================================================================
    /** Creates a window with a given title and colour.
        The settings object can be a PropertySet that the class should use to
        store its settings (it can also be null). If takeOwnershipOfSettings is
        true, then the settings object will be owned and deleted by this object.
    */
    StandaloneFilterWindow (const String& title,
                            VirtualMIDIPortManager& virtualMIDIPortManager,
                            Colour backgroundColour,
                            PropertySet* settingsToUse,
                            bool takeOwnershipOfSettings,
                            const String& preferredDefaultDeviceName = String(),
                            const AudioDeviceManager::AudioDeviceSetup* preferredSetupOptions = nullptr,
                            LookAndFeel* documentWindowlnF = nullptr,
                            const juce::Array<PluginInOuts>& constrainToConfiguration = {}
                            )
        : DocumentWindow (title, backgroundColour, DocumentWindow::minimiseButton | DocumentWindow::closeButton),
          optionsButton (EASY_OBFUS("Audio/MIDI Settings"))
    {
        setLookAndFeel(documentWindowlnF);

       #if JUCE_IOS || JUCE_ANDROID
        setTitleBarHeight (0);
       #else
        setTitleBarButtonsRequired (DocumentWindow::minimiseButton | DocumentWindow::closeButton, false);
        optionsButton.setMouseClickGrabsKeyboardFocus(false);
        optionsButton.setWantsKeyboardFocus(false);
        Component::addAndMakeVisible (optionsButton);
        optionsButton.addListener (this);
        optionsButton.setTriggeredOnMouseDown (true);
       #endif

        pluginHolder.reset (new StandalonePluginHolder (virtualMIDIPortManager, settingsToUse, takeOwnershipOfSettings,
                                                        preferredDefaultDeviceName, preferredSetupOptions,
                                                        constrainToConfiguration));

       #if JUCE_IOS || JUCE_ANDROID
        setFullScreen (true);
        updateContent();
       #else
        updateContent();

        const auto windowScreenBounds = [this]() -> juce::Rectangle<int>
        {
            const auto width = getWidth();
            const auto height = getHeight();

            const auto& displays = Desktop::getInstance().getDisplays();

            if (auto* props = pluginHolder->settings.get())
            {
                constexpr int defaultValue = -100;

                const auto x = props->getIntValue (EASY_OBFUS("windowX"), defaultValue);
                const auto y = props->getIntValue (EASY_OBFUS("windowY"), defaultValue);

                if (x != defaultValue && y != defaultValue)
                {
                    const auto screenLimits = displays.getDisplayForRect ({ x, y, width, height })->userArea;

                    return { jlimit (screenLimits.getX(), jmax (screenLimits.getX(), screenLimits.getRight()  - width),  x),
                             jlimit (screenLimits.getY(), jmax (screenLimits.getY(), screenLimits.getBottom() - height), y),
                             width, height };
                }
            }

            const auto displayArea = displays.getPrimaryDisplay()->userArea;

            return { displayArea.getCentreX() - width / 2,
                     displayArea.getCentreY() - height / 2,
                     width, height };
        }();

        setBoundsConstrained (windowScreenBounds);

        if (auto* processor = getAudioProcessor())
            if (auto* editor = processor->getActiveEditor())
                setResizable (editor->isResizable(), false);
       #endif
    }

    ~StandaloneFilterWindow() override
    {
       #if (! JUCE_IOS) && (! JUCE_ANDROID)
        if (auto* props = pluginHolder->settings.get())
        {
            props->setValue (EASY_OBFUS("windowX"), getX());
            props->setValue (EASY_OBFUS("windowY"), getY());
            props->setValue (EASY_OBFUS("windowW"), getWidth());
            props->setValue (EASY_OBFUS("windowH"), getHeight());
        }
       #endif

        pluginHolder->stopPlaying();
        clearContentComponent();
        pluginHolder = nullptr;
    }

    //==============================================================================
    AudioProcessor* getAudioProcessor() const noexcept      { return pluginHolder->processor.get(); }
    AudioDeviceManager& getDeviceManager() const noexcept   { return pluginHolder->deviceManager; }

    /** Deletes and re-creates the plugin, resetting it to its default state. */
    void resetToDefaultState()
    {
        pluginHolder->stopPlaying();
        clearContentComponent();
        pluginHolder->deletePlugin();

        if (auto* props = pluginHolder->settings.get())
            props->removeValue (EASY_OBFUS("StandalonePluginState"));

        pluginHolder->createPlugin();
        updateContent();
        pluginHolder->startPlaying();
    }

    //==============================================================================
    void closeButtonPressed() override
    {
        #if JUCE_DEBUG
            pluginHolder->savePluginState();
        #endif

        JUCEApplicationBase::quit();
    }

    void resized() override
    {
        DocumentWindow::resized();
        optionsButton.setBounds (3, 3, 130, getTitleBarHeight() - 4);
    }

    virtual StandalonePluginHolder* getPluginHolder()    { return pluginHolder.get(); }

    std::unique_ptr<StandalonePluginHolder> pluginHolder;
    TextButton optionsButton;

private:    
    void updateContent()
    {
        auto* content = new MainContentComponent (*this);

       #if JUCE_IOS || JUCE_ANDROID
        constexpr auto resizeAutomatically = false;
       #else
        constexpr auto resizeAutomatically = true;
       #endif

        setContentOwned (content, resizeAutomatically);
    }

    void buttonClicked (Button*) override 
    {
        pluginHolder->showAudioSettingsDialog(); 
    }    

    //==============================================================================
    class MainContentComponent  : public Component,
                                  private Button::Listener,
                                  private ComponentListener
    {
    public:
        MainContentComponent (StandaloneFilterWindow& filterWindow)
            : owner (filterWindow), notificationArea (this),
              editor (owner.getAudioProcessor()->hasEditor() ? owner.getAudioProcessor()->createEditorIfNeeded()
                                                             : new GenericAudioProcessorEditor (*owner.getAudioProcessor()))
        {

            setName(EASY_OBFUS("MainContentComponent"));
            setWantsKeyboardFocus(false);

            if (editor != nullptr)
            {
                editor->addComponentListener (this);
                //componentMovedOrResized (*editor, false, true);

                addAndMakeVisible (editor.get());
            }

            addChildComponent (notificationArea);
            showHideNotification ();
            setInterceptsMouseClicks(false, true);
        }

        ~MainContentComponent() override
        {
            if (editor != nullptr)
            {
                editor->removeComponentListener (this);
                owner.pluginHolder->processor->editorBeingDeleted (editor.get());
                editor = nullptr;
            }
        }

        void resized() override
        {
            auto r = getLocalBounds();

            if (shouldShowNotification)
                notificationArea.setBounds (r.removeFromTop (NotificationArea::height));

            if (editor != nullptr)
            {
                const auto newPos = r.getTopLeft().toFloat().transformedBy (editor->getTransform().inverted());

                if (preventResizingEditor)
                    editor->setTopLeftPosition (newPos.roundToInt());
                else
                    editor->setBoundsConstrained (editor->getLocalArea (this, r.toFloat()).withPosition (newPos).toNearestInt());
            }
        }

    private:
        //==============================================================================
        class NotificationArea : public Component
        {
        public:
            enum { height = 38 };

            NotificationArea (Button::Listener* settingsButtonListener)
                : label (EASY_OBFUS("notification"), EASY_OBFUS("Set an appropriate Audio and MIDI output")),
                 #if JUCE_IOS || JUCE_ANDROID
                  settingsButton (EASY_OBFUS("Unmute Input"))
                 #else
                  settingsButton (EASY_OBFUS("Settings"))
                 #endif
            {
                setOpaque (true);
                setName(EASY_OBFUS("NotificationArea"));
                setWantsKeyboardFocus(false);

                label.setColour (Label::textColourId, Colours::black);
                label.setJustificationType(Justification::centred);
                label.setInterceptsMouseClicks(false, false);

                settingsButton.addListener (settingsButtonListener);

                addAndMakeVisible (label);
                addChildComponent (settingsButton);
            }

            void setNotification(String text) { label.setText(text, dontSendNotification); }

            void mouseUp(const MouseEvent&) override { settingsButton.triggerClick(); }

            void paint (Graphics& g) override
            {
                auto r = getLocalBounds();

                g.setColour (Colours::darkgoldenrod);
                g.fillRect (r.removeFromBottom (1));

                g.setColour (Colours::lightgoldenrodyellow);
                g.fillRect (r);
            }

            void resized() override
            {
                auto r = getLocalBounds().reduced (5);
                label.setBounds (r);
            }
        private:
            Label label;
            TextButton settingsButton;
        };

        //==============================================================================

        void showHideNotification ()
        {
            bool errorNotification = owner.pluginHolder->noMIDIInputsEnabled || owner.pluginHolder->noMIDIOutputEnabled || owner.pluginHolder->isAudioDeviceStopped;
            bool oneTimeNotification = owner.pluginHolder->oneTimeNotification;
            shouldShowNotification = errorNotification || oneTimeNotification;
            notificationArea.setVisible (shouldShowNotification);
            String notificationString;

            if (shouldShowNotification)
            {
                if (oneTimeNotification)
                {
                    notificationString = owner.pluginHolder->oneTimeNotificationString;

                    PI::callAfterDelayIfCompExists(this, 5000, [&]
                    {
                        owner.pluginHolder->oneTimeNotification = false;
                        owner.pluginHolder->updateNotification++;
                    });
                }

                if (errorNotification)
                {
                    notificationString += EASY_OBFUS("Error: No ");

                    bool insertComma = false;

                    if (owner.pluginHolder->noMIDIInputsEnabled) { notificationString += EASY_OBFUS("MIDI Inputs"); insertComma = true; }
                    if (owner.pluginHolder->isAudioDeviceStopped) { if (insertComma) { notificationString += EASY_OBFUS(", "); } notificationString += EASY_OBFUS("Audio Output"); }

                    notificationString += EASY_OBFUS(" enabled. Click here to set.");
                }

                notificationArea.setNotification(notificationString);
            }
            

           #if JUCE_IOS || JUCE_ANDROID
            resized();
           #else
            if (editor != nullptr)
            {
                const int extraHeight = shouldShowNotification ? NotificationArea::height : 0;
                const auto rect = getSizeToContainEditor();

                if (auto* editorConstrainer = editor->getConstrainer())
                {
                    const auto borders = owner.getContentComponentBorder();
                    const auto windowBorders = [&]() -> BorderSize<int>
                    {
                        if (auto* peer = owner.getPeer())
                            return peer->getFrameSize();

                        return {};
                    }();

                    const auto extraWindowWidth = borders.getLeftAndRight() + windowBorders.getLeftAndRight();
                    const auto extraWindowHeight = extraHeight + borders.getTopAndBottom() + windowBorders.getTopAndBottom();

                    owner.setResizeLimits (jmax (10, editorConstrainer->getMinimumWidth()  + extraWindowWidth),
                                           jmax (10, editorConstrainer->getMinimumHeight() + extraWindowHeight),
                                           editorConstrainer->getMaximumWidth()  + extraWindowWidth,
                                           editorConstrainer->getMaximumHeight() + extraWindowHeight);
                }

                setSize (rect.getWidth(), rect.getHeight() + extraHeight);
            }
           #endif
        }

        void buttonClicked (Button*) override
        {
           #if JUCE_IOS || JUCE_ANDROID
            owner.pluginHolder->getMuteInputValue().setValue (false);
           #else
            owner.pluginHolder->showAudioSettingsDialog();
           #endif
        }

        //==============================================================================
        void componentMovedOrResized (Component&, bool, bool) override
        {
            const ScopedValueSetter<bool> scope (preventResizingEditor, true);

            if (editor != nullptr)
            {
                auto rect = getSizeToContainEditor();

                setSize (rect.getWidth(),
                         rect.getHeight() + (shouldShowNotification ? NotificationArea::height : 0));
            }
        }

        juce::Rectangle<int> getSizeToContainEditor() const
        {
            if (editor != nullptr)
                return getLocalArea (editor.get(), editor->getLocalBounds());

            return {};
        }

        //==============================================================================
        StandaloneFilterWindow& owner;
        NotificationArea notificationArea;
        std::unique_ptr<AudioProcessorEditor> editor;

        bool shouldShowNotification = false;
        bool preventResizingEditor = false;

        EA::IntListener showNotifListener { owner.pluginHolder->updateNotification, [&] { if (!owner.pluginHolder->delayedInit) showHideNotification(); }, false };

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainContentComponent)
    };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StandaloneFilterWindow)
};

inline StandalonePluginHolder* StandalonePluginHolder::getInstance()
{
   #if JucePlugin_Enable_IAA || JucePlugin_Build_Standalone
    if (juce::PluginHostType::getPluginLoadedAs() == AudioProcessor::wrapperType_Standalone)
    {
        auto& desktop = Desktop::getInstance();
        const int numTopLevelWindows = desktop.getNumComponents();

        for (int i = 0; i < numTopLevelWindows; ++i)
            if (auto window = dynamic_cast<StandaloneFilterWindow*> (desktop.getComponent (i)))
                return window->getPluginHolder();
    }
   #endif

    return nullptr;
}

} // namespace PI

juce::JUCEApplicationBase* juce_CreateApplication();
