/*
 *  PluginProcessor.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "PluginEditor.h"
#include "LevelMeter.h"

using namespace wcas;

namespace faust
{
    class TopologyDsp;
}

//==============================================================================
/**
*/
class NylonAudioProcessor : public AudioProcessor,
                            public AudioProcessorParameter::Listener,
                            public UiStateObserver
{
public:
    enum Voices {
        monophone,
        polyphone
    };

    NylonAudioProcessor();

    ~NylonAudioProcessor() = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;

    void releaseResources() override;

#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
#endif

    void processBlock (AudioBuffer<float>&, MidiBuffer&) override;

    AudioProcessorEditor* createEditor() override;

    bool hasEditor() const override;

    const String getName() const override;

    bool acceptsMidi() const override;

    bool producesMidi() const override;

    bool isMidiEffect() const override;

    double getTailLengthSeconds() const override;

    int getNumPrograms() override;

    int getCurrentProgram() override;

    void setCurrentProgram (int index) override;

    const String getProgramName (int index) override;

    void changeProgramName (int index, const String& newName) override;

    void getStateInformation (MemoryBlock& destData) override;

    void setStateInformation (const void* data, int sizeInBytes) override;

    void loadPresetByName (const std::string& presetName);

    void initializeUiParameters();

    void parameterValueChanged (int parameterIndex, float newValue) override;

    void parameterGestureChanged (int parameterIndex, bool gestureIsStarting) override;

    void reset() override;

    void uiChoiceParameterChanged (const std::string& uiParameterId, int index);

    void setKeyboardInputMode();

    void setScopeTarget (TriggeredScope* newScope) noexcept
    {
        scopeTarget.store (newScope, std::memory_order_release);
    }

private:
    void linkUiStates();

    void initializeSynthesizer (Voices voicesMode);

    std::unique_ptr<FaustProcessorGraph> createAudioGraph();

public:
    StateManager stateManager;
    WavetableManager wavetableManager;
    UiStateManager uiStateManager;
    PresetManager presetManager;
    PropertiesFile globalSettings;

private:
#ifdef JUCE_DEBUG
    static constexpr int maximumNumberOfVoices = 5;
#else
    static constexpr int maximumNumberOfVoices = 5;
#endif

    FaustSynthesiser synth;
    LevelMeter meter;
    double bpm;
    Voices voicesMode = Voices::polyphone;
    float lastGain { 0.5f };
    std::atomic<TriggeredScope*> scopeTarget { nullptr };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NylonAudioProcessor)
};
