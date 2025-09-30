#pragma once

#include "JuceHeader.h"
#include <juce_core/juce_core.h>
#include <ea_data_structures/ea_data_structures.h>
#include <pi_gui/Text/CustomTextEditor.h>
#include "../../GUI/Backgrounds/PluginLnF.h"

class CustomTextEditorContainer
    : public Component
    , public juce::TextEditor::Listener
{
public:
    explicit CustomTextEditorContainer();
    ~CustomTextEditorContainer() override;
    String getValue();
    void setReturnKeyCallback(const EA::CallbackFunc& callback);
    void textEditorTextChanged(TextEditor&) override;
    void textEditorReturnKeyPressed(TextEditor&) override ;
    void textEditorEscapeKeyPressed(TextEditor&) override ;
    void textEditorFocusLost(TextEditor&) override;
    void setText(const String& text);
    void setInitText(String text);
    void setPasswordChar(juce_wchar);
    void setValueLabel(PI::CustomTextEditor* newLabel);
    void setInputRestrictions(int numWords);
    void setReadOnly(bool shouldBeReadOnly);

    float constexpr static figmaWidth = 263.5f;
    float constexpr static figmaHeight = 40.f;
protected:
    void paint(Graphics& g) override;
    void resized() override;

    std::unique_ptr<LookAndFeel> lnf;

    EA::OwningPointer<PI::CustomTextEditor> value;
    EA::CallbackFunc returnKeyPressed = [] {};
};
