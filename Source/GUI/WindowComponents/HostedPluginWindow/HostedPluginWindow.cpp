/*
  ==============================================================================

    HostedPluginWindow.cpp
    Created: 10 Jan 2022 6:46:13pm
    Author:  Suganthan

  ==============================================================================
*/

#include "HostedPluginWindow.h"
#include <../Source/GUI/Backgrounds/Colors.h>

HostedPluginWindow::HostedPluginWindow(AudioProcessor* thePlugin, Point<int>& posToUse, ForwardingParameters& forwardingParametersToUse, EA::CallbackFunc bringFAEditorToFrontToUse, EA::CallbackFunc exitToUse, EA::CallbackFunc editorIsNotNull)
    : DocumentWindow(thePlugin->getName() + " (" + thePlugin->getWrapperTypeDescription(thePlugin->wrapperType) + ")", Colors::titlebarBlack(), TitleBarButtons::closeButton)
    , plugin(thePlugin)
    , savedPluginWindowPos(posToUse)
    , forwardingParameters(forwardingParametersToUse)
    , bringFAEditorToFront(std::move(bringFAEditorToFrontToUse))
    , objectDeletingCallback(std::move(exitToUse))
    , linkParamButton(EASY_OBFUS("Link Parameters"))
    , foreGroundCheck( [&]
                        {
                            if(juce::Process::isForegroundProcess())
                            {
                                if(!isVisible())
                                {
                                    setVisible(true);
                                    grabKeyboardFocus();
                                }
                            }
                            else
                            {
                                if(isVisible())
                                    setVisible(false);
                            }
                        }
                      , false)
{
    linkParamButton.setMouseClickGrabsKeyboardFocus(false);
    linkParamButton.setWantsKeyboardFocus(false);
    Component::addAndMakeVisible (linkParamButton);
    linkParamButton.onClick = [&]{showLinkParameterCallOut(); };
    
    setLookAndFeel(&standaloneLnF);

    if (plugin != nullptr)
    {    
        if (auto* pluginEditor = plugin->createEditorIfNeeded())
            editor.reset(pluginEditor);
        else
            editor = std::make_unique<GenericAudioProcessorEditor>(*plugin);
    }

    if (editor != nullptr)
    {
        editor->setOpaque(true);
        editor->setWantsKeyboardFocus(true);
        editor->setAlwaysOnTop(false);

        setContentNonOwned(editor.get(), true);
        
        editor->setTopLeftPosition(1, 1 + getTitleBarHeight());
        
        setWantsKeyboardFocus(true);
        setTopLeftPosition(savedPluginWindowPos);
        setAlwaysOnTop(true);
        setVisible(true);

        editorIsNotNull();
        
    }
}

void HostedPluginWindow::closeButtonPressed()
{
    objectDeletingCallback();
}

bool HostedPluginWindow::keyPressed(const KeyPress& key)
{
    if (key.isKeyCode(KeyPress::escapeKey))
    {
        PI::callAsyncIfCompExists(this, [&] { closeButtonPressed(); });
        return true;
    }
    else
    {
        bringFAEditorToFront();
        return true;
    }

    return false;
}

HostedPluginWindow::~HostedPluginWindow()
{
    setLookAndFeel(nullptr);
}

void HostedPluginWindow::resized()
{
    auto titleH = getTitleBarHeight();
#if JUCE_WINDOWS
    if (getWidth() > 206 * 3)
    {
        linkParamButton.setButtonText(EASY_OBFUS("Link Automation Parameters"));
        linkParamButton.setBounds(3 + 83, 2, 105, titleH - 4);
    }
    else
    {
        linkParamButton.setButtonText(EASY_OBFUS("Link"));
        linkParamButton.setBounds(3 + titleH - 1, 2, 40, titleH - 4);
    }
#elif JUCE_MAC
    if (getWidth() > 206 * 3)
    {
        linkParamButton.setButtonText(EASY_OBFUS("Link Automation Parameters"));
        linkParamButton.setBounds(3 + titleH + 9, 2, 150, titleH - 4);
    }
    else
    {
        linkParamButton.setButtonText(EASY_OBFUS("Link"));
        linkParamButton.setBounds(titleH + 9 + titleH - 4 + 3, 2, 40, titleH - 4);
    }

#endif
    
    DocumentWindow::resized();
}

#if JUCE_DEBUG
void HostedPluginWindow::focusGained(FocusChangeType cause)
{
    String string;    
    string << "HostedPluginWindow::focusGained() ";
    switch (cause)
    {
    case focusChangedByMouseClick: string << "focusChangedByMouseClick"; break;
    case focusChangedByTabKey: string << "focusChangedByTabKey";  break;  
    case focusChangedDirectly: string << "focusChangedDirectly";  break;
    default: break;
    }
    string << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << newLine;
    //DBG(string);
#else
void HostedPluginWindow::focusGained(FocusChangeType)
{
#endif
//    bringFAEditorToFront();
}
    
#if JUCE_DEBUG
void HostedPluginWindow::focusLost(FocusChangeType cause)
{
    String string;
    string << "HostedPluginWindow::focusLost() ";
    switch (cause)
    {
    case focusChangedByMouseClick:  string << "focusChangedByMouseClick"; break;
    case focusChangedByTabKey: string << "focusChangedByTabKey"; break;
    case focusChangedDirectly: string << "focusChangedDirectly"; break;
    default: break;
    }
    string << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << newLine;
    //DBG(string);
}
#else
void HostedPluginWindow::focusLost(FocusChangeType)
{
}
#endif

void HostedPluginWindow::showLinkParameterCallOut()
{
    if (forwardParametersWindow)
        forwardParametersWindow.reset();

    else
        forwardParametersWindow.reset(new LinkParamtersWindow(forwardingParameters, plugin->getParameters(), plugin->getName(), getScreenPosition(), [&] {forwardParametersWindow.reset();}));
}
