#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include<ea_data_structures/ea_data_structures.h>
#include<juce_core/juce_core.h>

using namespace juce;

class PresetMenu : public juce::ComboBox
{
public:
    explicit PresetMenu(const EA::CallbackFunc& onChangeToUse, int& numRightClickEntriesToUse);
    ~PresetMenu() override;

    void setScreenText(const String& newText);

    void setNext();
    void setPrev();

    void paint(Graphics&) override {}
    
    int& numRightClickEntries;
};
