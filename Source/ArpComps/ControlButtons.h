/*
  ==============================================================================

    ControlButtons.h
    Created: 24 Aug 2024 8:29:25am
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../Shared/CommonGUIState.h"

//==============================================================================
/*
*/
class ControlButtons  : public juce::Component
{
public:
    ControlButtons(CommonGUIState& cgsToSet)
        : cgs(cgsToSet)
    {
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto cW = bounds.getWidth();
        auto cH = bounds.getHeight();
        AffineTransform transform;

        g.setColour(Colours::grey);

        float corner = 3.f / figmaHeight * cH;
        float thickness = 1.f / figmaHeight * cH;
        g.drawRoundedRectangle(bounds.reduced(thickness), corner, thickness);

        auto y = 5.f / figmaHeight * cH;
        auto iconBounds = 10.f / figmaHeight * cH;

        if (cgs.state.transportSource == 1)
        {
            auto x = 15.5f / figmaWidth * cW;
            if (!cgs.state.pauseOnMidiNoteOff)
                g.setColour(Colours::white);
            transform = refreshIcon.getTransformToScaleToFit(x, y, iconBounds, iconBounds, true);
            g.fillPath(refreshIcon, transform);
        }
        else if (cgs.state.transportSource == 2)
        {
            g.drawVerticalLine(int(cW / 2.f), 0.f, cH);
            
            auto x = 5.f / figmaWidth * cW;
            if (cgs.state.playheadPlaying)
            {
                //show pause
                transform = pauseIcon.getTransformToScaleToFit(x, y, iconBounds, iconBounds, true);
                g.fillPath(pauseIcon, transform);
            }
            else
            {
                //show play
                transform = playIcon.getTransformToScaleToFit(x, y, iconBounds, iconBounds, true);
                g.fillPath(playIcon, transform);
            }

            x = 26.f / figmaWidth * cW;
            transform = stopIcon.getTransformToScaleToFit(x, y, iconBounds, iconBounds, true);
            g.fillPath(stopIcon, transform);
        }
    }

    void mouseDown(const MouseEvent& m) override
    {
        if (cgs.state.transportSource == 1)
        {
            cgs.state.pauseOnMidiNoteOff = !cgs.state.pauseOnMidiNoteOff;
        }
        else if (cgs.state.transportSource == 2)
        {
            if (m.getMouseDownX() < (getWidth() / 2.f))
            {
                if (cgs.state.playheadPlaying)
                {
                    //Pause
                    cgs.state.playheadPlaying.store(false);
                    cgs.state.playheadPaused.store(true);
                }
                else
                {
                    //Play
                    cgs.state.playheadPlaying.store(true);
                    cgs.state.playheadPaused.store(false);
                }
            }
            else
            {
                //Stop
                cgs.state.playheadPlaying.store(false);
                cgs.state.playheadPaused.store(false);
                cgs.state.playHeadPos.store(0.f);
            }
        }
        repaint();
    }

    constexpr static float figmaWidth = 41.f;
    constexpr static float figmaHeight = 20.f;

private:
    CommonGUIState& cgs;

    Path playIcon = Drawable::parseSVGPath("M21.4086 9.35258C23.5305 10.5065 23.5305 13.4935 21.4086 14.6474L8.59662 21.6145C6.53435 22.736 4 21.2763 4 18.9671L4 5.0329C4 2.72368 6.53435 1.26402 8.59661 2.38548L21.4086 9.35258Z");
    Path pauseIcon = Drawable::parseSVGPath("M5.92 24.096q0 0.832 0.576 1.408t1.44 0.608h4.032q0.832 0 1.44-0.608t0.576-1.408v-16.16q0-0.832-0.576-1.44t-1.44-0.576h-4.032q-0.832 0-1.44 0.576t-0.576 1.44v16.16zM18.016 24.096q0 0.832 0.608 1.408t1.408 0.608h4.032q0.832 0 1.44-0.608t0.576-1.408v-16.16q0-0.832-0.576-1.44t-1.44-0.576h-4.032q-0.832 0-1.408 0.576t-0.608 1.44v16.16z");
    Path stopIcon = Drawable::parseSVGPath("M5.92 24.096q0 0.832 0.576 1.408t1.44 0.608h16.128q0.832 0 1.44-0.608t0.576-1.408v-16.16q0-0.832-0.576-1.44t-1.44-0.576h-16.128q-0.832 0-1.44 0.576t-0.576 1.44v16.16z");
    Path refreshIcon = Drawable::parseSVGPath("M14.9547098,7.98576084 L15.0711,7.99552 C15.6179,8.07328 15.9981,8.57957 15.9204,9.12636 C15.6826,10.7983 14.9218,12.3522 13.747,13.5654 C12.5721,14.7785 11.0435,15.5888 9.37999,15.8801 C7.7165,16.1714 6.00349,15.9288 4.48631,15.187 C3.77335,14.8385 3.12082,14.3881 2.5472,13.8537 L1.70711,14.6938 C1.07714,15.3238 3.55271368e-15,14.8776 3.55271368e-15,13.9867 L3.55271368e-15,9.99998 L3.98673,9.99998 C4.87763,9.99998 5.3238,11.0771 4.69383,11.7071 L3.9626,12.4383 C4.38006,12.8181 4.85153,13.1394 5.36475,13.3903 C6.50264,13.9466 7.78739,14.1285 9.03501,13.9101 C10.2826,13.6916 11.4291,13.0839 12.3102,12.174 C13.1914,11.2641 13.762,10.0988 13.9403,8.84476 C14.0181,8.29798 14.5244,7.91776 15.0711,7.99552 L14.9547098,7.98576084 Z M11.5137,0.812976 C12.2279,1.16215 12.8814,1.61349 13.4558,2.14905 L14.2929,1.31193 C14.9229,0.681961 16,1.12813 16,2.01904 L16,6.00001 L12.019,6.00001 C11.1281,6.00001 10.6819,4.92287 11.3119,4.29291 L12.0404,3.56441 C11.6222,3.18346 11.1497,2.86125 10.6353,2.60973 C9.49736,2.05342 8.21261,1.87146 6.96499,2.08994 C5.71737,2.30841 4.57089,2.91611 3.68976,3.82599 C2.80862,4.73586 2.23802,5.90125 2.05969,7.15524 C1.98193,7.70202 1.47564,8.08224 0.928858,8.00448 C0.382075,7.92672 0.00185585,7.42043 0.0796146,6.87364 C0.31739,5.20166 1.07818,3.64782 2.25303,2.43465 C3.42788,1.22148 4.95652,0.411217 6.62001,0.119916 C8.2835,-0.171384 9.99651,0.0712178 11.5137,0.812976 Z");

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ControlButtons)
};


//==============================================================================
/*
*/
class SplitButton : public juce::Component
{
public:
    SplitButton(CommonGUIState& cgsToSet)
        : cgs(cgsToSet)
    {
    }
    void mouseDown(const MouseEvent&) override
    {
         cgs.state.splitPoint.first = !cgs.state.splitPoint.first;
         repaint();
    }
    void paint(Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(1.f);

        (cgs.state.splitPoint.first)
            ? g.setColour(Colours::black)
            : g.setColour(Colours::grey);
 
        g.drawRoundedRectangle(bounds, 2.f, 1.f);
        g.setFont(PI::Fonts::getRobotoRegular().withHeight(bounds.getHeight() * 0.8f));
        g.drawFittedText("SPLIT", bounds.toNearestInt(), Justification::centred, 1);
    }
private:
    CommonGUIState& cgs;
};
