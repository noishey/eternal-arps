/*
  ==============================================================================

    ForwardingParameter.cpp
    Created: 17 Jun 2022 12:09:38pm
    Author:  Suganthan

  ==============================================================================
*/

#include "ForwardingParameter.h"

ForwardingParameter::ForwardingParameter(const int idx)
    : AudioProcessorParameter(1)
    , value(0.f)
    , linkedParam(nullptr)
    , fcProcessor(nullptr)
    , index(idx)
    , recursionBlock(false)
{
}

void ForwardingParameter::parameterValueChanged(int /*parameterIndex*/, float /*newValue*/)
{
    if (recursionBlock)
        return;

    recursionBlock = true;

    if(isLinkedParamValid())
        setValueNotifyingHost(linkedParam->getValue());

    recursionBlock = false;
}

void ForwardingParameter::parameterGestureChanged(int /*parameterIndex*/, bool gestureIsStarting)
{
    if (gestureIsStarting)
    {
        if (!lastGestureIsBegin)
        {
            beginChangeGesture();
            lastGestureIsBegin = true;
        }
    }
    else
    {
        if (lastGestureIsBegin)
        {
            endChangeGesture();
            lastGestureIsBegin = false;
        }
    }
}

String ForwardingParameter::getName(int maximumStringLength) const
{
    ScopedLock sl(lock);

    if (isLinkedParamValid())
        return linkedParam->getName(maximumStringLength);

    String name("Synth Param "); name << int (index + 1);
    return name.substring(0, maximumStringLength);
}

void ForwardingParameter::linkParam(juce::AudioProcessorParameter* newParamToLink, std::optional<size_t> newFpIdx)
{
    {
        ScopedLock sl(lock);
        
        if (isLinkedParamValid())
        {
            if (lastGestureIsBegin)
            {
                endChangeGesture();
                lastGestureIsBegin = false;
            }

            linkedParam->removeListener(this);
        }

        linkedParam = newParamToLink;
        fpIndex = newFpIdx;
    }
    
    if (isLinkedParamValid())
    {
        linkedParam->addListener(this);

        setValueNotifyingHost(linkedParam->getValue());
    }

    if (fcProcessor)
        fcProcessor->updateHostDisplay();

    refreshGUIComboBox();
}

int ForwardingParameter::getLinkedParamIndex()
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->getParameterIndex() : -1;
}
void ForwardingParameter::setValue(float newValue)
{
    ScopedLock sl(lock);
    value = newValue;
    if (isLinkedParamValid()) linkedParam->setValue(newValue);
}
float ForwardingParameter::getValue() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->getValue() : value.load();
}
String ForwardingParameter::getLinkedParameterName() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->getName(100) : String();
}
float ForwardingParameter::getDefaultValue() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->getDefaultValue() : 0.5f;
}
String ForwardingParameter::getLabel() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->getLabel() : String();
}
float ForwardingParameter::getValueForText(const String& text) const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->getValueForText(text) : jlimit(0.f, 1.f, text.getFloatValue());
}
int ForwardingParameter::getNumSteps() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->getNumSteps() : AudioProcessorParameter::getNumSteps();
}
bool ForwardingParameter::isDiscrete() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->isDiscrete() : AudioProcessorParameter::isDiscrete();
}
bool ForwardingParameter::isBoolean() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->isBoolean() : AudioProcessorParameter::isBoolean();
}
bool ForwardingParameter::isMetaParameter() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->isMetaParameter() : AudioProcessorParameter::isMetaParameter();
}
AudioProcessorParameter::Category ForwardingParameter::getCategory() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? static_cast<AudioProcessorParameter::Category> (linkedParam->getCategory()) : AudioProcessorParameter::getCategory();
}
bool ForwardingParameter::isOrientationInverted() const
{
    ScopedLock sl(lock);
    return isLinkedParamValid() ? linkedParam->isOrientationInverted() : AudioProcessorParameter::isOrientationInverted();
}
