/*
  ==============================================================================

    OutputFilterKeyboard.h
    Created: 6 Nov 2024 6:02:55pm
    Author:  Ananthakrishnan

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class OutputFilterKeyboard : public juce::Component
{
public:
    OutputFilterKeyboard(CommonGUIState& cgsToUse)
    : cgs(cgsToUse)
    {

    }
    
    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();
        
        auto rescaled = [&](float x, float y, float w, float h)
            {
                Rectangle<float> rect{ x / figmaWidth * cW, y / figmaHeight * cH, w / figmaWidth * cW, h / figmaHeight * cH };
                return rect;
            };

        //BG
        g.setColour(Colour(36, 37, 34));
        g.fillRoundedRectangle(bounds, /*corner*/10.f / figmaWidth * cW);
        
        //Heading Text
        g.setFont(Custom::Fonts::satoshiRegular().withHeight(16.f / figmaWidth * cW));
        g.setColour(Colour(255, 255, 255).withAlpha(0.54f));
        g.drawFittedText("customise scale", rescaled(7.f, 3.f, 83.f, 16.f).toNearestInt(), Justification::centredLeft, 1);
        
        //CLOSE ICON
        g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
        g.fillEllipse(rescaled(143.f, 2.f, 18.f, 18.f));
        
        g.setColour(Colour(243, 82, 82));
        AffineTransform transform = closeIcon.getTransformToScaleToFit(rescaled(147.37f, 6.37f, 9.26f, 9.26f), true);
        g.fillPath(closeIcon, transform);


        auto setNoteColour = [&](int noteNumber)
            {
                if (cgs.fromGUI.mode == 2/*Live*/)
                {
                    int interval = noteNumber - cgs.fromGUI.sQRootLive;
                    if (interval < 0)
                        interval += 12;
                    
                    (cgs.fromGUI.sQIntervalsLive.contains(interval))
                        ? g.setColour(Colour(255, 224, 101).withAlpha(0.6f))
                        : g.setColour(Colour(255, 224, 101).withAlpha(0.1f));
                }
                else
                {
                    int interval = noteNumber - cgs.fromGUI.sQRootSeq;
                    if (interval < 0)
                        interval += 12;

                    (cgs.fromGUI.sQIntervalsSeq.contains(interval))
                        ? g.setColour(Colour(255, 224, 101).withAlpha(0.6f))
                        : g.setColour(Colour(255, 224, 101).withAlpha(0.1f));
                }
            };

        //C
        setNoteColour(0);
        transform = cKey.getTransformToScaleToFit(rescaled(2.f, 23.f, 22.f, 54.f), true);
        g.fillPath(cKey, transform);
        
        //D
        setNoteColour(2);
        transform = whiteKeys.getTransformToScaleToFit(rescaled(25.f, 23.f, 22.f, 54.f), true);
        g.fillPath(whiteKeys, transform);
        
        //E
        setNoteColour(4);
        transform = eKey.getTransformToScaleToFit(rescaled(48.f, 23.f, 22.f, 54.f), true);
        g.fillPath(eKey, transform);
        
        //F
        setNoteColour(5);
        transform = fKey.getTransformToScaleToFit(rescaled(71.f, 23.f, 22.f, 54.f), true);
        g.fillPath(fKey, transform);
        
        //G
        setNoteColour(7);
        transform = whiteKeys.getTransformToScaleToFit(rescaled(94.f, 23.f, 22.f, 54.f), true);
        g.fillPath(whiteKeys, transform);
        
        //A
        setNoteColour(9);
        transform = whiteKeys.getTransformToScaleToFit(rescaled(117.f, 23.f, 22.f, 54.f), true);
        g.fillPath(whiteKeys, transform);
        
        //B
        setNoteColour(11);
        transform = bKey.getTransformToScaleToFit(rescaled(140.f, 23.f, 22.f, 54.f), true);
        g.fillPath(bKey, transform);
        
        //BLACK KEYS
        //C#
        setNoteColour(1);
        transform = blackKeys.getTransformToScaleToFit(rescaled(16.f, 23.f, 17.f, 32.f), true);
        g.fillPath(blackKeys, transform);
        
        float thickness = 1.f / figmaWidth * cW;
        g.setColour(Colour(36, 37, 34));
        g.strokePath(blackKeys, PathStrokeType(thickness), transform);
        
        //D#
        setNoteColour(3);
        transform = blackKeys.getTransformToScaleToFit(rescaled(39.f, 23.f, 17.f, 32.f), true);
        g.fillPath(blackKeys, transform);
        
        g.setColour(Colour(36, 37, 34));
        g.strokePath(blackKeys,PathStrokeType(thickness), transform);
        
        //F#
        setNoteColour(6);
        transform = blackKeys.getTransformToScaleToFit(rescaled(85.f, 23.f, 17.f, 32.f), true);
        g.fillPath(blackKeys, transform);
        
        g.setColour(Colour(36, 37, 34));
        g.strokePath(blackKeys,PathStrokeType(thickness), transform);
        
        //G#
        setNoteColour(8);
        transform = blackKeys.getTransformToScaleToFit(rescaled(108.f, 23.f, 17.f, 32.f), true);
        g.fillPath(blackKeys, transform);
        
        g.setColour(Colour(36, 37, 34));
        g.strokePath(blackKeys,PathStrokeType(thickness), transform);
        
        //A#
        setNoteColour(10);
        transform = blackKeys.getTransformToScaleToFit(rescaled(131.f, 23.f, 17.f, 32.f), true);
        g.fillPath(blackKeys, transform);
        
        g.setColour(Colour(36, 37, 34));
        g.strokePath(blackKeys,PathStrokeType(thickness), transform);
        
        //reset button
        (resetClicked)
            ? g.setColour(Colour(255, 224, 101).withAlpha(0.12f))
            : g.setColour(Colour(255, 255, 255).withAlpha(0.12f));
        
        g.fillEllipse(rescaled(121.f, 2.f, 18.f, 18.f));
        transform = resetIcon.getTransformToScaleToFit(rescaled(125.f, 6.f, 10.f, 10.f), true);
        g.fillPath(resetIcon, transform);
        
        if(isHover)
            g.setColour(Colour(255, 224, 101).withAlpha(0.6f));
        else if(resetClicked)
            g.setColour(Colour(255, 224, 101));
        else
            g.setColour(Colour(255, 255, 255));
        
        g.strokePath(resetIcon,PathStrokeType(thickness), transform);
    }
    
    void mouseDown(const MouseEvent& m) override
    {
        auto cW = getLocalBounds().toFloat().getWidth();
        auto cH = getLocalBounds().toFloat().getHeight();

        auto rescaled = [&](Rectangle<float> area)
        {
            return Rectangle<float>{
                area.getX() / figmaWidth * cW,
                area.getY() / figmaHeight * cH,
                area.getWidth() / figmaWidth * cW,
                area.getHeight() / figmaHeight * cH
            };
        };
        auto mousePos = m.position.toFloat();

        
        //close button
        if (rescaled({ 143.f, 2.f, 18.f, 18.f }).contains(mousePos))
        {
            cgs.isFilterKeyboardVisible = false;
            return;
        }

        auto& intervals = (cgs.fromGUI.mode == 2)
            ? cgs.fromGUI.sQIntervalsLive
            : cgs.fromGUI.sQIntervalsSeq;

        auto isKeyClicked = [&](int number)
            {
                AffineTransform transform;
                switch (number)
                {
                case 0://c
                    transform = cKey.getTransformToScaleToFit(rescaled({ 2.f, 23.f, 22.f, 54.f }), true);
                    cKey.applyTransform(transform);
                    return cKey.contains(mousePos);

                case 1://c#
                    transform = blackKeys.getTransformToScaleToFit(rescaled({ 16.f, 23.f, 17.f, 32.f }), true);
                    blackKeys.applyTransform(transform);
                    return blackKeys.contains(mousePos);

                case 2://d
                    transform = whiteKeys.getTransformToScaleToFit(rescaled({ 25.f, 23.f, 22.f, 54.f }), true);
                    whiteKeys.applyTransform(transform);
                    return whiteKeys.contains(mousePos);

                case 3://d#
                    transform = blackKeys.getTransformToScaleToFit(rescaled({ 39.f, 23.f, 17.f, 32.f }), true);
                    blackKeys.applyTransform(transform);
                    return blackKeys.contains(mousePos);

                case 4://e
                    transform = eKey.getTransformToScaleToFit(rescaled({ 48.f, 23.f, 22.f, 54.f }), true);
                    eKey.applyTransform(transform);
                    return eKey.contains(mousePos);

                case 5://f
                    transform = fKey.getTransformToScaleToFit(rescaled({ 71.f, 23.f, 22.f, 54.f }), true);
                    fKey.applyTransform(transform);
                    return fKey.contains(mousePos);

                case 6://f#
                    transform = blackKeys.getTransformToScaleToFit(rescaled({ 85.f, 23.f, 17.f, 32.f }), true);
                    blackKeys.applyTransform(transform);
                    return blackKeys.contains(mousePos);

                case 7://g
                    transform = whiteKeys.getTransformToScaleToFit(rescaled({ 94.f, 23.f, 22.f, 54.f }), true);
                    whiteKeys.applyTransform(transform);
                    return whiteKeys.contains(mousePos);

                case 8://g#
                    transform = blackKeys.getTransformToScaleToFit(rescaled({ 108.f, 23.f, 17.f, 32.f }), true);
                    blackKeys.applyTransform(transform);
                    return blackKeys.contains(mousePos);
                case 9://a
                    transform = whiteKeys.getTransformToScaleToFit(rescaled({ 117.f, 23.f, 22.f, 54.f }), true);
                    whiteKeys.applyTransform(transform);
                    return whiteKeys.contains(mousePos);

                case 10://A#
                    transform = blackKeys.getTransformToScaleToFit(rescaled({ 131.f, 23.f, 17.f, 32.f }), true);
                    blackKeys.applyTransform(transform);
                    return blackKeys.contains(mousePos);

                case 11://B
                    transform = bKey.getTransformToScaleToFit(rescaled({ 140.f, 23.f, 22.f, 54.f }), true);
                    bKey.applyTransform(transform);
                    return bKey.contains(mousePos);
                }
                return false;
            };
        
        auto getOffsetInterval = [&](int pos) 
            {
                int interval = pos - cgs.fromGUI.sQRootLive;
                if (interval < 0) 
                    interval += 12;

                return interval;
            };

        for (int i = 0; i < 12; i++)
        {
            if (isKeyClicked(i))
            {
                auto offsetInterval = getOffsetInterval(i);
                if (intervals.contains(offsetInterval))
                    intervals.removeFirstMatch(offsetInterval);
                else
                    intervals.push_back(offsetInterval);

                cgs.updateSqOutputMenuGUI++;
                cgs.pushFromGUItoProcessor();
                cgs.updateHistory++;
                repaint();
                return;
            }
        }

        if (rescaled({ 121.f, 2.f, 18.f, 18.f }).contains(mousePos)) //reset button
        {
            //Chromatic
            if (cgs.fromGUI.mode == 2)
            {
                cgs.fromGUI.sQIntervalsLive = cgs.sQIntervalSets[0];
                cgs.fromGUI.sQRootLive = 0;
            }
            else
            {
                cgs.fromGUI.sQIntervalsSeq = cgs.sQIntervalSets[0];
                cgs.fromGUI.sQRootSeq = 0;
            }

            resetClicked = true;
            cgs.updateSqOutputMenuGUI++;
            cgs.pushFromGUItoProcessor();
            cgs.updateHistory++;
            repaint();
        }
    }
    
    void mouseUp(const MouseEvent& m) override
    {
        auto cW = getLocalBounds().toFloat().getWidth();
        auto cH = getLocalBounds().toFloat().getHeight();
        float x = 121.f / figmaWidth * cW;
        float y = 2.f / figmaHeight * cH;
        float w = 18.f / figmaWidth * cW;
        float h = 18.f / figmaHeight * cH;
        
        if(m.x > x && m.x < x + w && m.y > y && m.y < y + h)
        {
            resetClicked = false;
            repaint();
        }
    }
    
    void mouseEnter(const MouseEvent& m) override
    {
        auto cW = getLocalBounds().toFloat().getWidth();
        auto cH = getLocalBounds().toFloat().getHeight();
        float x = 121.f / figmaWidth * cW;
        float y = 2.f / figmaHeight * cH;
        float w = 18.f / figmaWidth * cW;
        float h = 18.f / figmaHeight * cH;
        
        if(m.x > x && m.x < (x + w) && m.y > y && m.y < (y + h))
        {
            isHover = true;
            repaint();
        }
    }

    void mouseExit(const MouseEvent& m) override
    {
        auto cW = getLocalBounds().toFloat().getWidth();
        auto cH = getLocalBounds().toFloat().getHeight();
        float x = 121.f / figmaWidth * cW;
        float y = 2.f / figmaHeight * cH;
        float w = 18.f / figmaWidth * cW;
        float h = 18.f / figmaHeight * cH;
        
        if(m.x > x && m.x < (x + w) && m.y > y && m.y < (y + h))
        {
            isHover = false;
            repaint();
        }
    }
    
    constexpr static float figmaWidth = 164.f;
    constexpr static float figmaHeight = 79.f;
private:
    CommonGUIState& cgs;
    
    bool isHover, resetClicked = false;
    
    Path cKey = Drawable::parseSVGPath(EASY_OBFUS("M0 0.999999C0 0.447715 0.447715 0 1 0H14V28C14 30.2091 15.7909 32 18 32H22V54H7C3.13401 54 0 50.866 0 47V0.999999Z"));
    Path whiteKeys = Drawable::parseSVGPath(EASY_OBFUS("M8 0H14V29C14 30.6569 15.3431 32 17 32H22V54H0V32H5C6.65685 32 8 30.6569 8 29V0Z"));
    Path blackKeys = Drawable::parseSVGPath(EASY_OBFUS("M0 0H17V29C17 30.6569 15.6569 32 14 32H3C1.34315 32 0 30.6569 0 29V0Z"));
    Path eKey = Drawable::parseSVGPath(EASY_OBFUS("M5 32C6.65685 32 8 30.6569 8 29V0H11H22V54H0V32H5Z"));
    Path fKey = Drawable::parseSVGPath(EASY_OBFUS("M0 0H14V28C14 30.2091 15.7909 32 18 32H22V54H0V0Z"));
    Path bKey = Drawable::parseSVGPath(EASY_OBFUS("M5 32C6.65685 32 8 30.6569 8 29V0H21C21.5523 0 22 0.447715 22 1V47C22 50.866 18.866 54 15 54H0V32H5Z"));
    
    Path closeIcon = Drawable::parseSVGPath(EASY_OBFUS("M5.96554 4.99967L9.62873 8.66285V9.62824H8.66334L5.00015 5.96505L1.33697 9.62824H0.371582V8.66285L4.03477 4.99967L0.371582 1.33648V0.371094H1.33697L5.00015 4.03428L8.66334 0.371094H9.62873V1.33648L5.96554 4.99967Z"));
    
    Path resetIcon = Drawable::parseSVGPath(EASY_OBFUS("M2.04471 3.70927C2.60055 2.74997 3.48608 2.02535 4.53642 1.67036C5.58675 1.31536 6.73031 1.35418 7.75415 1.77958C8.778 2.20498 9.61236 2.98797 10.1019 3.98276C10.5914 4.97755 10.7027 6.11634 10.4151 7.18708C10.1274 8.25783 9.46046 9.18755 8.53836 9.80314C7.61625 10.4187 6.50185 10.6782 5.40266 10.5333C4.30346 10.3884 3.29439 9.84899 2.56332 9.01546C1.83226 8.18193 1.42903 7.11112 1.42871 6.00242 M4.28571 3.71736H2V1.43164"));
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OutputFilterKeyboard)
};
