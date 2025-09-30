/*
  ==============================================================================

    Sampler.h
    Created: 18 Sep 2024 3:39:37pm
    Author:  Pitch Innovations

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

class Sampler : public PI::dsp::Sampler
{
public:
//==============================================================================
    class LoadFileThread : public Thread
    {
    public:
        LoadFileThread(Sampler& samplerToUse, EA::Vector<File> fileVecToLoad, EA::Vector<int> rootNoteVecToUse, EA::Vector<int> lowerVecToUse, EA::Vector<int> upperVecToUse, EA::Vector<Range<int>> velocityRangeVecToUse)
            : Thread("LoadFileThread")
            , sampler(samplerToUse)
            , fileVec(fileVecToLoad)
            , rootNoteVec(rootNoteVecToUse)
            , lowerVec(lowerVecToUse)
            , upperVec(upperVecToUse)
            , velocityRangeVec(velocityRangeVecToUse)
        {}
        
        void run() override
        {
            for (int i = 0; i < fileVec.size(); i++)
            {
                if (stop)
                {
                    stop.store(false);
                    break;
                }
                sampler.loadFile(fileVec[i], rootNoteVec[i], lowerVec[i], upperVec[i], velocityRangeVec[i]);
            }
        }
        
        Sampler& sampler;
        EA::Vector<File> fileVec;
        EA::Vector<int> rootNoteVec, lowerVec, upperVec;
        EA::Vector<Range<int>> velocityRangeVec;
        std::atomic<bool> stop = false;
    };
//==============================================================================
    
    Sampler() : newThread(nullptr) {}
    
    ~Sampler() override
    {
        if (newThread != nullptr)
        {
            newThread->stop.store(true);
            newThread->stopThread(1000);
            delete newThread;
            newThread = nullptr;
        }
    }
    
    void loadMultiKit(File chosenPreset) override
    {
        if (preset.isEmpty()) return;
        
        getSamplePlayer()->clearSounds();
        rootNoteVec.clear(); rangeStartVec.clear(); rangeEndVec.clear(); velocityRangeVec.clear(); sampleVec.clear();
        
        auto samplesFolder = EA::Files::getAppsSharedDocumentsDir() / EASY_OBFUS("Factory") / EASY_OBFUS("Sounds") / (preset + " Samples");
        
        if (auto soundFiles = XmlDocument::parse(chosenPreset))
        {
            for (auto* e : soundFiles->getChildIterator())
            {
                rootNoteVec.push_back(e->getIntAttribute("rootNote"));
                rangeStartVec.push_back(e->getIntAttribute("rangeStart"));
                rangeEndVec.push_back(e->getIntAttribute("rangeEnd"));
                auto sample = e->getStringAttribute("sample");
                velocityRangeVec.push_back(getRange(sample));
                sampleVec.push_back(samplesFolder.getChildFile(sample));
            }
        }
        
        if (newThread == nullptr)
        {
            newThread = new LoadFileThread(*this, sampleVec, rootNoteVec, rangeStartVec, rangeEndVec, velocityRangeVec);
            newThread->startThread(LoadFileThread::Priority::normal);
        }
        else
        {
            newThread->stop.store(true);
            newThread->stopThread(1000);
            delete newThread;
            newThread = nullptr;
            newThread = new LoadFileThread(*this, sampleVec, rootNoteVec, rangeStartVec, rangeEndVec, velocityRangeVec);
            newThread->startThread(LoadFileThread::Priority::normal);
        }
    }
    
    Range<int> getRange(String val)
    {
        Range<int> range;
        
        if (preset.containsIgnoreCase("PizzCello"))
        {
            if (val.contains("B.wav")) range = {105, 128};
            else range = {1, 104};
        }
        else if (preset.containsIgnoreCase("Santoor"))
        {
            if (val.contains("L1")) range = {1, 79};
            else if (val.contains("L2")) range = {80, 109};
            else if (val.contains("L3")) range = {110, 128};
        }
        else if (preset.containsIgnoreCase("Guzheng"))
        {
            if (val.contains("L1")) range = {1, 64};
            else if (val.contains("L2")) range = {65, 95};
            else if (val.contains("L3")) range = {96, 128};
        }
        else if (preset.containsIgnoreCase("Kalimba"))
        {
            if (val.contains("L1")) range = {1, 89};
            else if (val.contains("L2")) range = {90, 117};
            else if (val.contains("L3")) range = {118, 128};
        }
        else if (preset.containsIgnoreCase("ConcertHarp"))
        {
            if (val.contains("L1")) range = {1, 77};
            else if (val.contains("L2")) range = {78, 108};
            else if (val.contains("L3")) range = {109, 128};
        }
        else if (preset.containsIgnoreCase("Marimba"))
        {
            if (val.contains("L1")) range = {1, 62};
            else if (val.contains("L2")) range = {63, 86};
            else if (val.contains("LX")) range = {1, 86};
            else if (val.contains("L3")) range = {87, 111};
            else if (val.contains("L4")) range = {112, 128};
        }
        else if (preset.containsIgnoreCase("HandPan"))
        {
            if (val.contains("L1")) range = {1, 62};
            else if (val.contains("L2")) range = {63, 86};
            else if (val.contains("L3")) range = {87, 111};
            else if (val.contains("L4")) range = {112, 128};
        }
        else if (preset.containsIgnoreCase("SynthPluck"))
        {
            if (val.contains("L1")) range = {1, 42};
            else if (val.contains("L2")) range = {43, 85};
            else if (val.contains("L3")) range = {86, 128};
        }
        else range = {1, 128};
        
        return range;
    }
    
    void setDefaultParams() override
    {
        if (!usingCustomADSRPG)
        {
            attack = PIDefaults::attackDefault;
            decay = PIDefaults::decayDefault;
            sustain = PIDefaults::sustainDefault;
            release = PIDefaults::releaseDefault;
            
            if (preset.containsIgnoreCase("PizzCello"))
            {
                decay = 0.f;
                release = 0.41f;
            }
            else if (preset.containsIgnoreCase("Santoor"))
            {
                release = 1.6f;
            }
            else if (preset.containsIgnoreCase("Guzheng"))
            {
                decay = 2.f;
                sustain = 0.f;
                release = 0.44f;
            }
            else if (preset.containsIgnoreCase("Celesta"))
            {
                decay = 1.2f;
                sustain = 0.5f;
                release = 0.73f;
            }
            else if (preset.containsIgnoreCase("MuteHarp"))
            {
                decay = 0.0032f;
                sustain = 1.f;
                release = 0.22f;
            }
            else if (preset.containsIgnoreCase("Kalimba"))
            {
                decay = 0.51f;
                release = 0.25f;
            }
            else if (preset.containsIgnoreCase("ConcertHarp"))
            {
                decay = 0.0032f;
                sustain = 0.82f;
                release = 1.08f;
            }
            else if (preset.containsIgnoreCase("HandPan"))
            {
                decay = 0.67f;
                sustain = 0.78f;
                release = 1.05f;
            }
            else if (preset.containsIgnoreCase("Marimba"))
            {
                decay = 0.0015f;
                sustain = 1.f;
                release = 0.73f;
            }
            else if (preset.containsIgnoreCase("Baraphone"))
            {
                decay = 2.f;
                sustain = 0.f;
                release = 0.44f;
            }
            else if (preset.containsIgnoreCase("MusicBox"))
            {
                decay = 2.f;
                sustain = 0.f;
                release = 1.42f;
            }
            else if (preset.containsIgnoreCase("PanFlute"))
            {
                decay = 0.0015f;
                sustain = 1.f;
                release = 0.0058f;
            }
            else if (preset.containsIgnoreCase("BassSynth"))
            {
                release = 0.2f;
            }
            else if (preset.containsIgnoreCase("SynthPluck"))
            {
                decay = 0.f;
                release = 0.01f;
            }
        }
            
        if (preset.containsIgnoreCase("HandPan")) setVolume(6.f);
        else if (preset.containsIgnoreCase("PizzCello")) setVolume(-4.f);
        else if (preset.containsIgnoreCase("MuteHarp")) setVolume(-2.f);
        else if (preset.containsIgnoreCase("Kalimba")) setVolume(5.f);
        else if (preset.containsIgnoreCase("Marimba")) setVolume(-1.5f);
        else if (preset.containsIgnoreCase("MusicBox")) setVolume(-7.f);
        else setVolume(PIDefaults::volumeDefault);
        
        PI::dsp::Sampler::setDefaultParams();
    }
    
    LoadFileThread* newThread;
    EA::Vector<File> sampleVec;
    EA::Vector<int> rootNoteVec, rangeStartVec, rangeEndVec;
    EA::Vector<Range<int>> velocityRangeVec;
};
