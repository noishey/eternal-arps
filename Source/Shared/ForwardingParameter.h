/*
  ==============================================================================

    ForwardingParameter.h
    Created: 17 Jun 2022 12:09:38pm
    Author:  Suganthan

  ==============================================================================
*/

#pragma once
#include <juce_core/juce_core.h>
#include <ea_data_structures/ea_data_structures.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <ea_events/ea_events.h>

using namespace juce;
using namespace EA;

/*This is an FC parameter which maps, listens to a hosted synths parameter and updates the value automatically*/
class ForwardingParameter : public AudioProcessorParameter
                          , public AudioProcessorParameter::Listener
{
public:
    explicit ForwardingParameter(const int idx);
    ForwardingParameter() = delete;
    int getParamIndex() const                                       { return index; }
    std::optional<size_t> getFPIndex() const                        { return fpIndex; }
    AudioProcessorParameter* getLinkedParam() const                 { return linkedParam; }
    bool isLinkedParamValid() const                                 { return linkedParam != nullptr; }

    void linkParam(AudioProcessorParameter* paramToLink, std::optional<size_t> newFpIdx);
    void inline unlinkParam()                                       { linkParam(nullptr, std::nullopt); }
    void setFCProcessor(AudioProcessor* procToUse)                  { fcProcessor = procToUse; }
    int getLinkedParamIndex();
    
    // Host will call this if the FC parameter changes due to DAW automation, etc
    void setValue(float newValue) override;
    float getValue() const override;
    String getLinkedParameterName() const;
    float getDefaultValue() const override;
    String getName(int maximumStringLength) const override;
    String getLabel() const override;
    float getValueForText(const String& text) const override;
    String getText(float v, int length) const override              { return { v, length > 0 ? length : 7 }; }

    // Listener of Hosted Synths param
    void parameterValueChanged(int parameterIndex, float newValue) override;
    void parameterGestureChanged(int /*parameterIndex*/, bool gestureIsStarting) override;

    int getNumSteps() const override;
    bool isDiscrete() const override;
    bool isBoolean() const override;
    bool isMetaParameter() const override;
    AudioProcessorParameter::Category getCategory() const override;
    bool isOrientationInverted() const override;

    std::function<void()> refreshGUIComboBox = [] {};

private:

    CriticalSection lock;

    std::atomic<float> value;
    AudioProcessorParameter* linkedParam;
    AudioProcessor* fcProcessor;
    const int index;
    std::optional<size_t> fpIndex; // which forwardingProcessors's forwarding processor index
    bool recursionBlock;
    bool lastGestureIsBegin = false;
};

constexpr static inline int ForwardingParameter_size = 32;
struct ForwardingParameters : public EA::Array<ForwardingParameter*, ForwardingParameter_size>
{
    void uniqueLinkParam(juce::AudioProcessorParameter* newParamToLink, int forwardingParmIdx, std::optional<size_t> newFpIdx)
    {
        // already is linked with desired
        if (get(forwardingParmIdx)->getLinkedParam() == newParamToLink)
            return;

        if (newParamToLink != nullptr)
        {
            // this would make the linking we are going to do as a unique mapping
            for (int i = 0; i < ForwardingParameter_size; ++i)
            {
                // if already linked with any other, unlink them
                if (get(i)->getLinkedParam() == newParamToLink)
                    get(i)->unlinkParam();
            }
        }

        get(forwardingParmIdx)->linkParam(newParamToLink, newFpIdx);
    }

    void unLinkAll()
    {
        for (auto* param : *this)
            param->unlinkParam();
    }

    void enableLearnAll()
    {
        if(learningAtIndex == -1)
            learningAtIndex = 0;

        shouldLearnAll = true;          
    }

    void learnNext()
    {
        learningAtIndex++;

        if (learningAtIndex == 31)
            stopLearn();
    }

    void stopLearn()
    {
        shouldLearnAll = false;
        learningAtIndex = -1;
        skipParameterNumber = -1;
    }

    void learnNextOrStop(int paramNumberToSkip)
    {
        if (isLearningAll())
        {
            learnNext();
            skipParameterNumber = paramNumberToSkip;
        }
        else
            stopLearn();
    }

    bool isLearningAll() { return shouldLearnAll; }

    // Parameter learn section
    std::atomic<int> learningAtIndex = -1;
    std::atomic<int> skipParameterNumber = -1;

private:
    std::atomic<bool> shouldLearnAll = false;
};
