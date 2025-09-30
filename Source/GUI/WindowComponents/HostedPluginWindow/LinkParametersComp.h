/*
  ==============================================================================

    LinkParametersComp.h
    Created: 17 Jun 2022 12:52:52pm
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "../../Backgrounds/Colors.h"

constexpr static int linkComp_width = 550;
constexpr static int linkComp_height = 40;

constexpr static int content_height = ForwardingParameter_size * linkComp_height;

constexpr static int port_width = linkComp_width + 12;
constexpr static int port_height = linkComp_height * 14;

constexpr static int topSection_h = 50;

// Label(forwarding parameter to link to) + A Combobox(lists all the synth parameter to link)
struct LinkingComp : public Component
{
    explicit LinkingComp(int indexToUse, String labName, ForwardingParameters& forwardingParametersToUse)
        : index(indexToUse)
        , forwardingParams(forwardingParametersToUse)
        , forwardingParam(forwardingParams[index])
        , label(labName, 0.5f, Justification::centred, Colors::textWhite())
        , comboBox(EASY_OBFUS("hostedSynth parameter combobox"))
        , learnButton(EASY_OBFUS("Learn"), [&](bool isDown) { return toggleCallback(isDown); }, 0.5f, false, PI::Fonts::getRobotoRegular(), Colors::pureWhite(), Colors::darkGrey(), Colors::buttonBackYellow(), Colors::pureWhite(), 0.085f)
    {
        forwardingParam->refreshGUIComboBox = [&] { refreshComboBox(); };
        addAndMakeVisible(label);
        addAndMakeVisible(comboBox);
        addAndMakeVisible(learnButton);

        comboBox.setTextWhenNothingSelected(EASY_OBFUS("Click here to link"));
        learnButton.setToggle(forwardingParams.learningAtIndex == index);
    }

    ~LinkingComp() override
    {
        forwardingParam->refreshGUIComboBox = [] {};
    }

    int index = -1;
    ForwardingParameters& forwardingParams;
    ForwardingParameter* forwardingParam;
    PI::LockedLabel label;
    ComboBox comboBox;
    PI::CustomToggleButton learnButton;

    bool toggleCallback(bool isDown)
    {
        if (isDown)
            forwardingParams.learningAtIndex = index;
        else
            forwardingParams.stopLearn();

        return isDown;
    }

    void resized() override
    {
        constexpr static float x_spaceing_f = 0.04f;
        constexpr static float y_spaceing_f = 0.1f;

        label.setBoundsRelative         ({ x_spaceing_f,            y_spaceing_f,   0.30f - (2 * x_spaceing_f),      1.f - (2 * y_spaceing_f) });
        comboBox.setBoundsRelative      ({ 0.3f + x_spaceing_f,     y_spaceing_f,   0.50f - (2 * x_spaceing_f),      1.f - (2 * y_spaceing_f) });
        learnButton.setBoundsRelative   ({ 0.8f + x_spaceing_f,     1.5f * y_spaceing_f,   0.20f - (2 * x_spaceing_f),      1.f - (3 * y_spaceing_f) });
    }

    void refreshComboBox(NotificationType shouldNotify = juce::dontSendNotification)
    {
        int selectedSynthParamIdx;
        
        selectedSynthParamIdx = forwardingParam->getLinkedParamIndex() + 1;
        comboBox.setSelectedId(selectedSynthParamIdx, shouldNotify);
    }
};

struct InternalContent : public Component
{
    InternalContent(ForwardingParameters& forwardingParametersToUse, const juce::Array<AudioProcessorParameter*>& synthParametersToUse)
        : forwardingParameters(forwardingParametersToUse)
        , synthParameters(synthParametersToUse)
    {
        PopupMenu copyFromMenu;

        for (int j = 0; j < synthParameters.size(); ++j)
        {
            auto* param = synthParameters[j];

            if (param->isAutomatable())
                copyFromMenu.addItem(j + 1, param->getName(100), true, false);
        }

        for (int i = 0; i < ForwardingParameter_size; i++)
        {
            String str(EASY_OBFUS("Synth Param "));
            str << i + 1;

            auto& linkingComp = linkingComps[i];

            linkingComp.reset(new LinkingComp(i, str, forwardingParameters));

            if (auto* comboMenu = linkingComp->comboBox.getRootMenu())
                *comboMenu = copyFromMenu;
            
            linkingComp->refreshComboBox();

            linkingComp->comboBox.onChange = [&, i] { comboBoxClicked(i); };
            addAndMakeVisible(*linkingComp);
        }

        setSize(linkComp_width, content_height);
    }

    void resized()
    {
        for (int i = 0; i < ForwardingParameter_size; ++i)
            linkingComps[i]->setBounds({ 0, linkComp_height * i, linkComp_width, linkComp_height });
    }

    void comboBoxClicked(int forwardingParmIdx)
    {
        int paramIdToLink = linkingComps[forwardingParmIdx]->comboBox.getSelectedId() - 1;
        
        if(paramIdToLink != -1)
            forwardingParameters.uniqueLinkParam(synthParameters[paramIdToLink], forwardingParmIdx, std::make_optional(fpIdx));
        else
            forwardingParameters.uniqueLinkParam(nullptr, forwardingParmIdx, std::nullopt);
    }

    void refreshLearnButtons()
    {
        for (int i = 0; i < ForwardingParameter_size; ++i)
            linkingComps[i]->learnButton.setToggle(forwardingParameters.learningAtIndex == i, false);
    }

private:

    ForwardingParameters& forwardingParameters;
    const juce::Array<AudioProcessorParameter*>& synthParameters;

    EA::Array<std::unique_ptr<LinkingComp>, ForwardingParameter_size> linkingComps;
    
    size_t fpIdx;
};

struct LinkParametersComp : public Component
{
    LinkParametersComp(ForwardingParameters& forwardingParametersToUse, const juce::Array<AudioProcessorParameter*>& synthParametersToUse, String pluginName)
        : forwardingParameters(forwardingParametersToUse)
        , clearAllButton(EASY_OBFUS("Clear All"), [&] {forwardingParameters.unLinkAll(); }, 0.5f, true, PI::Fonts::getRobotoRegular(), Colors::darkGrey(), Colors::pureWhite(), Colors::pureWhite(), 0.085f)
        , learnAllButton(EASY_OBFUS("Learn All"), [&] (bool selected) { return learnAll(selected); }, 0.5f, false, PI::Fonts::getRobotoRegular(), Colors::pureWhite(), Colors::red(), Colors::red(), Colors::pureWhite(), 0.085f)
        , topSection(EASY_OBFUS_JS("Choose which ") + pluginName + EASY_OBFUS_JS(" parameters to forward"), [] {}, 0.45f, false, PI::Fonts::getRobotoRegular(), Colors::backgroundBlue(), Colors::titlebarBlack(), Colors::backgroundBlue(), 0.f, 0.f, 0.f)
        , content(forwardingParameters, synthParametersToUse)
        , learningAtIndexListener(forwardingParameters.learningAtIndex, [&] { refreshButtons(); }, false)
    {
        port.setViewedComponent(&content, false);
        addAndMakeVisible(clearAllButton);
        addAndMakeVisible(learnAllButton);
        addAndMakeVisible(port);
        
        setSize(port_width, port_height + topSection_h);
        setAlwaysOnTop(true);
    }

    void paint(Graphics& g) override
    {
        g.setColour(Colors::backgroundBlue());
        g.fillAll();
    }
    
    ~LinkParametersComp() override
    {
        setLookAndFeel(nullptr);
    }

    void resized() override
    {
        //topSection.setBounds    ({ 0, 0, port_width, topSection_h });
        //port.setBounds          ({ 0,               topSection_h,   port_width,     port_height });
        
        constexpr static int offset = 10;

        clearAllButton.setBounds  ({ 340 + offset,       offset,           95 - offset,     topSection_h - (2 * offset) });
        learnAllButton.setBounds  ({ 440 + offset,       offset,           95 - offset,     topSection_h - (2 * offset) });

        port.setBounds            ({ 0,            topSection_h,            port_width,       port_height });
    }

    void refreshButtons()
    {
        content.refreshLearnButtons();
        learnAllButton.setToggle(forwardingParameters.isLearningAll(), false);
    }

    bool learnAll(bool isDown)
    {
        isDown ? forwardingParameters.enableLearnAll() : forwardingParameters.stopLearn();
        return isDown;
    }

private:
    ForwardingParameters& forwardingParameters;

    PI::CustomButton clearAllButton;
    PI::CustomToggleButton learnAllButton;

    PI::CustomButton topSection;
    InternalContent content;
    Viewport port;

    EA::AtomicListener<int> learningAtIndexListener;
};

struct LinkParamtersWindow : public DocumentWindow
{
    LinkParamtersWindow(ForwardingParameters& forwardingParametersToUse, const juce::Array<AudioProcessorParameter*>& synthParametersToUse, String pluginName, Point<int> topLeftPosition, EA::CallbackFunc exitCallbackToUse)
        : DocumentWindow(EASY_OBFUS_JS("Choose which ") + pluginName + EASY_OBFUS_JS(" parameters to forward"), Colors::titlebarBlack(), TitleBarButtons::closeButton)
        , exitCallback(std::move(exitCallbackToUse))
    {
        comp.reset(new LinkParametersComp(forwardingParametersToUse, synthParametersToUse, pluginName));
        
        setLookAndFeel(&standaloneLnF);
        
        if (comp != nullptr)
        {
            comp->setLookAndFeel(&standaloneLnF);
            comp->setOpaque(true);
            comp->setWantsKeyboardFocus(true);
            comp->setAlwaysOnTop(false);

            setContentNonOwned(comp.get(), true);

            comp->setTopLeftPosition(1, 1 + getTitleBarHeight());

            setWantsKeyboardFocus(true);
            
            if (int x = topLeftPosition.getX(); x > port_width + 5)
                topLeftPosition.setX(x - port_width - 5);
            else if (int y = topLeftPosition.getY(); y > 40)
            {
                topLeftPosition.setX(x + 200);
                topLeftPosition.setY(y - 30);
            }

            setTopLeftPosition(topLeftPosition);
            setAlwaysOnTop(true);
            setVisible(true);
        }
    }

    ~LinkParamtersWindow() override
    {
        setLookAndFeel(nullptr);
    }

    void closeButtonPressed() override
    {
        PI::callAsyncIfCompExists(this, [&] { exitCallback(); });
    }

    bool keyPressed(const KeyPress& key) override
    {
        if (key.isKeyCode(KeyPress::escapeKey))
        {
            PI::callAsyncIfCompExists(this, [&] { exitCallback(); });
            return true;
        }

        return false;
    }

    PI::DocumentWindowLnF standaloneLnF;
    std::unique_ptr<LinkParametersComp> comp;
    EA::CallbackFunc exitCallback;
};
