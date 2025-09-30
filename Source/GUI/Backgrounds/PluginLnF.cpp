/*
  ==============================================================================

    GlobalLNF.cpp
    Created: 9 Jan 2022 12:50:40pm
    Author:  Suganthan

  ==============================================================================
*/

#include "PluginLnF.h"
#include "Colors.h"
#include <pi_gui/pi_gui.h>

namespace PI
{

enum AnimatedToggleButtonColourIds
{
    switchOnColour = 0x1B06000,
    switchOffColour = 0x1B06003,
    switchOnBackgroundColour = 0x1B06001,
    switchOffBackgroundColour = 0x1B06002,
    borderColour = 0x1B06006
};

enum RadioButtonColourIds
{
    radioOnColour = 0x1B06004,
    radioOffColour = 0x1B06005
};

enum PluginWindowColourIds
{
    textColourId = 100,
    backgroundColour = 101,
    backgroundColourPop = 102,
};

Font DocumentWindowLnF::getTextButtonFont(TextButton&, int /*buttonHeight*/)                               { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getAlertWindowTitleFont()                                                          { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getAlertWindowMessageFont()                                                        { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getAlertWindowFont()                                                               { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getPopupMenuFont()                                                                 { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getMenuBarFont(MenuBarComponent&, int /*itemIndex*/, const String& /*itemText*/)   { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getComboBoxFont(ComboBox&)                                                         { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getLabelFont(Label&)                                                               { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getSliderPopupFont(Slider&)                                                        { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getTabButtonFont(TabBarButton&, float /*height*/)                                  { return PI::Fonts::getRobotoRegular(13.f); }
Font DocumentWindowLnF::getSidePanelTitleFont(SidePanel&)                                                  { return PI::Fonts::getRobotoRegular(13.f); } 

DocumentWindowLnF::DocumentWindowLnF()
{  
    getCurrentColourScheme().setUIColour(ColourScheme::widgetBackground, Colors::titlebarBlack());
    getCurrentColourScheme().setUIColour(ColourScheme::defaultFill, Colors::titlebarBlack());
    getCurrentColourScheme().setUIColour(ColourScheme::menuText, Colors::titlebarBlack());

    setColour(ResizableWindow::backgroundColourId, Colors::titlebarBlack());

    setColour(ComboBox::backgroundColourId, Colors::pureWhite());
    setColour(ComboBox::textColourId, Colors::darkGrey());
    setColour(ComboBox::outlineColourId, Colors::darkGrey());
    setColour(ComboBox::arrowColourId, Colors::yellow());

    setColour(PopupMenu::backgroundColourId, Colors::backgroundBlue());
    setColour(PopupMenu::textColourId, Colors::darkGrey());
    setColour(PopupMenu::highlightedBackgroundColourId, Colors::yellow().withSaturation(0.60f));
    setColour(PopupMenu::highlightedTextColourId, Colors::darkGrey());

    setColour(ListBox::backgroundColourId, Colors::pureWhite());
    setColour(ListBox::outlineColourId, Colors::darkGrey());
    setColour(ListBox::textColourId, Colors::darkGrey());

    setColour(ToggleButton::tickDisabledColourId, Colors::darkGrey());
    setColour(ToggleButton::tickColourId, Colors::darkGrey());
    setColour(ToggleButton::textColourId, Colors::darkGrey());

    setColour(Label::textColourId, Colors::titlebarBlack());
    setColour(Label::backgroundColourId, Colors::transparent());
    setColour(Label::outlineColourId, Colors::transparent());

    setColour(TextButton::buttonColourId, Colour(58, 85, 112));
    setColour(TextButton::buttonOnColourId, Colour(58, 85, 112));
    setColour(TextButton::textColourOnId, Colors::textWhite());
    setColour(TextButton::textColourOffId, Colors::textWhite());
    setColour(DocumentWindow::ColourIds::textColourId, Colors::textWhite());
}

void DocumentWindowLnF::drawDocumentWindowTitleBar(DocumentWindow& window, Graphics& g,
    int w, int h, int titleSpaceX, int titleSpaceW,
    const Image* icon, bool drawTitleTextOnLeft)
{
    if (w * h == 0)
        return;

    auto isActive = window.isActiveWindow();

    g.setColour(getCurrentColourScheme().getUIColour(ColourScheme::widgetBackground));
    g.fillAll();

    auto font = PI::Fonts::getRobotoRegular((float)h * 0.65f).withStyle(Font::plain);

    g.setFont(font);

    auto textW = font.getStringWidth(window.getName());
    auto iconW = 0;
    auto iconH = 0;

    if (icon != nullptr)
    {
        iconH = static_cast<int> (font.getHeight());
        iconW = icon->getWidth() * iconH / icon->getHeight() + 4;
    }

    textW = jmin(titleSpaceW, textW + iconW);
    auto textX = drawTitleTextOnLeft ? titleSpaceX
        : jmax(titleSpaceX, (w - textW) / 2);

    if (textX + textW > titleSpaceX + titleSpaceW)
        textX = titleSpaceX + titleSpaceW - textW;

    if (icon != nullptr)
    {
        g.setOpacity(isActive ? 1.0f : 0.6f);
        g.drawImageWithin(*icon, textX, (h - iconH) / 2, iconW, iconH,
            RectanglePlacement::centred, false);
        textX += iconW;
        textW -= iconW;
    }

    if (window.isColourSpecified(DocumentWindow::textColourId) || isColourSpecified(DocumentWindow::textColourId))
        g.setColour(window.findColour(DocumentWindow::textColourId));
    else
        g.setColour(getCurrentColourScheme().getUIColour(ColourScheme::defaultText));

    g.drawText(window.getName(), textX, 0, textW, h, Justification::centredLeft, true);
}

void DocumentWindowLnF::drawPopupMenuItem(Graphics& g,
    const juce::Rectangle<int>& areaToUse,
    bool isSeparator,
    bool isActive,
    bool isHighlighted,
    bool isTicked,
    bool hasSubMenu,
    const String& text,
    const String&,//shortcutKeyText,
    const juce::Drawable*, //icon,
    const Colour* ) //textColour,

{
    if (isSeparator)
    {
        g.setColour(Colors::darkGrey().withAlpha(0.3f));
        auto center = areaToUse.getHeight() / 2.f;
        g.drawLine(0.f, center, float(areaToUse.getWidth()), center);
    }
    else 
    {
        if (isHighlighted)
        {
            g.setColour(Colors::yellow().withSaturation(0.60f));
            g.fillRect(areaToUse.reduced(2));
        }

        if (text.isNotEmpty())
        {
            Font font = getPopupMenuFont();

            if (isTicked)
                g.setColour(Colors::titlebarBlack());
            else if (isActive)
                g.setColour(Colors::textWhite());
            else
                g.setColour(Colors::textWhite().withAlpha(0.7f));

            g.setFont(font);

            auto r = areaToUse;
            r.reduce(jmin(5, areaToUse.getWidth() / 20), 0);
            r.removeFromRight(3);
            g.drawFittedText(text, r, Justification::centredLeft, 1);
        }

        if (hasSubMenu)
        {
            auto arrowH = 0.45f * getPopupMenuFont().getAscent();
            auto r = areaToUse;

            auto x = static_cast<float> (r.removeFromRight((int)arrowH).getX()) * 0.96f;
            auto halfH = static_cast<float> (r.getCentreY());

            Path path;
            path.startNewSubPath(x, halfH - arrowH * 0.5f);
            path.lineTo(x + arrowH * 0.6f, halfH);
            path.lineTo(x, halfH + arrowH * 0.5f);

            g.strokePath(path, PathStrokeType(1.f));
        }
    }
}

PluginLnF::PluginLnF(int& skindIdxToUse, int idxToUse)
    : skinIdx(skindIdxToUse)
    , idx(idxToUse)
{
    themeChanged();
}

void PluginLnF::themeChanged()
{
    setColour(PopupMenu::backgroundColourId, Colour(18, 21, 23));
    setColour(PopupMenu::textColourId, Colors::textWhite());
    setColour(PopupMenu::highlightedTextColourId, Colors::textWhite());
    
    setColour(AlertWindow::outlineColourId, Colour(255, 255, 255).withAlpha(0.1f));
    setColour(AlertWindow::backgroundColourId, Colour(18, 21, 23));
    
    setColour(RadioButtonColourIds::radioOnColour, Colour(243, 209, 82));
    setColour(RadioButtonColourIds::radioOffColour, Colour(255, 255, 255));
    
    if (skinIdx == 1)
    {
        setColour(TextButton::textColourOnId, Colors::textWhite());
        setColour(TextButton::textColourOffId, Colors::textWhite());
        
        setColour(TextEditor::textColourId, Colors::pureWhite());
        setColour(TextEditor::highlightedTextColourId, Colors::mediumGrey());
        setColour(TextEditor::backgroundColourId, Colors::transparent());
        setColour(TextEditor::highlightColourId, Colors::textSelection());
        setColour(TextEditor::outlineColourId, Colors::transparent());
        setColour(TextEditor::focusedOutlineColourId, Colors::transparent());
        
        setColour(AnimatedToggleButtonColourIds::switchOnColour, Colour(255, 255, 255));
        setColour(AnimatedToggleButtonColourIds::switchOffColour, Colour(168, 170, 178));
        setColour(AnimatedToggleButtonColourIds::switchOffBackgroundColour, Colour(77, 74, 76));
        setColour(AnimatedToggleButtonColourIds::switchOnBackgroundColour, Colour(234, 92, 43));
        setColour(AnimatedToggleButtonColourIds::borderColour, Colour(43, 46, 53));
        
        setColour(PluginWindowColourIds::textColourId, Colour(2, 65, 118));
        setColour(PluginWindowColourIds::backgroundColour, Colour(255, 255, 255).withAlpha(0.06f));
        setColour(PluginWindowColourIds::backgroundColourPop, Colour(59, 66, 91));
        
        setColour(ScrollBar::ColourIds::thumbColourId, Colour(156, 164, 194).withAlpha(0.4f));
    }
    else if (skinIdx == 2)
    {
        setColour(TextButton::textColourOnId, Colors::textWhite());
        setColour(TextButton::textColourOffId, Colors::textWhite());
        
        setColour(TextEditor::textColourId, Colors::pureWhite());
        setColour(TextEditor::highlightedTextColourId, Colors::mediumGrey());
        setColour(TextEditor::backgroundColourId, Colors::transparent());
        setColour(TextEditor::highlightColourId, Colors::textSelection());
        setColour(TextEditor::outlineColourId, Colors::transparent());
        setColour(TextEditor::focusedOutlineColourId, Colors::transparent());
        
        setColour(AnimatedToggleButtonColourIds::switchOnColour, Colour(255, 255, 255));
        setColour(AnimatedToggleButtonColourIds::switchOffColour, Colour(149, 154, 157));
        setColour(AnimatedToggleButtonColourIds::switchOffBackgroundColour, Colour(149, 154, 157));
        setColour(AnimatedToggleButtonColourIds::switchOnBackgroundColour, Colour(234, 92, 43));
        setColour(AnimatedToggleButtonColourIds::borderColour, Colour(43, 46, 53));
        
        setColour(PluginWindowColourIds::textColourId, Colour(2, 65, 118));
        setColour(PluginWindowColourIds::backgroundColour, Colour(38, 33, 33));
        setColour(PluginWindowColourIds::backgroundColourPop, Colour(59, 66, 91));

        setColour(ScrollBar::ColourIds::thumbColourId, Colour(156, 164, 194).withAlpha(0.4f));
    }
}

void PluginLnF::drawCornerResizer(Graphics& g, int w, int h, bool isMouseOver, bool isMouseDragging)
{
    if(isMouseDragging)
        return;

    auto lineThickness = fontSize * 0.08f;

    for (float i = 0.0f; i < 1.0f; i += 0.4f)
    {
        g.setColour (Colour(111, 111, 111).withAlpha(isMouseOver ? 0.5f : 1.f));
        g.drawLine ((float) w * i,
                    (float) h + 1.0f,
                    (float) w + 1.0f,
                    (float) h * i,
                    lineThickness);

        /*g.setColour(Colors::titlebarBlack().withAlpha(isMouseOver ? 0.5f : 1.f));

        g.drawLine ((float) w * i + lineThickness,
                    (float) h + 1.0f,
                    (float) w + 1.0f,
                    (float) h * i + lineThickness,
                    lineThickness);*/
    }
}

juce::PopupMenu::Options PluginLnF::getOptionsForComboBoxPopupMenu(juce::ComboBox& box, Label&)
{
    auto boxHeight = box.getHeight();
    auto boxBounds = box.getScreenBounds();
    auto boxPosition = boxBounds.getPosition();

    boxBounds.setPosition(boxPosition);

    return juce::PopupMenu::Options().withTargetComponent(&box)
        .withItemThatMustBeVisible(box.getSelectedId())
        .withInitiallySelectedItem(box.getSelectedId())
        .withMinimumWidth(box.getWidth())
        .withMaximumNumColumns(1)
        .withStandardItemHeight(int(boxHeight * 0.89f))
        .withTargetScreenArea(boxBounds);
}

void PluginLnF::drawPopupMenuItemWithOptions(Graphics& g,
                                             const juce::Rectangle<int>& areaToUse,
                                             bool isHighlighted,
                                             const juce::PopupMenu::Item& item,
                                             const juce::PopupMenu::Options&)
{
    auto& subMenu = item.subMenu;
    bool isParent = false;
    auto text = item.text;
    auto currWidth = areaToUse.getWidth();
    auto currHeight = areaToUse.getHeight();
    
    if (subMenu != nullptr)
    {
        juce::PopupMenu::MenuItemIterator iter (*subMenu.get(), true);
        while (iter.next())
        {
            auto val = iter.getItem();
            if (val.isTicked)
            {
                isParent = true;
                break;
            }
        }
    }
    
    if (item.isSeparator)
    {
        g.setColour(Colour(255, 255, 255).withAlpha(0.36f));
        auto center = currHeight / 2.f;
        g.drawLine(0.f, center, float(currWidth), center);
    }
    else
    {
        int reduceFactorX = int(14.f / 224.f * currWidth);
        int reduceFactorY = int(6.f / 224.f * currWidth);
        
        if (isHighlighted)
        {
            g.setColour(Colour(180, 159, 76).withAlpha(0.18f));
            g.fillRect(areaToUse.reduced(reduceFactorX, reduceFactorY));
        }

        if (item.isTicked || isParent)
        {
            g.setColour(Colour(255, 224, 101).withAlpha(0.24f));
            g.fillRect(areaToUse.reduced(reduceFactorX, reduceFactorY));
        }
        
        if (text.isNotEmpty())
        {
            Font font = getPopupMenuFont();
            
            if (text.equalsIgnoreCase(EASY_OBFUS("Init Preset")))
            {
                font = getPopupMenuFontBold();
                g.setColour(Colors::textWhite());
            }
            else
            {
                if (item.isTicked || isParent) g.setColour(Colour(255, 224, 101));
                else if (item.isEnabled) g.setColour(Colors::textWhite());
                else g.setColour(Colors::textWhite().withAlpha(0.5f));
            }
            
            String customText = text;
            
            if (text.contains("- "))
                customText = text.fromFirstOccurrenceOf("- ", false, false);
            
            g.setFont(font.withHeight(jmin(16.f, 0.7f * currHeight)).withExtraKerningFactor(0.05f));
            g.drawFittedText(customText, areaToUse, Justification::centred, 1);
        }

        if (subMenu != nullptr)
        {
            auto arrowH = 0.7f * getPopupMenuFont().getAscent();
            auto r = areaToUse;

            auto x = static_cast<float> (r.removeFromRight((int)arrowH).getX()) * 0.9f;
            auto halfH = static_cast<float> (r.getCentreY());

            Path path;
            path.startNewSubPath(x, halfH - arrowH * 0.5f);
            path.lineTo(x + arrowH * 0.6f, halfH);
            path.lineTo(x, halfH + arrowH * 0.5f);

            g.strokePath(path, PathStrokeType(2.f / 234.f * currWidth));
        }
    }    
}

void PluginLnF::getIdealPopupMenuItemSize(const String& text, const bool isSeparator, int standardMenuItemHeight, int& idealWidth, int& idealHeight)
{
    if (isSeparator)
        idealHeight = standardMenuItemHeight > 0 ? roundToInt(standardMenuItemHeight / 2.f) : 10;
    else
    {
        auto font = getPopupMenuFont();        

        idealHeight = standardMenuItemHeight > 0 ? standardMenuItemHeight : roundToInt (font.getHeight() * 1.3f);
        idealWidth = font.getStringWidth (text) + roundToInt(idealHeight * 4.f);
        idealHeight = int(idealHeight * 1.3f);
    }
}

void PluginLnF::drawComboBox(Graphics& g, int, int, bool, int x, int y, int w, int h, juce::ComboBox& box)
{
    juce::Rectangle<int> area = { x, y, w - x, h };
    auto text = box.getText();

    g.setColour(Colors::textWhite());
    g.setFont(getComboBoxFont(box));
    g.drawText(text, area, Justification::centred, true);
}

void PluginLnF::drawPopupMenuBackground (Graphics& g, int width, int height)
{
    Rectangle<float> area {0.f, 0.f, float(width), float(height)};
    
    g.setColour(findColour(PopupMenu::backgroundColourId));
    g.fillRect(area);
    
    g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
    g.drawRect(area);
}

Font PluginLnF::getComboBoxFont(juce::ComboBox&)     { return PI::Fonts::getRobotoRegular(fontSize); }
Font PluginLnF::getAlertWindowTitleFont()            { return PI::Fonts::getRobotoBold(fontSize * 0.95f);    }
Font PluginLnF::getAlertWindowMessageFont()          { return PI::Fonts::getRobotoRegular(fontSize * 0.95f); }
Font PluginLnF::getAlertWindowFont()                 { return PI::Fonts::getRobotoRegular(fontSize * 0.95f); }
Font PluginLnF::getLabelFont(Label& label)           { return label.getFont().withHeight(fontSize);}

// ============================== ALERT WINDOW =============================================== //

AlertWindow* PluginLnF::createAlertWindow(const juce::String& title, const juce::String& message, const juce::String& button1, const juce::String& button2, const juce::String& button3, juce::MessageBoxIconType iconType, int numButtons, juce::Component* associatedComponent)
{
    float currWidth = associatedComponent->getLocalBounds().toFloat().getWidth();
    float currHeight = associatedComponent->getLocalBounds().toFloat().getHeight();
    float x = 300.f / 1000.f * currWidth;
    float y = 295.f / 756.f * currHeight;
    float w = 400.f / 1000.f * currWidth;
    float h = 200.f / 756.f * currHeight;
    
    auto* aw = LookAndFeel_V2::createAlertWindow(title, message, button1, button2, button3,
        iconType, numButtons, associatedComponent);

    aw->setLookAndFeel(this);
    aw->setOpaque(false);

    auto bounds = aw->getBounds();
    bounds.setBounds(associatedComponent->getScreenX() + (int)x, associatedComponent->getScreenY() + (int)y, (int)w, (int)h);
    aw->setBounds(bounds);

    for (auto* child : aw->getChildren())
        if (auto* button = dynamic_cast<TextButton*> (child))
            button->setBounds(button->getBounds() + Point<int>(25, 40));

    return aw;
}

void PluginLnF::drawAlertBox(Graphics& g, AlertWindow& alert, const juce::Rectangle<int>&, TextLayout&)
{
    auto bounds = alert.getLocalBounds().toFloat();
    float currWidth = bounds.getWidth();
    float currHeight = bounds.getHeight();
    float outCornerSize = 15.f / 400.f * currWidth;
    float inCornerSize = 14.f / 400.f * currWidth;
    float thickness = 3.f / 400.f * currWidth;
    float outReduceFactor = 3.f / 400.f * currWidth;
    float inReduceFactor = 4.f / 400.f * currWidth;
    float x, y, w, h, fontHeight;

    // Border
    g.setColour(alert.findColour(AlertWindow::outlineColourId));
    g.drawRoundedRectangle(bounds.reduced(outReduceFactor), outCornerSize, thickness);

    // Fill
    g.setColour(alert.findColour(AlertWindow::backgroundColourId));
    g.fillRoundedRectangle(bounds.reduced(inReduceFactor), inCornerSize);
    
    // Top Fill
    x = 4.f / 400.f * currWidth;
    y = 4.f / 200.f * currHeight;
    w = 392.f / 400.f * currWidth;
    h = 60.f / 200.f * currHeight;
    Path p;
    p.addRoundedRectangle(x, y, w, h, inCornerSize, inCornerSize, true, true, false, false);
    g.setColour(Colour(11, 13, 14));
    g.fillPath(p);
    
    y = 63.f / 200.f * currHeight;
    h = 3.f / 200.f * currHeight;
    g.setColour(alert.findColour(AlertWindow::outlineColourId));
    g.fillRect(x, y, w, h);
    
    // Buttons
    x = 193.f / 400.f * currWidth;
    y = 131.f / 200.f * currHeight;
    w = 142.f / 400.f * currWidth;
    h = 36.f / 200.f * currHeight;
    
    auto button = alert.getButton(0);
    button->setColour(TextButton::buttonColourId, Colour(255, 224, 101));
    button->setColour(TextButton::textColourOffId, Colour(11, 13, 14));
    button->setBounds((int)x, (int)y, (int)w, (int)h);
    
    x = 61.f / 400.f * currWidth;
    w = 120.f / 400.f * currWidth;
    button = alert.getButton(1);
    button->setColour(TextButton::buttonColourId, Colour(255, 255, 255).withAlpha(0.24f));
    button->setColour(TextButton::textColourOffId, Colour(255, 255, 255));
    button->setBounds((int)x, (int)y, (int)w, (int)h);
    
    // Title
    x = 80.f / 400.f * currWidth;
    y = 24.f / 200.f * currHeight;
    w = 240.f / 400.f * currWidth;
    h = 21.f / 200.f * currHeight;
    fontHeight = 19.f / 200.f * currHeight;
    g.setColour(Colour(255, 224, 101));
    g.setFont(Custom::Fonts::jetBrainsBold().withHeight(fontHeight).withExtraKerningFactor(0.1f));
    g.drawFittedText(alert.getTitle(), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
    
    // Alert Body
    x = 61.f / 400.f * currWidth;
    y = 91.f / 200.f * currHeight;
    w = 279.f / 400.f * currWidth;
    h = 16.f / 200.f * currHeight;
    fontHeight = 16.f / 191.f * currHeight;
    g.setColour(Colour(255, 255, 255));
    g.setFont(Custom::Fonts::satoshiRegular().withHeight(fontHeight).withExtraKerningFactor(0.05f));
    g.drawFittedText(alert.getDescription().fromFirstOccurrenceOf(". ", false, true), (int)x, (int)y, (int)w, (int)h, Justification::centred, 1);
}

Font PluginLnF::getTextButtonFont(TextButton&, int)  { return Custom::Fonts::satoshiBold(fontSize); }
Font PluginLnF::getPopupMenuFont()                   { return Custom::Fonts::satoshiRegular(fontSize * 0.94f); }
Font PluginLnF::getPopupMenuFontBold()               { return Custom::Fonts::satoshiBold(fontSize * 1.1f); }


juce::PopupMenu::Options ArrowedComboBoxLnF::getOptionsForComboBoxPopupMenu(juce::ComboBox& box, Label&)
{
    auto* parentComp = box.getParentComponent();

    return juce::PopupMenu::Options().withTargetComponent(parentComp)
        .withItemThatMustBeVisible(box.getSelectedId())
        .withInitiallySelectedItem(box.getSelectedId())
        .withMinimumWidth(parentComp->getWidth())
        .withMaximumNumColumns(5)
        .withStandardItemHeight(int(parentComp->getHeight() * 1.f));
}

void SoundSelComboBoxLnF::drawPopupMenuItemWithOptions(Graphics& g,
    const juce::Rectangle<int>& areaToUse,
    bool isHighlighted,
    const juce::PopupMenu::Item& item,
    const juce::PopupMenu::Options&)
{
    float currWidth = areaToUse.toFloat().getWidth();
    float currHeight = areaToUse.toFloat().getHeight();
    int reduceFactor = int(12.f / 230.f * currWidth);
    auto text = item.text;
    auto& subMenu = item.subMenu;
    bool isParent = false;
    StringArray insts {"ConcertHarp", "Santoor", "HandPan", "MuteHarp", "Marimba", "Baraphone", "Kalimba", "BassSynth", "PizzCello", "MusicBox", "Celesta", "PanFlute", "Guzheng", "SynthPluck"};
    
    if (subMenu != nullptr)
    {
        juce::PopupMenu::MenuItemIterator iter (*subMenu.get(), true);
        while (iter.next())
        {
            auto val = iter.getItem();
            if (val.isTicked)
            {
                isParent = true;
                break;
            }
        }
    }
    
    if (item.isSeparator)
    {
        g.setColour(Colours::white.withAlpha(0.36f));
        auto center = currHeight / 2.f;
        g.drawLine(reduceFactor, center, currWidth - reduceFactor, center);
    }
    else
    {
        if (isHighlighted)
        {
            (idx == 0) ? g.setColour(Colour(180, 159, 76).withAlpha(0.18f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.12f));
            g.fillRect(areaToUse.reduced(reduceFactor, 0.f));
        }

        if (item.isTicked || isParent)
        {
            (idx == 0) ? g.setColour(Colour(255, 224, 101).withAlpha(0.24f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.24f));
            g.fillRect(areaToUse.reduced(reduceFactor, 0.f));
        }
        
        if (text.isNotEmpty())
        {
            String removed = text;
            Font font = getPopupMenuFont();

            if (text.equalsIgnoreCase(EASY_OBFUS("Add VST Plugins")))
            {
                font = getPopupMenuFontBold();
                g.setColour(Colors::textWhite());
            }
            else
            {
                for (String type : {String(EASY_OBFUS(" (VST)")), String(EASY_OBFUS(" (AudioUnit)")), String(EASY_OBFUS(" (VST3)"))})
                {
                    if (text.contains(type))
                    {
                        removed = text.replace(type, "");
                        break;
                    }
                }

                if (item.isTicked || isParent)
                    (idx == 0) ? g.setColour(Colour(255, 224, 101)) : g.setColour(Colour(243, 82, 82));
                else if (item.isEnabled) g.setColour(Colors::textWhite());
                else g.setColour(Colors::textWhite().withAlpha(0.5f));
            }

            g.setFont(font.withHeight(13.f / 28.f * currHeight).withExtraKerningFactor(0.1f));
            
            auto trimFactor = 45.f / 230.f * currWidth;
            
            if (subMenu != nullptr)
                g.drawFittedText(removed, areaToUse.withTrimmedLeft(int(trimFactor)) , Justification::left, 1);
            else if (text.equalsIgnoreCase(EASY_OBFUS("Add VST Plugins")))
            {
                trimFactor = 20.f / 230.f * currWidth;
                g.drawFittedText(removed, areaToUse.withTrimmedLeft(int(trimFactor)) , Justification::centred, 1);
            }
            else if (insts.contains(text))
            {
                trimFactor = 40.f / 151.f * currWidth;
                g.drawFittedText(removed, areaToUse.withTrimmedLeft(int(trimFactor)) , Justification::left, 1);
            }
            else
                g.drawFittedText(removed, areaToUse, Justification::centred, 1);
        }
        
        // Icons
        if (subMenu != nullptr)
        {
            auto arrowH = 0.7f * getPopupMenuFont().getAscent();
            auto r = areaToUse;

            auto x = static_cast<float> (r.removeFromRight((int)arrowH).getX()) * 0.9f;
            auto halfH = static_cast<float> (r.getCentreY());

            Path path;
            path.startNewSubPath(x, halfH - arrowH * 0.5f);
            path.lineTo(x + arrowH * 0.6f, halfH);
            path.lineTo(x, halfH + arrowH * 0.5f);

            g.strokePath(path, PathStrokeType(2.f / 234.f * currWidth));
        }
        
        float x = 0.f, y = 0.f, w = 0.f, h = 0.f;
        Path icon;
        
        if (text.equalsIgnoreCase(EASY_OBFUS("Add VST Plugins")))
        {
            g.setColour(Colour(255, 255, 255));
            
            if (isHighlighted)
                (idx == 0) ? g.setColour(Colour(255, 224, 101).withAlpha(0.6f)) : g.setColour(Colour(243, 82, 82).withAlpha(0.6f));
                
            icon = Drawable::parseSVGPath(EASY_OBFUS("M10.5 10.5L7.5 7.5M1.5 5C1.5 5.45963 1.59053 5.91475 1.76642 6.33939C1.94231 6.76403 2.20012 7.14987 2.52513 7.47487C2.85013 7.79988 3.23597 8.05769 3.66061 8.23358C4.08525 8.40947 4.54037 8.5 5 8.5C5.45963 8.5 5.91475 8.40947 6.33939 8.23358C6.76403 8.05769 7.14987 7.79988 7.47487 7.47487C7.79988 7.14987 8.05769 6.76403 8.23358 6.33939C8.40947 5.91475 8.5 5.45963 8.5 5C8.5 4.54037 8.40947 4.08525 8.23358 3.66061C8.05769 3.23597 7.79988 2.85013 7.47487 2.52513C7.14987 2.20012 6.76403 1.94231 6.33939 1.76642C5.91475 1.59053 5.45963 1.5 5 1.5C4.54037 1.5 4.08525 1.59053 3.66061 1.76642C3.23597 1.94231 2.85013 2.20012 2.52513 2.52513C2.20012 2.85013 1.94231 3.23597 1.76642 3.66061C1.59053 4.08525 1.5 4.54037 1.5 5Z"));
            
            x = 20.f / 262.f * currWidth;
            y = 9.2f / 29.f * currHeight;
            w = 12.f / 262.f * currWidth;
            h = 12.f / 29.f * currHeight;
            
            Rectangle<float> rect {x, y, w, h};
            AffineTransform transform = icon.getTransformToScaleToFit(rect, true);
            g.strokePath(icon, PathStrokeType(1.f / 262.f * currWidth), transform);
        }
        else
        {
            (item.isTicked || isParent) ? ((idx == 0) ? g.setColour(Colour(255, 224, 101)) : g.setColour(Colour(243, 82, 82))) : g.setColour(Colour(255, 255, 255));
            if (isHighlighted) g.setColour(Colour(255, 255, 255));
            
            if (text.equalsIgnoreCase(EASY_OBFUS("Eternal Instruments")))
            {
                icon = Drawable::parseSVGPath(EASY_OBFUS("M16 0H2C0.9 0 0 0.9 0 2V16C0 17.1 0.9 18 2 18H16C17.1 18 18 17.1 18 16V2C18 0.9 17.1 0 16 0ZM11 11.5H11.25V16H6.75V11.5H7C7.55 11.5 8 11.05 8 10.5V2H10V10.5C10 11.05 10.45 11.5 11 11.5ZM2 2H4V10.5C4 11.05 4.45 11.5 5 11.5H5.25V16H2V2ZM16 16H12.75V11.5H13C13.55 11.5 14 11.05 14 10.5V2H16V16Z"));
                
                x = 15.f / 230.f * currWidth;
                y = 5.f / 28.f * currHeight;
                w = 18.f / 230.f * currWidth;
                h = 18.f / 28.f * currHeight;
                
                Rectangle<float> rect {x, y, w, h};
                AffineTransform transform = icon.getTransformToScaleToFit(rect, true, Justification::centred);
                g.fillPath(icon, transform);
            }
            else if (text.equalsIgnoreCase(EASY_OBFUS("My Plugins")))
            {
                icon = Drawable::parseSVGPath(EASY_OBFUS("M15.3815 9.515V1.5C15.3815 1.23478 15.2761 0.980429 15.0886 0.792893C14.901 0.605357 14.6467 0.5 14.3815 0.5H3.38147C3.11625 0.5 2.8619 0.605357 2.67436 0.792893C2.48682 0.980429 2.38147 1.23478 2.38147 1.5V9.515M15.3815 9.515H2.38147M15.3815 9.515L16.6575 12.068C16.7336 12.2204 16.7696 12.3898 16.7619 12.56C16.7543 12.7302 16.7032 12.8956 16.6137 13.0406C16.5241 13.1856 16.399 13.3052 16.2502 13.3883C16.1014 13.4713 15.9339 13.5149 15.7635 13.515H1.99947C1.82908 13.5149 1.66153 13.4713 1.51274 13.3883C1.36394 13.3052 1.23883 13.1856 1.14927 13.0406C1.05971 12.8956 1.00868 12.7302 1.00101 12.56C0.993346 12.3898 1.0293 12.2204 1.10547 12.068L2.38147 9.515"));
                
                x = 15.f / 230.f * currWidth;
                y = 5.f / 28.f * currHeight;
                w = 18.f / 230.f * currWidth;
                h = 18.f / 28.f * currHeight;
                
                Rectangle<float> rect {x, y, w, h};
                AffineTransform transform = icon.getTransformToScaleToFit(rect, true, Justification::centred);
                g.strokePath(icon, PathStrokeType(1.f / 230.f * currWidth), transform);
            }
            else
            {
                x = 12.f / 151.f * currWidth;
                y = 7.f / 28.f * currHeight;
                w = 14.f / 151.f * currWidth;
                h = 14.f / 28.f * currHeight;
                
                if (text.equalsIgnoreCase(insts[0]) || text.equalsIgnoreCase(insts[3]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M9.91968 19.5505V7.04688L10.2022 7.07136V19.5505H9.91968Z M10.8618 19.5062V7.16699L11.1444 7.21408V19.1752L10.8618 19.5062Z M11.8035 18.4497V7.44824L12.086 7.55623V18.1442L11.8035 18.4497Z M12.7451 17.4323V8.34375L13.0277 8.85615V17.109L12.7451 17.4323Z M13.6873 16.3956V10.415L13.9698 10.7447V16.0723L13.6873 16.3956Z M14.6289 15.3329V11.0752L14.9115 11.1223V15.0138L14.6289 15.3329Z M15.5708 14.2969V11.0945L15.8533 11.0557V13.9778L15.5708 14.2969Z M16.5125 13.2253V10.9479L16.795 10.8867V12.9013L16.5125 13.2253Z M17.4546 12.1888V10.745L17.7371 10.6367V11.8281L17.4546 12.1888Z M7.89485 5.518H7.6123V5H9.49594V5.518H9.26049V6.554C9.87267 6.554 10.8145 6.43128 11.9918 6.93073C13.4987 7.57002 13.6854 8.8226 14.3446 10.1412C14.8391 11.1301 16.4473 10.4625 17.9252 10.0858C19.8465 9.59607 19.6676 11.0747 19.1025 11.8753L12.4156 21.3876H9.26049H7.89485V5.518Z M9.2605 19.5509H10.8616C13.4045 16.7098 18.528 10.9898 18.6787 10.8391C18.867 10.6507 18.6809 10.3622 17.8333 10.6918C16.9856 11.0214 15.1725 11.4023 14.4405 11.0275C13.4266 10.5082 13.4266 8.85568 12.604 8.01364C11.8974 7.2904 10.2023 7.09552 9.2605 7.11121V19.5509ZM9.2605 19.5509V21.3875 M7.00024 21.9997V21.4346H12.9051V21.9997H7.00024Z"));
                }
                else if (text.equalsIgnoreCase(insts[1]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M19.3517 7.17893L11.6618 1.0881C11.5932 1.03381 11.5005 1.02137 11.42 1.05569L0.647949 5.65209M19.3517 7.17893L13.6499 10.4712M19.3517 7.17893V9.10234C19.3517 9.18244 19.3115 9.25719 19.2447 9.30136L13.6499 13M13.6499 10.4712L0.647949 5.65209M13.6499 10.4712V13M0.647949 5.65209V8.01491C0.647949 8.11469 0.710046 8.20393 0.803606 8.23861L13.6499 13 M4.32178 4.86426L14.4848 9.11078 M9.83325 2.40723L17.0619 7.72731 M12.6004 2.47949L10.6202 3.0282L5.72959 5.48546L4.91846 6.6783 M14.1989 3.91113L12.3619 4.41213L8.06765 6.48767L7.39966 7.58509 M15.702 5.27051L14.1275 5.6045L10.382 7.44148L9.83325 8.46733 M17.1095 6.6543L15.6304 6.96444L12.6245 8.49128L12.0996 9.39784"));
                }
                else if (text.equalsIgnoreCase(insts[2]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M15.8133 8C15.8133 12.3152 12.3152 15.8133 8 15.8133C3.68483 15.8133 0.186699 12.3152 0.186699 8C0.186699 3.68483 3.68483 0.186699 8 0.186699C12.3152 0.186699 15.8133 3.68483 15.8133 8ZM7.48644 2.03559C7.71933 2.71887 7.20075 3.59223 6.20057 3.93313C5.20038 4.27404 4.25636 3.8992 4.02347 3.21592C3.79057 2.53264 4.30916 1.65928 5.30934 1.31837C6.30953 0.977468 7.25355 1.35231 7.48644 2.03559ZM6.32103 4.28657C7.42859 3.90906 8.16572 2.87113 7.83987 1.91512C7.51402 0.95912 6.29643 0.58744 5.18888 0.964944C4.08132 1.34245 3.34419 2.38038 3.67004 3.33639C3.99588 4.29239 5.21347 4.66407 6.32103 4.28657ZM12.2267 3.71826C12.03 3.9862 11.694 4.13275 11.2857 4.13171C10.8775 4.13067 10.4117 3.98041 9.99138 3.67188C9.57112 3.36335 9.28818 2.96389 9.16492 2.57482C9.04161 2.18559 9.08076 1.82111 9.27747 1.55316C9.47418 1.28522 9.81019 1.13866 10.2185 1.1397C10.6266 1.14074 11.0925 1.29101 11.5128 1.59954C11.933 1.90807 12.216 2.30753 12.3392 2.69659C12.4625 3.08583 12.4234 3.45031 12.2267 3.71826ZM9.77041 3.97288C10.2477 4.32324 10.7893 4.50385 11.2847 4.50511C11.7799 4.50637 12.2432 4.32666 12.5277 3.93922C12.8121 3.55179 12.8447 3.05587 12.6952 2.58382C12.5456 2.1116 12.211 1.6489 11.7337 1.29854C11.2565 0.94818 10.7148 0.767571 10.2194 0.766308C9.72427 0.765047 9.2609 0.944759 8.97648 1.33219C8.69205 1.71963 8.65941 2.21555 8.80896 2.6876C8.95857 3.15982 9.29317 3.62251 9.77041 3.97288ZM14.475 7.67757C14.1659 7.84001 13.7875 7.8286 13.4152 7.65428C13.0428 7.4799 12.6875 7.14595 12.4471 6.68844C12.2066 6.23092 12.1332 5.74889 12.2008 5.34325C12.2684 4.93777 12.4737 4.6197 12.7828 4.45726C13.0919 4.29481 13.4703 4.30622 13.8426 4.48054C14.215 4.65492 14.5703 4.98887 14.8107 5.44639C15.0512 5.9039 15.1246 6.38593 15.057 6.79157C14.9894 7.19705 14.7841 7.51512 14.475 7.67757ZM12.1165 6.86213C12.3914 7.38515 12.8041 7.78045 13.2569 7.99245C13.7098 8.20451 14.2138 8.23661 14.6487 8.00811C15.0835 7.7796 15.343 7.3463 15.4253 6.853C15.5075 6.35986 15.4161 5.79572 15.1413 5.2727C14.8664 4.74967 14.4537 4.35437 14.0009 4.14237C13.548 3.93031 13.044 3.89821 12.6091 4.12672C12.1743 4.35522 11.9148 4.78853 11.8325 5.28182C11.7503 5.77496 11.8417 6.3391 12.1165 6.86213ZM3.44492 4.59484C3.73056 4.79573 3.89312 5.13758 3.90798 5.54839C3.92283 5.95937 3.78789 6.42792 3.49057 6.85067C3.19324 7.27343 2.79791 7.55884 2.40611 7.68382C2.01447 7.80874 1.63779 7.77133 1.35215 7.57044C1.0665 7.36954 0.903943 7.02769 0.889091 6.61688C0.874234 6.2059 1.00918 5.73735 1.3065 5.3146C1.60383 4.89185 1.99916 4.60643 2.39095 4.48146C2.78259 4.35653 3.15928 4.39394 3.44492 4.59484ZM3.79599 7.06548C4.13589 6.5822 4.29919 6.03453 4.28113 5.5349C4.26306 5.03512 4.06154 4.57201 3.65973 4.28941C3.25792 4.00682 2.75394 3.97374 2.27748 4.12572C1.80118 4.27765 1.34097 4.61651 1.00108 5.09979C0.661182 5.58307 0.497876 6.13075 0.515938 6.63037C0.534006 7.13015 0.735531 7.59326 1.13734 7.87586C1.53915 8.15846 2.04313 8.19153 2.51958 8.03955C2.99589 7.88763 3.45609 7.54876 3.79599 7.06548ZM2.21999 9.05837C2.8914 8.83303 3.70697 9.2929 4.00252 10.1735C4.29807 11.054 3.92508 11.9128 3.25367 12.1382C2.58226 12.3635 1.76669 11.9037 1.47115 11.0231C1.1756 10.1425 1.54858 9.28372 2.21999 9.05837ZM4.35651 10.0547C4.01555 9.0388 3.02331 8.39489 2.10118 8.70438C1.17905 9.01388 0.7762 10.126 1.11716 11.1419C1.45811 12.1578 2.45035 12.8017 3.37248 12.4922C4.29461 12.1827 4.69746 11.0705 4.35651 10.0547ZM12.1191 11.852C11.5735 11.4004 11.5341 10.4649 12.1263 9.74938C12.7186 9.03384 13.6449 8.89777 14.1905 9.34934C14.7361 9.80091 14.7755 10.7364 14.1833 11.4519C13.591 12.1674 12.6647 12.3035 12.1191 11.852ZM11.8387 9.5113C11.1554 10.3368 11.1317 11.5194 11.881 12.1396C12.6303 12.7598 13.7877 12.5155 14.4709 11.69C15.1542 10.8645 15.1779 9.68188 14.4286 9.06169C13.6793 8.44149 12.5219 8.68582 11.8387 9.5113ZM8.73263 13.6448C8.47699 12.9535 8.831 12.185 9.5242 11.9286C10.2174 11.6723 10.9863 12.0256 11.2419 12.7169C11.4975 13.4082 11.1435 14.1767 10.4503 14.433C9.75713 14.6894 8.98827 14.3361 8.73263 13.6448ZM9.39469 11.5784C8.50864 11.9061 8.05504 12.8891 8.38241 13.7743C8.70978 14.6596 9.69378 15.1109 10.5798 14.7833C11.4659 14.4556 11.9195 13.4726 11.5921 12.5874C11.2647 11.7021 10.2807 11.2508 9.39469 11.5784ZM4.5317 12.4484C4.91342 11.8179 5.73522 11.6164 6.36745 11.9992C6.99968 12.3819 7.202 13.2035 6.82027 13.834C6.43854 14.4645 5.61675 14.6661 4.98452 14.2833C4.35229 13.9005 4.14997 13.0789 4.5317 12.4484ZM6.56084 11.6797C5.75272 11.1905 4.70113 11.4476 4.21228 12.255C3.72343 13.0624 3.983 14.1134 4.79113 14.6027C5.59925 15.092 6.65083 14.8348 7.13968 14.0274C7.62853 13.22 7.36896 12.169 6.56084 11.6797ZM9.09352 7.4242C9.09352 8.02801 8.60403 8.5175 8.00021 8.5175C7.3964 8.5175 6.90691 8.02801 6.90691 7.4242C6.90691 6.82038 7.3964 6.33089 8.00021 6.33089C8.60403 6.33089 9.09352 6.82038 9.09352 7.4242ZM8.00021 8.8909C8.81025 8.8909 9.46691 8.23423 9.46691 7.4242C9.46691 6.61416 8.81025 5.9575 8.00021 5.9575C7.19018 5.9575 6.53352 6.61416 6.53352 7.4242C6.53352 8.23423 7.19018 8.8909 8.00021 8.8909ZM10.5722 6.45494C11.0823 7.70726 10.3843 9.20721 8.96391 9.78572C7.54348 10.3642 5.99619 9.77869 5.48615 8.52638C4.97612 7.27406 5.67404 5.77411 7.09448 5.19561C8.51491 4.6171 10.0622 5.20263 10.5722 6.45494ZM9.10476 10.1315C10.6843 9.48823 11.5183 7.78782 10.9181 6.3141C10.3178 4.84038 8.53315 4.20649 6.95363 4.84979C5.37411 5.49309 4.54013 7.1935 5.14034 8.66722C5.74055 10.1409 7.52524 10.7748 9.10476 10.1315Z"));
                }
                else if (text.equalsIgnoreCase(insts[4]) || text.equalsIgnoreCase(insts[5]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M1.94612 1.3613C2.51824 0.879566 3.53047 0.879566 4.05859 1.3613C4.05859 3.3978 4.05859 8.63139 4.05859 9.63868C3.31042 10.1204 2.7603 10.1204 1.94612 9.63868C1.94611 8.80657 1.94612 2.74088 1.94612 1.3613Z M4.4108 1.65351C4.98293 1.20576 5.99515 1.20576 6.52327 1.65351C6.52327 3.54632 6.52327 8.41062 6.52327 9.34685C5.7751 9.79461 5.22498 9.79461 4.4108 9.34685C4.4108 8.57345 4.4108 2.93574 4.4108 1.65351Z M6.87549 1.93346C7.44761 1.52088 8.45984 1.52088 8.98796 1.93346C8.98796 3.67762 8.98796 8.15991 8.98796 9.02261C8.23979 9.43521 7.68967 9.43521 6.87549 9.02261C6.87549 8.30995 6.87549 3.11499 6.87549 1.93346Z M9.33992 2.17877C9.91204 1.78963 10.9243 1.78964 11.4524 2.17877C11.4524 3.82383 11.4524 8.05145 11.4524 8.86513C10.7042 9.25429 10.1541 9.25429 9.33992 8.86513C9.33991 8.19296 9.33992 3.29318 9.33992 2.17877Z M11.8047 2.58125C12.3769 2.239 13.3891 2.239 13.9172 2.58125C13.9172 4.02811 13.9172 7.74638 13.9172 8.46203C13.169 8.8043 12.6189 8.8043 11.8047 8.46203C11.8047 7.87084 11.8047 3.56139 11.8047 2.58125Z M14.225 2.90039C14.7971 2.60034 15.8093 2.60034 16.3374 2.90039C16.3374 4.16887 16.3374 7.42872 16.3374 8.05614C15.5893 8.35621 15.0391 8.35621 14.225 8.05614C14.225 7.53784 14.225 3.75969 14.225 2.90039Z M16.6454 3.22429C17.1699 2.9594 18.0978 2.9594 18.5819 3.22429C18.5819 4.34412 18.5819 7.22196 18.5819 7.77585C17.896 8.04076 17.3918 8.04076 16.6454 7.77585C16.6454 7.31829 16.6454 3.98289 16.6454 3.22429Z M19 4.40524L1 2.74101V7.95269L19 6.72642V4.40524Z"));
                }
                else if (text.equalsIgnoreCase(insts[6]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M3.05328 1.2878V3.65734L2.78018 7.34116M3.94339 1.2878V3.65734L3.72086 7.84001M4.91441 1.2878L4.84361 3.65734L4.60085 8.2813M5.7944 1.2878L5.7236 3.65734L5.5213 8.82812M6.70474 1.2878V3.65734L6.42152 9.44209M7.57461 1.21105L7.44312 10.0369M8.4546 1L8.42426 3.65734L8.51529 9.23103M9.41551 1L9.34471 3.75327L9.43574 8.60747M10.2753 1.13431V3.65734L10.3562 8.06065M11.1654 1.13431V3.65734L11.2362 7.68652M12.0555 1.13431V3.75327L12.1667 7.21645M1.66879 2.28702L1.03167 17.2361C1.01438 17.6416 1.33847 17.9798 1.74435 17.9798H13.1933C13.595 17.9798 13.9175 17.6482 13.9064 17.2466L13.4908 2.29757C13.4801 1.91148 13.164 1.60406 12.7778 1.60406H2.38147C1.99932 1.60406 1.68506 1.90522 1.66879 2.28702ZM9.3449 13.6249C9.3449 14.6369 8.5207 15.4572 7.504 15.4572C6.4873 15.4572 5.6631 14.6369 5.6631 13.6249C5.6631 12.613 6.4873 11.7926 7.504 11.7926C8.5207 11.7926 9.3449 12.613 9.3449 13.6249ZM2.20336 3.68892C2.20336 3.5658 2.30316 3.466 2.42627 3.466H12.6617C12.7848 3.466 12.8846 3.5658 12.8846 3.68892V3.74193C12.8846 3.86505 12.7848 3.96485 12.6617 3.96485H2.42627C2.30316 3.96485 2.20336 3.86505 2.20336 3.74193V3.68892Z"));
                }
                else if (text.equalsIgnoreCase(insts[7]) || text.equalsIgnoreCase(insts[13]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M14.5 1H2.5C1.67157 1 1 1.61561 1 2.375V10.625C1 11.3844 1.67157 12 2.5 12H14.5C15.3284 12 16 11.3844 16 10.625V2.375C16 1.61561 15.3284 1 14.5 1Z M4 3.5H7M10 3.5L10.0075 3M13 3V3.5M1 6H16M4 6V9M7 6V9M10 6V9M13 6V9"));
                }
                else if (text.equalsIgnoreCase(insts[8]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M9.25707 3.76016L9.34103 3.62897L9.25707 3.76016ZM10.6016 5.22332L10.5036 5.34444L10.6016 5.22332ZM10.8501 5.92073L10.9886 5.84904L10.985 5.84284L10.8501 5.92073ZM11.9445 6.98612L11.9968 6.8394L11.9445 6.98612ZM13.3018 6.83621L13.1667 6.75871V6.75871L13.3018 6.83621ZM13.3612 6.83993L13.2167 6.89812L13.2167 6.89812L13.3612 6.83993ZM14.0751 7.30957L14.0455 7.46249L14.0751 7.30957ZM6.0067 7.66515L5.89304 7.77165L6.0067 7.66515ZM7.69078 8.71983L7.79199 8.60143L7.69078 8.71983ZM8.42186 8.83683L8.36985 8.98382L8.37671 8.9859L8.42186 8.83683ZM9.66919 9.71828L9.80388 9.64006L9.66919 9.71828ZM9.76968 11.0801L9.6688 10.9615H9.6688L9.76968 11.0801ZM9.78417 11.1378L9.81499 10.9851L9.78417 11.1378ZM10.3763 11.7539L10.2313 11.811L10.3763 11.7539ZM2.83801 2.2576L2.71688 2.15967L2.62116 2.27807L2.73735 2.37646L2.83801 2.2576ZM9.4953 7.8951L9.39465 8.01396L9.52999 8.12857L9.62617 7.97956L9.4953 7.8951ZM10.1552 7.13477L10.2531 7.25591L10.4097 7.12934L10.2478 7.00957L10.1552 7.13477ZM3.11016 1.92099L3.20281 1.79579L3.08286 1.70701L2.98904 1.82306L3.11016 1.92099ZM10.4349 9.01585C10.3808 9.08275 10.3912 9.18082 10.4581 9.2349C10.525 9.28899 10.6231 9.2786 10.6772 9.21171L10.4349 9.01585ZM14.0869 10.8314L14.1848 10.7103L14.0869 10.8314ZM15.4495 12.1224L15.3283 12.0244L15.4495 12.1224ZM13.8915 11.0731L13.9934 10.9553L13.9918 10.9539L13.8915 11.0731ZM12.8184 10.4465L12.8593 10.2962L12.8184 10.4465ZM12.0842 10.0334L11.9712 9.92626L11.8552 10.0486L11.9863 10.1545L12.0842 10.0334ZM12.6947 9.27832L12.7927 9.15719L12.6615 9.05119L12.5662 9.19028L12.6947 9.27832ZM13.2174 9.97167L13.3601 9.9094L13.2174 9.97167ZM12.4114 9.66603L12.5326 9.76381L12.4114 9.66603ZM2.92124 2.45965L2.81184 2.57052L2.90542 2.66285L3.01215 2.58612L2.92124 2.45965ZM1.85025 1.45834L1.77043 1.59209L1.85025 1.45834ZM1.44841 1.43434L1.47196 1.28037L1.44841 1.43434ZM1.24981 0.972877L1.38753 0.900125L1.38753 0.900125L1.24981 0.972877ZM1.08683 0.69066L1.20795 0.788588L1.08683 0.69066ZM1.26336 0.472319L1.38448 0.570247V0.570247L1.26336 0.472319ZM1.57345 0.572586L1.55915 0.727686H1.55915L1.57345 0.572586ZM2.15958 1.07574L2.09026 1.21523L2.09026 1.21523L2.15958 1.07574ZM3.38463 1.88651L3.52318 1.95767L3.57766 1.85162L3.48951 1.77135L3.38463 1.88651ZM3.73334 1.39695C3.78743 1.33006 3.77704 1.23199 3.71015 1.1779C3.64326 1.12382 3.54518 1.1342 3.4911 1.2011L3.73334 1.39695ZM2.25228 2.73331C2.1982 2.80021 2.20858 2.89828 2.27548 2.95236C2.34237 3.00645 2.44044 2.99606 2.49453 2.92917L2.25228 2.73331ZM2.81156 0.969004C2.86565 0.902111 2.85526 0.804039 2.78837 0.749955C2.72147 0.69587 2.6234 0.706254 2.56932 0.773148L2.81156 0.969004ZM1.64021 1.92231C1.58612 1.9892 1.59651 2.08728 1.6634 2.14136C1.73029 2.19544 1.82836 2.18506 1.88245 2.11817L1.64021 1.92231ZM6.72558 4.49665C6.91675 4.26021 7.30612 3.95713 7.76593 3.79172C8.22298 3.62731 8.72705 3.60591 9.17312 3.89136L9.34103 3.62897C8.78769 3.27488 8.17508 3.31348 7.66049 3.49859C7.14867 3.68271 6.71143 4.01869 6.48334 4.3008L6.72558 4.49665ZM9.17312 3.89136C9.78353 4.28197 10.0131 4.5617 10.1341 4.76608C10.1999 4.87713 10.23 4.95655 10.2825 5.0598C10.3324 5.15788 10.3936 5.25548 10.5036 5.34444L10.6995 5.1022C10.6367 5.0514 10.5996 4.99616 10.5602 4.91861C10.5234 4.84622 10.4732 4.72721 10.4022 4.60734C10.2497 4.34987 9.97988 4.03778 9.34103 3.62897L9.17312 3.89136ZM10.5036 5.34444C10.5792 5.40557 10.658 5.46222 10.7529 5.49354C10.8519 5.5262 10.9531 5.52669 11.0686 5.50465L11.0102 5.19866C10.93 5.21397 10.8851 5.20914 10.8505 5.19771C10.8118 5.18495 10.7695 5.15876 10.6995 5.1022L10.5036 5.34444ZM10.9515 5.23714C10.8591 5.31067 10.7557 5.41254 10.6961 5.53938C10.6326 5.67459 10.6212 5.83586 10.7152 5.99863L10.985 5.84284C10.9486 5.77984 10.952 5.72741 10.9781 5.67178C11.0082 5.60778 11.0691 5.54169 11.1455 5.48088L10.9515 5.23714ZM10.7118 5.99235C10.7892 6.14177 10.9372 6.37191 11.136 6.59051C11.3335 6.80784 11.5919 7.02577 11.8922 7.13283L11.9968 6.8394C11.7646 6.75661 11.5473 6.57986 11.3665 6.38097C11.1868 6.18335 11.054 5.97573 10.9884 5.84912L10.7118 5.99235ZM11.8922 7.13283C12.2357 7.25528 12.536 7.34607 12.7903 7.33432C12.9226 7.3282 13.0466 7.29447 13.159 7.22194C13.2704 7.15 13.3611 7.046 13.4369 6.91372L13.1667 6.75871C13.1089 6.85949 13.0497 6.92169 12.9901 6.9602C12.9313 6.99813 12.8627 7.01912 12.7759 7.02313C12.5918 7.03164 12.3472 6.96431 11.9968 6.8394L11.8922 7.13283ZM13.2167 6.89812C13.2521 6.98609 13.3139 7.10333 13.4465 7.21169C13.5775 7.31869 13.7672 7.40865 14.0455 7.46249L14.1047 7.15664C13.8635 7.11 13.7252 7.03715 13.6436 6.97046C13.5637 6.90514 13.5282 6.8378 13.5057 6.78175L13.2167 6.89812ZM14.0455 7.46249C15.0465 7.6561 15.8888 8.21444 16.2291 9.01408C16.5653 9.8043 16.433 10.8847 15.3707 12.1767L15.6113 12.3746C16.7187 11.0278 16.9127 9.82521 16.5157 8.89212C16.1227 7.96844 15.1723 7.36314 14.1047 7.15664L14.0455 7.46249ZM13.4369 6.91372C13.3877 6.99953 13.2565 6.99691 13.2167 6.89812L13.5057 6.78175C13.4455 6.63226 13.2432 6.62549 13.1667 6.75871L13.4369 6.91372ZM6.03948 4.85001C5.76053 5.1651 5.50648 5.65417 5.42806 6.18193C5.34905 6.71365 5.4476 7.29628 5.89304 7.77165L6.12035 7.55865C5.75449 7.1682 5.6677 6.68863 5.73619 6.22772C5.80527 5.76286 6.03157 5.3289 6.27272 5.0565L6.03948 4.85001ZM5.89304 7.77165C6.41165 8.3251 6.76777 8.53339 7.04875 8.63628C7.17957 8.68419 7.30574 8.7118 7.38363 8.73477C7.46709 8.75938 7.52817 8.78574 7.58958 8.83823L7.79199 8.60143C7.68443 8.5095 7.57728 8.4671 7.47174 8.43598C7.36064 8.40322 7.27706 8.38814 7.15587 8.34376C6.93283 8.26209 6.61587 8.08746 6.12035 7.55865L5.89304 7.77165ZM7.58958 8.83823C7.65797 8.89669 7.69145 8.93354 7.71107 8.96925C7.72863 9.00122 7.74157 9.04445 7.74116 9.1261L8.05268 9.12765C8.05326 9.01008 8.03428 8.9106 7.9841 8.81926C7.93597 8.73166 7.86589 8.6646 7.79199 8.60143L7.58958 8.83823ZM8.04335 9.20759C8.08918 9.12136 8.14303 9.04937 8.20047 9.00814C8.25039 8.9723 8.30132 8.9594 8.36991 8.98367L8.47381 8.68999C8.29661 8.6273 8.14014 8.66798 8.0188 8.75508C7.90497 8.8368 7.8237 8.95711 7.76828 9.06137L8.04335 9.20759ZM8.37671 8.9859C8.51316 9.02723 8.74155 9.11993 8.96866 9.26045C9.19722 9.40188 9.41068 9.58328 9.53449 9.79649L9.80388 9.64006C9.64379 9.36437 9.38233 9.15009 9.13257 8.99555C8.88136 8.8401 8.62804 8.73653 8.46701 8.68776L8.37671 8.9859ZM9.53449 9.79649C9.72128 10.1182 9.83215 10.3463 9.85741 10.5289C9.86932 10.615 9.8612 10.6863 9.83465 10.751C9.80768 10.8167 9.75734 10.8862 9.6688 10.9615L9.87055 11.1988C9.98676 11.1 10.0725 10.992 10.1228 10.8692C10.1736 10.7455 10.1841 10.6174 10.166 10.4862C10.1311 10.2341 9.987 9.9554 9.80388 9.64006L9.53449 9.79649ZM9.75336 11.2905C9.81259 11.3024 9.88526 11.325 9.96409 11.3917C10.0446 11.4597 10.1414 11.5824 10.2313 11.811L10.5212 11.6969C10.4175 11.4331 10.2944 11.263 10.1653 11.1538C10.0345 11.0432 9.90795 11.0039 9.81499 10.9851L9.75336 11.2905ZM10.2313 11.811C10.6293 12.8229 11.398 13.6468 12.3779 13.8645C13.3678 14.0844 14.5147 13.674 15.6367 12.3394L15.3982 12.1389C14.3219 13.4193 13.2838 13.7467 12.4455 13.5604C11.5972 13.3719 10.8944 12.6457 10.5212 11.6969L10.2313 11.811ZM9.6688 10.9615C9.55178 11.0609 9.59538 11.2586 9.75336 11.2905L9.81499 10.9851C9.9194 11.0062 9.94593 11.1347 9.87055 11.1988L9.6688 10.9615ZM2.73735 2.37646L9.39465 8.01396L9.59596 7.77623L2.93866 2.13873L2.73735 2.37646ZM9.62617 7.97956C9.68849 7.883 9.78706 7.72615 9.86865 7.62524L9.62641 7.42938C9.53146 7.54681 9.42122 7.72265 9.36444 7.81063L9.62617 7.97956ZM9.86865 7.62524C9.94687 7.5285 10.1697 7.32331 10.2531 7.25591L10.0573 7.01364C9.96694 7.08664 9.72472 7.30778 9.62641 7.42938L9.86865 7.62524ZM10.2478 7.00957L3.20281 1.79579L3.0175 2.04619L10.0625 7.25997L10.2478 7.00957ZM2.98904 1.82306L2.71688 2.15967L2.95913 2.35552L3.23128 2.01892L2.98904 1.82306ZM10.6772 9.21171L11.5892 8.08362L11.347 7.88776L10.4349 9.01585L10.6772 9.21171ZM13.9889 10.9525C14.0951 11.0384 14.2476 11.1487 14.4076 11.2654C14.5697 11.3835 14.7424 11.5104 14.8958 11.6337C15.0512 11.7586 15.1783 11.8731 15.2542 11.966C15.2929 12.0133 15.3093 12.0444 15.3143 12.0601C15.3179 12.0713 15.3089 12.0485 15.3283 12.0244L15.5706 12.2203C15.6379 12.1371 15.6349 12.04 15.6109 11.9651C15.5884 11.8946 15.5436 11.8278 15.4954 11.7689C15.3977 11.6493 15.249 11.5179 15.091 11.3909C14.9311 11.2624 14.7528 11.1316 14.5912 11.0137C14.4274 10.8942 14.2833 10.7899 14.1848 10.7103L13.9889 10.9525ZM15.3283 12.0244C15.343 12.0064 15.3602 12.0113 15.3429 12.0098C15.3208 12.008 15.2805 11.9968 15.2198 11.9665C15.1002 11.9069 14.9482 11.7978 14.7857 11.6655C14.6251 11.5347 14.4622 11.3877 14.3216 11.2579C14.1841 11.1309 14.0623 11.0149 13.9934 10.9553L13.7896 11.1909C13.8535 11.2462 13.9653 11.3529 14.1103 11.4868C14.2522 11.6179 14.4208 11.77 14.589 11.907C14.7551 12.0424 14.929 12.1696 15.0808 12.2453C15.1557 12.2826 15.2374 12.3137 15.3173 12.3203C15.4018 12.3273 15.5008 12.3066 15.5706 12.2203L15.3283 12.0244ZM13.9918 10.9539C13.68 10.6916 13.1993 10.3886 12.8593 10.2962L12.7776 10.5968C13.0543 10.672 13.4941 10.9422 13.7912 11.1922L13.9918 10.9539ZM12.8593 10.2962C12.573 10.2184 12.3007 10.0081 12.1822 9.91229L11.9863 10.1545C12.1043 10.2499 12.4216 10.5 12.7776 10.5968L12.8593 10.2962ZM12.5968 9.39944C12.7449 9.51917 12.9436 9.73357 13.0746 10.0339L13.3601 9.9094C13.2056 9.555 12.9721 9.30226 12.7927 9.15719L12.5968 9.39944ZM13.0746 10.0339C13.1114 10.1184 13.1809 10.2079 13.2542 10.2897C13.3301 10.3746 13.4212 10.4636 13.513 10.5478C13.6968 10.7164 13.8913 10.8736 13.9889 10.9525L14.1848 10.7103C14.0868 10.6311 13.8994 10.4795 13.7237 10.3183C13.6357 10.2376 13.5528 10.1564 13.4864 10.0821C13.4172 10.0047 13.3761 9.94597 13.3601 9.9094L13.0746 10.0339ZM12.0842 10.0334C12.1973 10.1406 12.1973 10.1406 12.1973 10.1406C12.1973 10.1406 12.1973 10.1405 12.1973 10.1405C12.1973 10.1405 12.1973 10.1405 12.1973 10.1405C12.1974 10.1405 12.1974 10.1404 12.1975 10.1404C12.1976 10.1402 12.1977 10.1401 12.198 10.1398C12.1984 10.1394 12.199 10.1387 12.1998 10.1379C12.2014 10.1362 12.2037 10.1337 12.2068 10.1305C12.2128 10.1241 12.2215 10.1149 12.2322 10.1033C12.2538 10.0802 12.2838 10.0479 12.3177 10.0107C12.3848 9.93715 12.4692 9.84243 12.5326 9.76381L12.2901 9.56824C12.2329 9.63915 12.1538 9.72812 12.0875 9.80085C12.0546 9.83688 12.0255 9.86833 12.0045 9.89075C11.9941 9.90196 11.9857 9.91089 11.9799 9.917C11.9771 9.92005 11.9748 9.92239 11.9734 9.92396C11.9726 9.92474 11.9721 9.92533 11.9717 9.92572C11.9715 9.92591 11.9714 9.92605 11.9713 9.92614C11.9713 9.92619 11.9712 9.92622 11.9712 9.92624C11.9712 9.92625 11.9712 9.92625 11.9712 9.92626C11.9712 9.92626 11.9712 9.92626 11.9712 9.92626C11.9712 9.92626 11.9712 9.92626 12.0842 10.0334ZM12.5326 9.76381C12.5945 9.68707 12.6675 9.58703 12.724 9.50788C12.7525 9.46796 12.7772 9.43268 12.7948 9.40737C12.8037 9.39471 12.8107 9.38452 12.8156 9.37747C12.818 9.37394 12.8199 9.37119 12.8212 9.36932C12.8218 9.36838 12.8223 9.36765 12.8227 9.36716C12.8228 9.36691 12.823 9.36672 12.8231 9.36658C12.8231 9.36652 12.8231 9.36646 12.8232 9.36642C12.8232 9.36641 12.8232 9.36639 12.8232 9.36638C12.8232 9.36637 12.8232 9.36637 12.8232 9.36636C12.8232 9.36636 12.8232 9.36636 12.6947 9.27832C12.5662 9.19028 12.5662 9.19027 12.5662 9.19027C12.5662 9.19027 12.5662 9.19027 12.5662 9.19027C12.5662 9.19028 12.5662 9.19028 12.5662 9.19029C12.5662 9.19032 12.5662 9.19035 12.5662 9.1904C12.5661 9.1905 12.566 9.19066 12.5658 9.19087C12.5655 9.1913 12.5651 9.19195 12.5645 9.19282C12.5633 9.19455 12.5615 9.19714 12.5592 9.20051C12.5545 9.20725 12.5477 9.21708 12.5392 9.22936C12.5221 9.25394 12.498 9.28822 12.4704 9.32698C12.4146 9.40519 12.346 9.49901 12.2901 9.56824L12.5326 9.76381ZM3.03063 2.34878C2.87534 2.19555 2.63523 1.96142 2.41941 1.75683C2.31159 1.65461 2.20912 1.5591 2.12603 1.48453C2.04886 1.41527 1.97443 1.35106 1.93006 1.32459L1.77043 1.59209C1.7702 1.59195 1.77406 1.59435 1.78341 1.60146C1.79207 1.60803 1.80312 1.61686 1.81665 1.6281C1.8437 1.65058 1.8779 1.68041 1.91796 1.71636C1.99796 1.78816 2.09808 1.88145 2.20509 1.9829C2.41895 2.18563 2.6575 2.41824 2.81184 2.57052L3.03063 2.34878ZM1.93006 1.32459C1.81682 1.25701 1.70925 1.2586 1.62884 1.26724C1.60954 1.26932 1.59069 1.27195 1.57474 1.27415C1.55797 1.27646 1.54406 1.27836 1.53063 1.27976C1.5039 1.28256 1.48613 1.28254 1.47196 1.28037L1.42485 1.5883C1.47661 1.59622 1.52427 1.59364 1.56305 1.58959C1.58237 1.58756 1.60124 1.58496 1.61733 1.58274C1.63424 1.5804 1.64833 1.57846 1.66214 1.57697C1.71417 1.57138 1.74159 1.57488 1.77043 1.59209L1.93006 1.32459ZM1.47196 1.28037C1.48528 1.28241 1.4945 1.29328 1.49416 1.29272C1.48938 1.28491 1.48157 1.26524 1.4726 1.22191C1.46842 1.2017 1.46466 1.18008 1.46034 1.15511C1.45618 1.13105 1.4515 1.10388 1.44596 1.07678C1.43516 1.02398 1.41889 0.95948 1.38753 0.900125L1.11209 1.04563C1.12235 1.06505 1.13163 1.09455 1.14076 1.13921C1.14519 1.16084 1.14907 1.18326 1.15338 1.20818C1.15753 1.2322 1.16215 1.25895 1.16755 1.28504C1.17774 1.3343 1.19393 1.39892 1.22845 1.45532C1.2674 1.51897 1.33121 1.57397 1.42485 1.5883L1.47196 1.28037ZM1.38753 0.900125C1.33551 0.801644 1.26567 0.729745 1.23605 0.695187C1.21616 0.671988 1.22028 0.672864 1.22488 0.685236C1.22853 0.695076 1.23319 0.713573 1.22976 0.737079C1.22626 0.761128 1.21602 0.778608 1.20795 0.788588L0.965706 0.592731C0.944765 0.618632 0.927365 0.651948 0.921506 0.692136C0.915726 0.731781 0.922837 0.766721 0.932855 0.793695C0.950177 0.840334 0.982659 0.878241 0.999548 0.89794C1.04348 0.94918 1.08088 0.986548 1.11209 1.04563L1.38753 0.900125ZM1.20795 0.788588L1.38448 0.570247L1.14224 0.374391L0.965706 0.592731L1.20795 0.788588ZM1.38448 0.570247C1.36396 0.595623 1.33524 0.610187 1.30802 0.614402C1.28582 0.617839 1.27126 0.613465 1.2709 0.613365C1.26952 0.612981 1.27231 0.613672 1.28117 0.617855C1.28964 0.621851 1.29991 0.627222 1.31358 0.634618C1.33833 0.648008 1.37588 0.669148 1.41405 0.686347C1.45241 0.703636 1.50289 0.722501 1.55915 0.727686L1.58774 0.417486C1.581 0.416864 1.56673 0.413468 1.54204 0.40234C1.51714 0.391121 1.49333 0.377685 1.46182 0.360638C1.43658 0.346981 1.39561 0.324733 1.35452 0.313283C1.31498 0.302265 1.21371 0.285993 1.14224 0.374391L1.38448 0.570247ZM1.55915 0.727686C1.59888 0.731347 1.64866 0.730831 1.68394 0.731254C1.72454 0.73174 1.76001 0.7332 1.79164 0.738196C1.85473 0.74816 1.87037 0.765804 1.87873 0.785516L2.16554 0.663941C2.09627 0.500541 1.95058 0.447921 1.84023 0.430495C1.78515 0.421796 1.73088 0.420279 1.68767 0.419762C1.63913 0.41918 1.61102 0.419632 1.58774 0.417486L1.55915 0.727686ZM1.87873 0.785516C1.91003 0.859355 1.91657 0.913973 1.93143 0.983468C1.94488 1.04637 1.9718 1.15635 2.09026 1.21523L2.2289 0.936264C2.25077 0.947134 2.24778 0.973166 2.23606 0.918337C2.22574 0.870102 2.21186 0.773214 2.16554 0.663941L1.87873 0.785516ZM2.09026 1.21523C2.09015 1.21517 2.09055 1.21537 2.09158 1.21592C2.09257 1.21645 2.09392 1.21718 2.09567 1.21815C2.09919 1.2201 2.10375 1.22269 2.10943 1.22599C2.12079 1.23258 2.13544 1.24131 2.15316 1.25205C2.18854 1.27351 2.2346 1.30204 2.28816 1.3357C2.39519 1.40295 2.53075 1.48974 2.66798 1.57927C2.8053 1.66886 2.94362 1.76076 3.0564 1.83832C3.17318 1.91864 3.25241 1.97676 3.27976 2.00167L3.48951 1.77135C3.44321 1.72919 3.34455 1.65842 3.23292 1.58165C3.11728 1.50212 2.97666 1.40871 2.8382 1.31838C2.69965 1.22799 2.5626 1.14024 2.4539 1.07193C2.34964 1.00642 2.26186 0.952643 2.2289 0.936264L2.09026 1.21523ZM3.24609 1.81534C3.12217 2.05659 3.0076 2.20575 2.83032 2.33318L3.01215 2.58612C3.24201 2.42089 3.38501 2.22666 3.52318 1.95767L3.24609 1.81534ZM2.49453 2.92917L3.73334 1.39695L3.4911 1.2011L2.25228 2.73331L2.49453 2.92917ZM1.88245 2.11817L2.81156 0.969004L2.56932 0.773148L1.64021 1.92231L1.88245 2.11817Z"));
                }
                else if (text.equalsIgnoreCase(insts[9]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M7.07593 12.1151C7.2466 11.9219 7.64481 11.7288 8.04303 11.8254M10.1479 10.5215C10.0342 10.2317 10.7168 9.79113 11.115 9.74887C11.6839 9.68851 12.5372 9.87441 12.9923 10.9561C13.1142 11.2458 13.2199 11.7287 13.1061 11.9219M10.1479 10.5215L7.98618 11.8254C8.30854 11.9059 8.9592 12.2065 9.2946 12.598C9.7497 13.1292 9.73761 13.5345 9.7945 13.8725M10.1479 10.5215C10.4703 10.4088 11.0351 10.3418 11.5132 10.6665C12.0821 11.0528 12.1803 11.8803 12.0097 12.5563M17.4376 15.3244L16.1315 14.6449C16.0804 14.6183 16.0192 14.6194 15.9691 14.6478L15.8555 14.7121C15.8062 14.74 15.7628 14.7772 15.7279 14.8218L15.6049 14.9783C15.5448 15.0548 15.5122 15.1493 15.5122 15.2465V15.3392C15.5122 15.4005 15.5452 15.4571 15.5986 15.4874L16.8555 16.1986M9.95524 13.9985L16.1791 9.81766M9.95524 13.9985L9.41792 18.3694M9.95524 13.9985L1 8.67742M16.1791 9.81766L15.1493 13.9985L9.41792 18.3694M16.1791 9.81766L15.5075 9.43758M9.41792 18.3694L1.44776 12.7823L1 8.67742M1 8.67742L7.49255 5.94087M7.30934 11.9277L3.89018 9.84568L6.22258 8.39702L9.8634 10.6183M7.01911 9.31427L9.46529 10.8112M6.67774 9.55598L9.12392 11.0529M6.45023 9.9423L8.72575 11.3427M6.10887 10.2319L8.32749 11.584M5.82453 10.5216L7.92938 11.7771M7.13278 9.16966L5.59681 10.7632L7.30345 11.8738L8.04299 11.7772L9.69273 10.7149L7.13278 9.16966ZM14.751 12.9302L14.3911 12.6258L14.1626 12.8972L14.4123 13.1802C14.4754 13.2517 14.4675 13.3609 14.3979 13.426C14.2413 13.5726 14.0445 13.7794 13.9899 13.9184C13.9182 14.1009 14.0794 14.2732 14.169 14.3365L15.4675 15.0587L15.7361 14.7546C15.3779 14.5519 14.6346 14.1237 14.5272 14.0325C14.3928 13.9184 14.751 13.6144 14.8854 13.5004C15.0197 13.3863 15.0197 13.1203 14.751 12.9302ZM10.4237 1.02219L18.8973 3.92907C18.9495 3.947 18.9711 4.0092 18.9412 4.05565L14.5638 10.8555C14.5402 10.892 14.493 10.905 14.4541 10.8855L6.85785 7.08385C6.81368 7.06174 6.79754 7.00682 6.82272 6.96433L10.3229 1.0593C10.3435 1.0246 10.3856 1.0091 10.4237 1.02219ZM14.4947 12.3046C14.5956 12.358 14.538 12.5908 14.3662 12.8247C14.1944 13.0586 13.9734 13.2049 13.8726 13.1515C13.7717 13.0982 13.8293 12.8653 14.0011 12.6314C14.1729 12.3976 14.3939 12.2512 14.4947 12.3046ZM17.5473 15.1603C17.6505 15.2102 17.5544 15.5188 17.3325 15.8495C17.1107 16.1802 16.8471 16.4079 16.7438 16.358C16.6406 16.308 16.7367 15.9995 16.9586 15.6688C17.1804 15.338 17.444 15.1104 17.5473 15.1603ZM5.99017 10.012C5.95224 10.2767 5.6181 10.46 5.24384 10.4214C4.86957 10.3827 4.59692 10.1368 4.63485 9.87207C4.67278 9.60733 5.00693 9.42404 5.38119 9.46267C5.75545 9.50131 6.0281 9.74724 5.99017 10.012ZM6.96403 9.11255C6.9261 9.37729 6.59195 9.56058 6.21769 9.52195C5.84343 9.48331 5.57078 9.23738 5.60871 8.97264C5.64664 8.7079 5.98078 8.52461 6.35504 8.56324C6.72931 8.60188 7.00196 8.84781 6.96403 9.11255Z"));
                }
                else if (text.equalsIgnoreCase(insts[10]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M1.21593 1.58758L12.9623 1.00232C12.9993 1.00047 13.0364 1.00566 13.0716 1.01762L14.1394 1.38084M1.21593 1.58758L2.04288 2.1205M1.21593 1.58758V13.4498M14.1394 1.38084L14.732 4.30274M14.1394 1.38084L2.04288 2.1205M14.732 4.30274L15.9464 6.02751C15.9813 6.07706 16 6.13618 16 6.19678V7.60566C16 7.75699 15.8851 7.88361 15.7345 7.8983L14.732 7.99602M14.732 4.30274L2.57121 5.2767M3.6049 9.08069V7.24013C3.6049 7.19078 3.59248 7.14222 3.56878 7.09894L2.57121 5.2767M3.6049 9.08069L3.02137 8.71501C2.82555 8.59229 2.57121 8.73306 2.57121 8.96415V15.0164M3.6049 9.08069L14.732 7.99602M2.57121 5.2767L2.04288 2.1205M1.21593 13.4498L2.57121 15.0164M1.21593 13.4498L1.13963 13.4968C1.05284 13.5504 1 13.6451 1 13.7471V14.2232C1 14.2933 1.02506 14.3611 1.07065 14.4144L2.82848 16.4681M2.57121 15.0164L2.97977 14.9555C3.10872 14.9363 3.19392 14.8113 3.16461 14.6842C3.13475 14.5549 3.22361 14.4281 3.35541 14.4121L13.603 13.1673C13.6649 13.1598 13.7277 13.1722 13.7821 13.2027L14.3461 13.5187M2.57121 15.0164L2.80279 15.5333C2.81973 15.5711 2.82848 15.6121 2.82848 15.6535V16.4681M14.732 7.99602L14.8744 13.4498M14.8744 13.4498L14.3461 13.5187M14.8744 13.4498L15.7082 13.9832C15.7927 14.0373 15.8438 14.1306 15.8438 14.2309V14.5076C15.8438 14.6564 15.7327 14.7817 15.585 14.7995L15.0444 14.8648M14.3461 13.5187L14.9112 13.9864C14.9755 14.0396 15.0142 14.1176 15.0176 14.201L15.0444 14.8648M15.0444 14.8648L13.7904 13.9788C13.7311 13.9369 13.6584 13.9185 13.5863 13.927L10.2642 14.3191C10.1945 14.3273 10.1301 14.3602 10.0825 14.4117L9.73728 14.786C9.69035 14.8369 9.62699 14.8696 9.55833 14.8783L7.23785 15.1741C7.15384 15.1848 7.06929 15.1588 7.00586 15.1027L6.7285 14.8573C6.66459 14.8008 6.57928 14.7748 6.49471 14.7861L3.87884 15.1359C3.6935 15.1607 3.60244 15.375 3.71325 15.5256C3.74434 15.5678 3.7611 15.6189 3.7611 15.6714V16.0732C3.7611 16.2184 3.65504 16.3419 3.51146 16.3638L2.82848 16.4681M4.46859 6.90759L5.3231 7.23837M5.69059 6.87086L6.54511 7.20164M6.72898 6.74212L7.5835 7.0729M7.76717 6.63195L8.62168 6.96273M8.80555 6.53993L9.66007 6.87071M10.0736 6.46648L10.9281 6.79726M11.3416 6.30143L12.1961 6.63221M12.6094 6.20941L13.4639 6.54019M13.7672 6.13596L14.6218 6.46675M15.3311 6.83625L4.3333 7.79391C4.1615 7.80887 4.01377 7.67345 4.01377 7.50099V7.46717C4.01377 7.42532 4.00483 7.38394 3.98756 7.34582L3.91946 7.19554C3.83555 7.01037 3.96039 6.79795 4.16299 6.78116L14.4765 5.92645C14.5294 5.92206 14.5826 5.93212 14.6303 5.95554L15.4229 6.34464C15.5118 6.38827 15.5681 6.47865 15.5681 6.57766C15.5681 6.71229 15.4652 6.82457 15.3311 6.83625ZM8.32364 5.75512L9.74308 5.65175C9.79762 5.64778 9.84405 5.69096 9.84405 5.74563C9.84405 5.79455 9.80658 5.83531 9.75784 5.83943L8.33968 5.95916C8.28921 5.96342 8.24322 5.93012 8.23151 5.88084C8.21694 5.8195 8.26076 5.7597 8.32364 5.75512Z"));
                }
                else if (text.equalsIgnoreCase(insts[11]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M38.4638 6.50747C28.18 2.96739 1.86572 6.77007 1.32327 7.31282C0.803192 7.83318 1.00196 10.0674 1.28463 10.4705C1.306 10.501 1.33956 10.5095 1.37581 10.5011C5.51804 9.53296 24.2213 7.51559 38.6952 9.64885C38.7652 9.65917 38.8283 9.60683 38.8337 9.53625C38.8986 8.69354 39.026 8.466 38.5391 6.59133C38.529 6.55241 38.5018 6.52056 38.4638 6.50747Z M2.83107 2.81445C2.83219 2.76053 2.86787 2.7147 2.92023 2.7018C3.34562 2.59698 5.20512 2.16896 5.79199 2.54245C5.79199 11.7214 5.42972 35.2716 5.49011 37.8697C4.82584 38.0494 3.6784 37.9904 3.6784 37.9904C3.6784 37.9904 2.83302 37.9904 2.16869 37.7489C2.16873 34.7063 2.7923 4.67847 2.83107 2.81445Z M5.6098 2.45677C5.61047 2.39919 5.65074 2.35737 5.70747 2.34741C6.10863 2.27699 7.65644 2.0226 8.38874 2.15278C8.38874 11.3318 8.38874 30.9238 8.38874 33.5821C7.90563 33.9444 6.75825 34.0083 6.75825 34.0083C6.75825 34.0083 5.97333 34.0687 5.30902 33.8875C5.30873 28.4086 5.59021 4.13953 5.6098 2.45677Z M8.3883 2.18945C8.3886 2.07345 8.47068 1.98729 8.58506 1.96793C9.09789 1.88116 10.4853 1.66934 11.1667 1.79048C11.1667 10.9695 11.2874 27.7836 11.2874 30.4419C10.8043 30.8042 9.77773 30.7438 9.77773 30.7438C9.77773 30.7438 8.99267 30.7438 8.32837 30.5627C8.32809 25.1871 8.38253 4.38046 8.3883 2.18945Z M11.1068 1.70344C11.1065 1.58766 11.1876 1.49992 11.3017 1.4799C11.9372 1.3683 13.9135 1.06026 14.0653 1.51587C14.0653 10.6949 14.1257 26.5154 14.1257 29.1737C13.6426 29.536 12.616 29.4756 12.616 29.4756C12.616 29.4756 11.8309 29.4756 11.1666 29.2945C11.1663 23.9249 11.1126 3.85786 11.1068 1.70344Z M14.0612 1.53557C14.0633 1.41599 14.153 1.32363 14.2713 1.3063C15.2124 1.16851 16.402 0.897614 16.964 1.51547C16.964 10.6945 17.0243 22.8921 17.0243 25.5504C16.5412 25.9127 15.5146 25.8523 15.5146 25.8523C15.5146 25.8523 14.7296 25.8523 14.0653 25.6711C14.065 20.1305 14.0078 4.57948 14.0612 1.53557Z M16.8978 1.40137C16.9004 1.222 17.0351 1.07634 17.2132 1.05521C18.1 0.950037 19.1606 0.862522 19.7209 1.14779C19.7588 1.16705 19.7808 1.20663 19.7808 1.24907C19.7815 10.4105 19.923 20.6039 19.923 23.2556C19.3191 23.5576 18.4133 23.4972 18.4133 23.4972C18.4133 23.4972 17.749 23.4972 16.9639 23.3764C16.9636 17.9022 16.8516 4.56572 16.8978 1.40137Z M19.6756 1.46975C19.6781 1.28678 19.8181 1.13943 20.0007 1.12829C20.7915 1.08004 21.7017 1.11808 22.3478 1.14423C22.4776 1.14949 22.5801 1.25673 22.5801 1.38661C22.5821 10.4722 22.7008 18.6271 22.7008 21.2628C22.0969 21.5648 21.2515 21.5044 21.2515 21.5044C21.2515 21.5044 20.5872 21.5044 19.8022 21.3836C19.8019 15.9188 19.6343 4.52158 19.6756 1.46975Z M22.5682 1.36158C22.5725 1.23922 22.6719 1.15339 22.7943 1.15465C23.3779 1.16068 24.5966 1.18956 25.3707 1.27556C25.4902 1.28884 25.5781 1.39256 25.5781 1.51277C25.5821 10.5747 25.841 16.6321 25.841 19.27C25.2371 19.5719 24.3917 19.6323 24.3917 19.6323C24.3917 19.6323 23.3651 19.7531 22.58 19.5719C22.5798 14.2015 22.5068 3.12618 22.5682 1.36158Z M25.4721 1.59167C25.4753 1.40871 25.6153 1.26003 25.7981 1.25107C26.6132 1.2111 27.5775 1.29601 28.2719 1.39247C28.39 1.40888 28.4767 1.51322 28.4768 1.63245C28.4807 10.6619 28.7396 14.5789 28.7396 17.2168C28.1357 17.5188 27.2903 17.5791 27.2903 17.5791C27.2903 17.5791 26.5053 17.6999 25.7202 17.5188C25.4882 12.0075 25.4233 4.37849 25.4721 1.59167Z M28.3108 1.77369C28.3135 1.59073 28.4538 1.44072 28.6367 1.43376C29.3855 1.40524 30.0943 1.52804 30.6975 1.631C30.8108 1.65033 30.8952 1.74996 30.8992 1.86483C31.1973 10.4577 31.3953 12.8289 31.2156 15.4655C30.6117 15.7675 30.1889 15.7667 30.1889 15.7667C30.1889 15.7667 29.4039 15.8874 28.6188 15.7063C28.445 10.2604 28.2713 4.42463 28.3108 1.77369Z M30.7271 2.01562C30.729 1.83264 30.8695 1.68152 31.0525 1.67951C31.7703 1.67165 32.3641 1.87291 32.9828 1.99093C33.0999 2.01326 33.187 2.1185 33.1871 2.23773C33.1939 11.2264 33.6311 12.5863 33.6311 15.224C33.0272 15.526 32.363 15.4655 32.363 15.4655C32.363 15.4655 31.9402 15.4052 31.1552 15.224C31.0394 9.77999 30.7014 4.61379 30.7271 2.01562Z M33.0209 2.44024C33.024 2.25705 33.1646 2.10401 33.3478 2.10083C34.0136 2.08926 34.4355 2.2632 35.0272 2.35892C35.1482 2.3785 35.2402 2.4864 35.2403 2.60901C35.2435 11.5605 35.4428 11.1384 35.4428 13.7752C34.8389 14.0772 34.4162 13.9558 34.4162 13.9558C34.4162 13.9558 34.1747 13.8954 33.5106 13.7752C33.1045 8.32409 32.977 5.04488 33.0209 2.44024Z M35.0736 2.80231C35.077 2.61936 35.2175 2.46613 35.4004 2.46318C36.0562 2.45263 36.4344 2.6325 36.9808 2.76768C37.092 2.79519 37.1726 2.89911 37.1727 3.01365C37.1756 11.9669 37.3752 10.4122 37.3752 13.0508C37.194 13.2312 36.3486 13.2312 36.3486 13.2312C36.3486 13.2312 35.8051 13.2312 35.322 13.05C35.1486 7.67587 35.0306 5.17725 35.0736 2.80231Z M38.4638 6.50747C28.18 2.96739 1.86572 6.77007 1.32327 7.31282C0.803192 7.83318 1.00196 10.0674 1.28463 10.4705C1.306 10.501 1.33956 10.5095 1.37581 10.5011C5.51804 9.53296 24.2213 7.51559 38.6952 9.64885C38.7652 9.65917 38.8283 9.60683 38.8337 9.53625C38.8986 8.69354 39.026 8.466 38.5391 6.59133C38.529 6.55241 38.5018 6.52056 38.4638 6.50747Z"));
                }
                else if (text.equalsIgnoreCase(insts[12]))
                {
                    icon = Drawable::parseSVGPath(EASY_OBFUS("M18.5904 2.39842C18.2298 1.54595 16.2461 0.824625 15.4756 1.03774C15.2078 1.1047 14.8759 1.21961 14.492 1.37435M18.5904 2.39842C18.656 2.54596 18.7609 2.91646 18.656 3.21811C17.3839 3.53286 8.44274 9.2018 4.22956 11.9887M18.5904 2.39842C18.3457 2.5168 18.0414 2.67109 17.6888 2.85544M4.22956 11.0707C3.21691 11.0707 1.15053 9.71153 1.0078 8.9683M4.22956 11.0707V11.9887M4.22956 11.0707C5.24367 10.2605 6.86367 9.18155 8.67225 8.05409M4.22956 11.0707L8.67225 8.05409M1.0078 8.9683C1.00265 8.94147 1 8.91545 1 8.89032M1.0078 8.9683L1.13115 10.2018C1.56394 11.0805 3.09839 12.1199 4.22956 11.9887M1.0078 8.9683L1 8.89032M1 8.89032C1.51637 8.56825 2.11513 8.19918 2.77052 7.80039M14.492 1.37435C15.6724 1.37435 17.2462 2.2017 17.6888 2.85544M14.492 1.37435C11.7605 2.47544 6.39799 5.59318 2.77052 7.80039M17.6888 2.85544C15.6104 3.94197 11.8502 6.07298 8.67225 8.05409M8.67225 8.05409C8.14765 7.3821 6.73779 7.09846 5.86893 7.36075C4.1303 7.88562 3.21315 8.05409 2.77052 7.80039M3.44289 7.9186C7.22984 5.8366 14.9972 1.52834 15.3119 1.47588M5.52473 7.45888L15.9019 1.70469M7.18064 7.31166L16.6234 2.0001M8.11521 7.59006L17.1973 2.39326"));
                }
                
                Rectangle<float> rect {x, y, w, h};
                AffineTransform transform = icon.getTransformToScaleToFit(rect, true, Justification::centred);
                g.strokePath(icon, PathStrokeType(0.5f / 151.f * currWidth), transform);
            }
        }
    }
}

RegistrationWindowTextEditorLnF::RegistrationWindowTextEditorLnF(int skinIdxToUse, int idxToUse) : PluginLnF(skinIdxToUse, idxToUse)
{
    setColour(CaretComponent::ColourIds::caretColourId, Colours::white);
}

void RegistrationWindowTextEditorLnF::drawTextEditorOutline(Graphics& g, int width, int height, TextEditor& textEditor)
{
    auto textEditorWidth = textEditor.getWidth();
    auto cornerSize = 0.0273972602739726f * textEditorWidth;
    auto lineThickness = 0.0034246575342466f * textEditorWidth;

    if (dynamic_cast<AlertWindow*> (textEditor.getParentComponent()) == nullptr)
    {
        if (textEditor.isEnabled())
        {
            if (textEditor.hasKeyboardFocus(true) && !textEditor.isReadOnly())
            {
                g.setColour(textEditor.findColour(TextEditor::focusedOutlineColourId));
                g.drawRoundedRectangle(lineThickness / 2, lineThickness / 2, static_cast<float>(width) - lineThickness, static_cast<float>(height) - lineThickness, cornerSize, lineThickness);
            }
            else
            {
                g.setColour(textEditor.findColour(TextEditor::outlineColourId));
                g.drawRoundedRectangle(lineThickness / 2, lineThickness / 2, static_cast<float> (width) - lineThickness, static_cast<float>(height) - lineThickness, cornerSize, lineThickness);
            }
        }
    }
}

void RegistrationWindowTextEditorLnF::fillTextEditorBackground(Graphics& g, int width, int height, TextEditor& textEditor)
{
    auto textEditorWidth = textEditor.getWidth();
    auto cornerSize = 0.0273972602739726f * textEditorWidth;

    if (dynamic_cast<AlertWindow*> (textEditor.getParentComponent()) != nullptr)
    {
        g.setColour(textEditor.findColour(TextEditor::backgroundColourId));
        g.fillRoundedRectangle(0, 0, static_cast<float>(width), static_cast<float>(height), cornerSize);

        g.setColour(textEditor.findColour(TextEditor::outlineColourId));
        g.drawHorizontalLine(height - 1, 0.0f, static_cast<float> (width));
    }
    else
    {
        g.setColour(textEditor.findColour(TextEditor::backgroundColourId));
        g.fillRoundedRectangle(0, 0, static_cast<float>(width), static_cast<float>(height), cornerSize);
    }
}


} // namespace PI
