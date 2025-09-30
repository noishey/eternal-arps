/*
  ==============================================================================

    PluginLnF.h
    Created: 9 Jan 2022 12:50:40pm
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include <juce_core/juce_core.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "../../Shared/PluginFonts.h"
using namespace juce;

namespace PI
{

    // JUCE COMPONENTS DRAWN AT GLOBAL CONSTANT FONT SIZE - Used by document class window
    struct DocumentWindowLnF : public juce::LookAndFeel_V4
    {
        DocumentWindowLnF();
        Font getTextButtonFont(TextButton&, int /*buttonHeight*/) override;
        Font getAlertWindowTitleFont() override;
        Font getAlertWindowMessageFont() override;
        Font getAlertWindowFont() override;
        Font getPopupMenuFont() override;
        Font getMenuBarFont(MenuBarComponent&, int /*itemIndex*/, const String& /*itemText*/) override;
        Font getComboBoxFont(ComboBox&) override;
        Font getLabelFont(Label&) override;
        Font getSliderPopupFont(Slider&) override;
        Font getTabButtonFont(TabBarButton&, float /*height*/) override;
        Font getSidePanelTitleFont(SidePanel&) override;

        void drawDocumentWindowTitleBar(DocumentWindow& window, Graphics& g, int w, int h, int titleSpaceX, int titleSpaceW, const Image* icon, bool drawTitleTextOnLeft) override;
        void drawPopupMenuItem(Graphics& g, const juce::Rectangle<int>& areaToUse, bool isSeparator, bool, bool isHighlighted, bool isTicked, bool, const String& text, const String&, const juce::Drawable*, const Colour*) override;
    };

    // JUCE COMPONENTS DRAWN AT GLOBAL RESPONSIVE FONT SIZE - when setFontSize() set on PluginLnF's owner resized() | Used by the PluginEditor
    struct PluginLnF : public DocumentWindowLnF
    {
        PluginLnF(int& skinIdxToUse, int idxToUse);
        
        void themeChanged();
        void drawCornerResizer(Graphics& g, int w, int h, bool /*isMouseOver*/, bool /*isMouseDragging*/) override;

        // =============================  FONT SIZE SETTER ======================================== //

        // This function should be called in resized() of the component which owns PluginLnF to make this LnF's font size responsive
        void setFontSize(float newSize) { fontSize = newSize; }

        // =============================  COMBOBOX AND MENU ======================================= //

        // Used by MPE BEND RANGE's combobox
        juce::PopupMenu::Options getOptionsForComboBoxPopupMenu(juce::ComboBox& box, Label&) override;
        void drawPopupMenuItemWithOptions(Graphics&, const juce::Rectangle<int>& area, bool isHighlighted, const juce::PopupMenu::Item& item, const juce::PopupMenu::Options&) override;
        void getIdealPopupMenuItemSize(const String&, const bool, int standardMenuItemHeight, int& idealWidth, int& idealHeight) override;
        void positionComboBoxText(juce::ComboBox&, Label&) override {}
        void drawComboBox(Graphics& g, int, int, bool, int, int y, int w, int h, juce::ComboBox& box) override;
        void drawPopupMenuBackground (Graphics& g, int width, int height) override;

        // ============================  FONT STUFF AND SIZES ====================================== //

        Font getComboBoxFont(juce::ComboBox&) override;
        Font getTextButtonFont(TextButton&, int buttonHeight) override;
        Font getPopupMenuFont() override;
        Font getPopupMenuFontBold();
        Font getAlertWindowTitleFont() override;
        Font getAlertWindowMessageFont() override;
        Font getAlertWindowFont() override;
        // Custom Fonts possible but the sized are locked & determined by fontSize. 
        // If custom size is needed, go for a custom label that has its own painting function, font size management. Eg: A LockedLabel 
        Font getLabelFont(Label& label) override;

        // ============================== ALERT WINDOW =============================================== //
        AlertWindow* createAlertWindow(const juce::String& title, const juce::String& message, const juce::String& button1, const juce::String& button2, const juce::String& button3, juce::MessageBoxIconType iconType, int numButtons, juce::Component* associatedComponent) override;
        void drawAlertBox(Graphics& g, AlertWindow& alert, const juce::Rectangle<int>& textArea, TextLayout& textLayout) override;

        int& skinIdx;
        int idx;
    private:

        //The fontSize should be set via SetFontSize() from resized function. Not here.
        float fontSize = -1.f;
    };

    // Used by the LibraryPresetSelectionComp and ---PresetSelectionComp
    // The ComboBox background is transparent - Skin the background .png accordingly
    class ArrowedComboBoxLnF : public PluginLnF
    {
    public:
        ArrowedComboBoxLnF(int& skinIdxToUse, int idxToUse) : PluginLnF(skinIdxToUse, idxToUse){}
        juce::PopupMenu::Options getOptionsForComboBoxPopupMenu(juce::ComboBox& box, Label&) override;
    };

    class SoundSelComboBoxLnF : public ArrowedComboBoxLnF
    {
    public:
        SoundSelComboBoxLnF(int& skinIdxToUse, int idxToUse) : ArrowedComboBoxLnF(skinIdxToUse, idxToUse){}
        void drawPopupMenuItemWithOptions(Graphics&, const juce::Rectangle<int>& area, bool isHighlighted, const juce::PopupMenu::Item& item, const juce::PopupMenu::Options&) override;
        int getPopupMenuColumnSeparatorWidthWithOptions (const juce::PopupMenu::Options&) override {return 5;}
        void drawPopupMenuColumnSeparatorWithOptions (Graphics& g, const juce::Rectangle<int>& bounds, const juce::PopupMenu::Options&) override
        {
            g.setColour(Colour(0, 0, 0).withAlpha(0.5f));
            g.fillRect(bounds);
        }
    };

    // Used by the Registration window's username and password
    class RegistrationWindowTextEditorLnF : public PluginLnF
    {
    public:
        RegistrationWindowTextEditorLnF(int skinIdxToUse, int idxToUse);

        void drawTextEditorOutline(Graphics& g, int width, int height, TextEditor& textEditor) override;

        void fillTextEditorBackground(Graphics& g, int width, int height, TextEditor& textEditor) override;
    };
} // namespace PI
