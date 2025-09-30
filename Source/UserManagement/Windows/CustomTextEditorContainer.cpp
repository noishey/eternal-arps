#include "CustomTextEditorContainer.h"

CustomTextEditorContainer::CustomTextEditorContainer()
{
    lnf = std::make_unique<PI::RegistrationWindowTextEditorLnF>(1,0);
    setValueLabel(new PI::CustomTextEditor());
    value->setLookAndFeel(lnf.get());
    value->setFont(Custom::Fonts::satoshiRegular());
    value->setFontSize(0.6f);
    value->setMultiLine(false);
    value->setPopupMenuEnabled(false);
}

void CustomTextEditorContainer::paint(Graphics& g)                                         
{
    auto bounds = getLocalBounds().toFloat();

    float currentHeight = bounds.getHeight();
    float currentWidth = bounds.getWidth();

    float cornerSize = currentHeight / 2.f;
    float lineThickness = 1.f / figmaWidth * currentWidth;
    
    bounds = bounds.reduced(lineThickness * 2.5f);
    g.setColour(Colour(10, 12, 13));
    g.fillRoundedRectangle(bounds, cornerSize - lineThickness);

    if (hasKeyboardFocus(true))
        g.setColour(Colour(255, 224, 101).withAlpha(0.6f));
    else
        g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
    
    g.drawRoundedRectangle(bounds, cornerSize - lineThickness, lineThickness);
}

void CustomTextEditorContainer::resized()
{
    using namespace EA::GUI::Scaling;
    figmaAutoScale(this, value, 20.f, 7.5f, 200.f, 25.f);
}

String CustomTextEditorContainer::getValue() { return value->getText(); }

void CustomTextEditorContainer::textEditorFocusLost(TextEditor&)
{
    repaint();
}
void CustomTextEditorContainer::setValueLabel(PI::CustomTextEditor* newLabel)
{
    value.reset(newLabel);
    addAndMakeVisible(*value);
    value->addListener(this);
}

void CustomTextEditorContainer::setInputRestrictions(int numLetters)
{
    value->setInputRestrictions(numLetters);
}

void CustomTextEditorContainer::setReadOnly(bool shouldBeReadOnly)                       {   value->setReadOnly(shouldBeReadOnly); }
void CustomTextEditorContainer::textEditorReturnKeyPressed(TextEditor& textEditor) {
    if (&textEditor == value) returnKeyPressed(); giveAwayKeyboardFocus();
}
void CustomTextEditorContainer::textEditorTextChanged(TextEditor&)                       {                                                 }
void CustomTextEditorContainer::textEditorEscapeKeyPressed(TextEditor& textEditor) { if (&textEditor == value) value->setText(""); giveAwayKeyboardFocus(); }
void CustomTextEditorContainer::setReturnKeyCallback(const EA::CallbackFunc& callback)   {   returnKeyPressed = callback;    }
void CustomTextEditorContainer::setText(const String& text)                              {   value->setText(text);        }
void CustomTextEditorContainer::setInitText(String text)                                 {   value->setTextToShowWhenEmpty(text, Colours::white.withAlpha(0.72f)); }
void CustomTextEditorContainer::setPasswordChar(juce_wchar character)                    {   value->setPasswordCharacter(character); }
CustomTextEditorContainer::~CustomTextEditorContainer()                                  {   value->removeListener(this);    }
