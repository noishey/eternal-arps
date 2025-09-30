/*
  ==============================================================================

    XYPad.h
    Created: 3 Sep 2024 2:57:32pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "../Shared/CommonGUIState.h"
#include "../UserManagement/Security/FileManager.h"

class XYPad : public juce::Component
{
public:
    XYPad(CommonGUIState& cgsToUse)
        : cgs(cgsToUse)
    {
        setWantsKeyboardFocus(true);
        PI::callAsyncIfCompExists(this, [&] {setMousePos(); });
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto padX = 10.f / figmaWidth * cW;
        auto padY = 10.f / figmaHeight * cH;
        auto padW = cW - (2 * padX);
        auto padH = cH - (2 * padY);
        Rectangle<float>padBounds = { padX,padY,padW,padH };

        auto thickness = 1.5f / figmaHeight * cH;
        //bg
        g.fillAll(Colours::lightgrey);
        //outline
        g.setColour(Colours::black.withAlpha(0.5f));
        g.drawRect(padBounds, thickness);

        auto w = 11.f / figmaWidth * cW;
        auto h = 8.f / figmaHeight * cH;

        //Number Labels(of Q.Offset)
        g.setFont(PI::Fonts::getRobotoMedium().withHeight(h - thickness));
        for (auto qOff : qOffsetSets)
        {
            g.setColour(Colours::black.withAlpha(0.3f));

            auto xOffset = padX + (padW / qOff);
            g.drawLine(xOffset, padY, xOffset, padY + padH);
            g.drawLine(cW - xOffset, padY, cW - xOffset, padY + padH);

            if (qOff > 10)
                if (qOff != 16 && qOff != 48 && qOff != 1024)
                    continue;

            g.setColour(Colours::black);
            g.drawFittedText(String(qOff), int(cW - xOffset - (3.f / figmaWidth * cW)), 0, int(w), int(h), Justification::centredLeft, 1);
        }

        w = 10.f / figmaWidth * cW;
        h = 10.f / figmaHeight * cH;
        auto radius = h / 2.f;
        
        //Current Position (circle)
        if (cgs.xyPadMode == 0 /*WRITE MODE*/)
        {
            float paramX = 0.f, paramY = 0.f;

            if (cgs.selXParamsIdx == 0/*F.Off*/)
                paramX = cgs.state.params.fOffset;
            else if (cgs.selXParamsIdx == 1/*E.Off*/)
                paramX = cgs.state.params.evenOffset;
            else if (cgs.selXParamsIdx == 2/*Global.Off*/)
                paramX = cgs.state.params.globalOffset;

            if (cgs.selYParamsIdx == 0/*F.Off*/)
                paramY = cgs.state.params.fOffset;
            else if (cgs.selYParamsIdx == 1/*E.Off*/)
                paramY = cgs.state.params.evenOffset;
            else if (cgs.selYParamsIdx == 2/*Global.Off*/)
                paramY = cgs.state.params.globalOffset;

            auto x = padX + (paramX * padW);
            g.setColour(Colours::black);
            auto y = padY + padH - (paramY * padH);
            g.drawRoundedRectangle(x - radius, y - radius, w, h, radius, thickness);
        }

        auto drawEllipse = [&](ArpPreset preset) {

            auto offsets = (cgs.selectedPreset.uniqueId == preset.uniqueId)
                ? Vector{ cgs.selectedPreset.fOffset, cgs.selectedPreset.evenOffset, cgs.selectedPreset.globalOffset }
                : Vector{ preset.fOffset, preset.evenOffset, preset.globalOffset };

            auto xFactor = offsets[cgs.selXParamsIdx].getFloatValue();
            auto yFactor = offsets[cgs.selYParamsIdx].getFloatValue();

            auto x = padX + (xFactor * padW) - radius;
            auto y = padY + padH - (yFactor * padH) - radius;

            if (cgs.xyPadMode == 0)
            {
                g.setColour(cgs.xyPadColors[preset.groupId - 1].withAlpha(0.4f));
                g.fillEllipse(x, y, w, h);
            }
            else
            {
                if (cgs.selectedPreset.uniqueId == preset.uniqueId)
                {
                    g.setColour(cgs.xyPadColors[cgs.selectedPreset.groupId - 1]);
                    g.fillRect(x, y, w, h);
                    g.setColour(Colours::black);
                    g.drawRect(x, y, w, h, 1.f);
                }
                else
                {
                    float alpha = (highlightedPreset.uniqueId == preset.uniqueId) ? 1.f : 0.6f;
                    g.setColour(cgs.xyPadColors[preset.groupId - 1].withAlpha(alpha));
                    g.fillEllipse(x, y, w, h);
                }
            }
            };

        for (int i = 0; i < cgs.arpPresets.size(); i++)
            for (int j = 0; j < cgs.arpPresets[i].size(); j++)
            {
                auto& preset = cgs.arpPresets[i][j];
                if (cgs.xyPadMenuItemNames[cgs.selXParamsIdx].equalsIgnoreCase(preset.xName))
                    if (cgs.xyPadMenuItemNames[cgs.selYParamsIdx].equalsIgnoreCase(preset.yName))
                        if (cgs.clrBtnState[preset.groupId - 1])
                            drawEllipse(preset);
            }
    }

    void mouseWheelMove(const MouseEvent& me, const MouseWheelDetails& wheel) override
    {
        if (wheel.isInertial)
            return;

        if (cgs.xyPadMode == 0)
        {
            auto bounds = getLocalBounds().toFloat();
            auto cW = bounds.getWidth();
            auto cH = bounds.getHeight();

            auto padX = 10.f / figmaWidth * cW;
            auto padY = 10.f / figmaHeight * cH;
            auto padH = cH - (2 * padY);

            float delta = (me.mods.isCommandDown()) ? 10.f : 1.f;
            float newY = mousePos.y;
            if (wheel.deltaY > 0/*scrolls up*/)
                newY -= delta;
            else
                newY += delta;

            if (newY < padY)
                newY = padY;
            else if (newY > (padY + padH))
                newY = padY + padH;

            mousePos.y = newY;
            setValueForMousePos();
        }
    }
    void mouseDown(const MouseEvent& me) override
    {
        auto xPos = me.getMouseDownX();
        auto yPos = me.getMouseDownY();

        if (cgs.xyPadMode == 0)
        {
            mousePos = { (float)xPos, (float)yPos };
            setValueForMousePos();
        }
        else
        {
            cgs.selectedPreset = highlightedPreset;
            
            if (cgs.selectedPreset.uniqueId > 0) 
            {
                loadPresetToPlugin(cgs.selectedPreset);
                cgs.selRing = -1;
            }

            getParentComponent()->repaint();
        }
    }

    void mouseDrag(const MouseEvent& me) override
    {
        auto xPos = me.getPosition().x;
        auto yPos = me.getPosition().y;

        if (cgs.xyPadMode == 0)
        {
            mousePos = { (float)xPos, (float)yPos };
            setValueForMousePos();
        }
    }

    void mouseMove(const MouseEvent& me) override
    {
        if (cgs.xyPadMode == 1)
        {
            auto bounds = getLocalBounds().toFloat();
            auto cW = bounds.getWidth();
            auto cH = bounds.getHeight();

            auto padX = 10.f / figmaWidth * cW;
            auto padY = 10.f / figmaHeight * cH;
            auto padW = cW - (2 * padX);
            auto padH = cH - (2 * padY);
            Rectangle<float>padBounds = { padX,padY,padW,padH };

            auto mouseXPos = me.getPosition().x;
            auto mouseYPos = me.getPosition().y;

            auto h = 10.f / figmaHeight * cH;

            auto radius = h / 2.f;

            highlightedPreset.uniqueId = -1;

            for (int i = 0; i < cgs.arpPresets.size(); i++)
                for (int j = 0; j < cgs.arpPresets[i].size(); j++)
                {
                    auto& preset = cgs.arpPresets[i][j];
                    if (!cgs.xyPadMenuItemNames[cgs.selXParamsIdx].equalsIgnoreCase(preset.xName))
                        continue;

                    if (!cgs.xyPadMenuItemNames[cgs.selYParamsIdx].equalsIgnoreCase(preset.yName))
                        continue;

                    if (!cgs.clrBtnState[preset.groupId - 1])
                        continue;

                    float xVal = 0.f, yVal = 0.f;

                    if (preset.xName.equalsIgnoreCase("fOffset"))
                        xVal = preset.fOffset.getFloatValue();
                    else if (preset.xName.equalsIgnoreCase("evenOffset"))
                        xVal = preset.evenOffset.getFloatValue();
                    else if (preset.xName.equalsIgnoreCase("globalOffset"))
                        xVal = preset.globalOffset.getFloatValue();

                    if (preset.yName.equalsIgnoreCase("fOffset"))
                        yVal = preset.fOffset.getFloatValue();
                    else if (preset.yName.equalsIgnoreCase("evenOffset"))
                        yVal = preset.evenOffset.getFloatValue();
                    else if (preset.yName.equalsIgnoreCase("globalOffset"))
                        yVal = preset.globalOffset.getFloatValue();

                    auto presetXPos = padX + (xVal * padW);
                    auto presetYPos = padY + (padH - (yVal * padH));

                    if (((presetXPos - radius) < mouseXPos) && (mouseXPos < (presetXPos + radius)))
                        if (((presetYPos - radius) < mouseYPos) && (mouseYPos < (presetYPos + radius)))
                        {
                            highlightedPreset = preset;
                            repaint();
                            return;
                        }
                }
            repaint();
        }
    }

    void setValueForMousePos()
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto padX = 10.f / figmaWidth * cW;
        auto padY = 10.f / figmaHeight * cH;
        auto padW = cW - (2 * padX);
        auto padH = cH - (2 * padY);
        Rectangle<float>padBounds = { padX,padY,padW,padH };

        auto guiXValue = State::round_to<double>((mousePos.x - padX) / padW, 0.001);
        auto guiYValue = State::round_to<double>((padH - (mousePos.y - padY)) / (float)padH, 0.001);

        // X
        if (cgs.selXParamsIdx == 0/*F.Off*/)
        {
            cgs.state.params.fOffset->beginChangeGesture();
            cgs.state.params.fOffset.set(guiXValue);
            cgs.state.params.fOffset->endChangeGesture();
        }
        else if (cgs.selXParamsIdx == 1/*E.Off*/)
        {
            cgs.state.params.evenOffset->beginChangeGesture();
            cgs.state.params.evenOffset.set(guiXValue);
            cgs.state.params.evenOffset->endChangeGesture();
        }
        else if (cgs.selXParamsIdx == 2/*Global.Off*/)
        {
            cgs.state.params.globalOffset->beginChangeGesture();
            cgs.state.params.globalOffset.set(guiXValue);
            cgs.state.params.globalOffset->endChangeGesture();
        }

        // Y 
        if (cgs.selYParamsIdx == 0/*F.Off*/)
        {
            cgs.state.params.fOffset->beginChangeGesture();
            cgs.state.params.fOffset.set(guiYValue);
            cgs.state.params.fOffset->endChangeGesture();
        }
        else if (cgs.selYParamsIdx == 1/*E.Off*/)
        {
            cgs.state.params.evenOffset->beginChangeGesture();
            cgs.state.params.evenOffset.set(guiYValue);
            cgs.state.params.evenOffset->endChangeGesture();
        }
        else if (cgs.selYParamsIdx == 2/*Global.Off*/)
        {
            cgs.state.params.globalOffset->beginChangeGesture();
            cgs.state.params.globalOffset.set(guiYValue);
            cgs.state.params.globalOffset->endChangeGesture();
        }

        cgs.selectedPreset.uniqueId = highlightedPreset.uniqueId = -1;
        getParentComponent()->repaint();
    }

    void setMousePos()
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto padX = 10.f / figmaWidth * cW;
        auto padY = 10.f / figmaHeight * cH;
        auto padW = cW - (2 * padX);
        auto padH = cH - (2 * padY);

        float xVal = 0.f, yVal = 0.f;
        if (cgs.selXParamsIdx == 0/*F.Off*/)
            xVal = cgs.state.params.fOffset;
        else if (cgs.selXParamsIdx == 1/*E.Off*/)
            xVal = cgs.state.params.evenOffset;
        else if (cgs.selXParamsIdx == 2/*Global.Off*/)
            xVal = cgs.state.params.globalOffset;

        if (cgs.selYParamsIdx == 0/*F.Off*/)
            yVal = cgs.state.params.fOffset;
        else if (cgs.selYParamsIdx == 1/*E.Off*/)
            yVal = cgs.state.params.evenOffset;
        else if (cgs.selYParamsIdx == 2/*Global.Off*/)
            yVal = cgs.state.params.globalOffset;

        mousePos = { padX + (xVal * padW), padY + (padH - (yVal * padH)) };
    }

    void loadPresetToPlugin(ArpPreset presetToLoad)
    {
        if (presetToLoad.uniqueId <= 0)
            return;

        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();

        auto padX = 10.f / figmaWidth * cW;
        auto padY = 10.f / figmaHeight * cH;
        auto padW = cW - (2 * padX);
        auto padH = cH - (2 * padY);

        float xVal = 0.f, yVal = 0.f;

        if (presetToLoad.xName.equalsIgnoreCase("fOffset"))
            xVal = presetToLoad.fOffset.getFloatValue();
        else if (presetToLoad.xName.equalsIgnoreCase("evenOffset"))
            xVal = presetToLoad.evenOffset.getFloatValue();
        else if (presetToLoad.xName.equalsIgnoreCase("globalOffset"))
            xVal = presetToLoad.globalOffset.getFloatValue();

        if (presetToLoad.yName.equalsIgnoreCase("fOffset"))
            yVal = presetToLoad.fOffset.getFloatValue();
        else if (presetToLoad.yName.equalsIgnoreCase("evenOffset"))
            yVal = presetToLoad.evenOffset.getFloatValue();
        else if (presetToLoad.yName.equalsIgnoreCase("globalOffset"))
            yVal = presetToLoad.globalOffset.getFloatValue();

        mousePos = { padX + (xVal * padW), padY + (padH - (yVal * padH)) };

        cgs.updateGUIFromPreset(presetToLoad);
    }

    constexpr static float figmaWidth = 500.f;
    constexpr static float figmaHeight = 500.f;
private:
    CommonGUIState& cgs;
    Point<float>mousePos;
    ArpPreset highlightedPreset;
    
    Vector<int>qOffsetSets{ 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,24,32,48,64,128,256,512,1024 };
};
