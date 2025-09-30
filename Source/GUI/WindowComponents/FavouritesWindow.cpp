/*
  ==============================================================================

    FavouritesWindow.cpp
    Created: 8 Oct 2024 4:16:56pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#include <JuceHeader.h>
#include "FavouritesWindow.h"

//==============================================================================
FavouritesWindow::FavouritesWindow(CommonGUIState& cgsToUse, PluginPresetSelComp& ppscToUse)
    : cgs(cgsToUse)
    , pluginPresetSelComp(ppscToUse)
    , presetMaker(cgs)
    , favTab(cgs)
    , visualizer(cgs)

#if !JucePlugin_IsMidiEffect
    , soundLock(cgs)
#endif
{
    EA::GUI::Utils::addAndMakeVisible(this
        , pluginPresetSelComp
        , presetMaker
        , favTab
        , visualizer
#if !JucePlugin_IsMidiEffect
        , soundLock
#endif
    );

    pluginPresetSelComp.toFront(false);
}

void FavouritesWindow::resized()
{
    using namespace EA::GUI::Scaling;

    figmaAutoScale(this, visualizer, 315.f, 0.f, 673.f, 579.f);
    figmaAutoScale(this, pluginPresetSelComp, 514.f, 18.f, 275.f, 36.f);
    figmaAutoScale(this, presetMaker, 11.f, 12.f, 292.f, 160.f);
    figmaAutoScale(this, favTab, 11.f, 190.f, 292.f, 358.f);
    
#if !JucePlugin_IsMidiEffect
    figmaAutoScale(this, soundLock, 810.f, 30.f, 120.f, 50.f);
#endif
}
