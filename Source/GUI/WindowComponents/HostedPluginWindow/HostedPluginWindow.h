#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <ea_data_structures/ea_data_structures.h>
#include <ea_events/ea_events.h>
#include "../../Backgrounds/PluginLnF.h"
#include "../../../Shared/ForwardingParameter.h"
#include "LinkParametersComp.h"

using namespace juce;

//struct LinkParamtersWindow;

class HostedPluginWindow : public DocumentWindow 

{
public:
    HostedPluginWindow(AudioProcessor* thePlugin, Point<int>& posToUse, ForwardingParameters& forwardingParametersToUse, EA::CallbackFunc bringFAEditorToFrontToUse, EA::CallbackFunc exitToUse, EA::CallbackFunc editorIsNotNull);

    // FC editor Prompted close
    ~HostedPluginWindow() override;

    void resized() override;

    void focusGained (FocusChangeType cause) override;
    void focusLost (FocusChangeType cause) override;
    
    void showLinkParameterCallOut();

    // User Prompted close - Set editor open/close state to false and then trigger deleting
    void closeButtonPressed() override;

    bool keyPressed(const KeyPress& key) override;

private:

    PI::DocumentWindowLnF standaloneLnF;

    AudioProcessor* plugin;
    Point<int>& savedPluginWindowPos;
    
    
    ForwardingParameters& forwardingParameters;

    EA::CallbackFunc bringFAEditorToFront;

    // This would eventually delete and call the destructor in this object
    EA::CallbackFunc objectDeletingCallback;

    // This is used to query if the FA editor is still open
    //EA::Callback<void, bool> isFAEditorOpen;

    std::function<bool()> isFAEditorOpen = []() { return bool(); };

    std::unique_ptr<AudioProcessorEditor> editor;
    std::unique_ptr<LinkParamtersWindow> forwardParametersWindow;
    
    TextButton linkParamButton;
    
    // Checks if the user is using our plugin, if not, the plugin window would hide itself
    EA::Events::SharedTimerClient foreGroundCheck;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HostedPluginWindow)
};
