#include "PresetMenu.h"



PresetMenu::PresetMenu(const EA::CallbackFunc& onChangeToUse, int& numRightClickEntriesToUse)
    : ComboBox("PresetMenu")
    , numRightClickEntries(numRightClickEntriesToUse)
{
    setWantsKeyboardFocus(false);
    onChange = onChangeToUse;
    setTextWhenNoChoicesAvailable("Fetching Preset List ...");
}

PresetMenu::~PresetMenu()
{
    hidePopup();
}

void PresetMenu::setScreenText(const String& newText)
{
    setText(newText, dontSendNotification);
}


void PresetMenu::setNext()
{
    if (getNumItems() <= numRightClickEntries)
        return;

    auto curr = getSelectedItemIndex();
    auto numItems = getNumItems() - numRightClickEntries; //numRightClickEntries depends on PresetBox::populateMenu()

    if (curr >= numItems - 1)
        setSelectedItemIndex(0, sendNotification);
    else
        setSelectedItemIndex(curr + 1, sendNotification);
    
    //DBG("numItems :::::::::: " + String(numItems));
}

void PresetMenu::setPrev()
{
    if (getNumItems() < numRightClickEntries)
        return;

    auto curr = getSelectedItemIndex();
    auto numItems = getNumItems() - numRightClickEntries; //numRightClickEntries depends on PresetBox::populateMenu()

    if (curr <= 0)
        setSelectedItemIndex(numItems - 1, sendNotification);
    else
        setSelectedItemIndex(curr - 1, sendNotification);
    
    //DBG("numItems :::::::::: " + String(numItems));
}