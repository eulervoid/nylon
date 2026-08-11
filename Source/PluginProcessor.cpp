/*
 *  PluginProcessor.cpp
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace faust
{
#include "Audio/ModulatorsDsp.h"
#include "Audio/GeometricOscillatorDsp.h"
#include "Audio/LadderFilterDsp.h"
#include "Audio/AmpADsp.h"
#include "Audio/AmpBDsp.h"
#include "Audio/SuperChorusDsp.h"
#include "Audio/CFBDelayDsp.h"
#include "Audio/MixDsp.h"
}

//==============================================================================
NylonAudioProcessor::NylonAudioProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", AudioChannelSet::stereo(), true)),
      stateManager (this),
      uiStateManager (wcas::file::getUserDataDirectory().getChildFile ("uistate")),
      presetManager (stateManager),
      globalSettings (wcas::file::getUserDataDirectory().getChildFile ("settings"), juce::PropertiesFile::Options()),
      meter (stateManager, "/master/level/gain", "/master/level/left", "/master/level/right"),
      bpm (120)
{
    initializeSynthesizer (Voices::polyphone);

    // init voice count parameter
    auto voicesParam = stateManager.registerAndOrGetParameter ("/preferences/audio/voices", true);
    voicesParam->modulatable = false;
    voicesParam->automatable = false;
    voicesParam->persistent = true;
    voicesParam->setDefault (1);
    voicesParam->addListener (this);

    registerUiParameterId ("/preferences/input");
    registerUiParameterId ("/preferences/ui/zoom");

    initializeUiParameters();
    linkUiStates();
    stateManager.setModulationTypeParameters();

    loadPresetByName ("Mr. Greasy");
    stateManager.clearUndoHistory();
}

void NylonAudioProcessor::linkUiStates()
{
    linkUiState (uiStateManager.getState());
    presetManager.linkUiState (uiStateManager.getState());
}

void NylonAudioProcessor::initializeUiParameters()
{
    auto product = std::string (JucePlugin_Name) + " " + std::string (ProjectInfo::versionString);

    uiStateManager.createChoiceParameter ("/a/oscillator/viewmode", 1, 0, 2);
    uiStateManager.createChoiceParameter ("/b/oscillator/viewmode", 1, 0, 2);
    uiStateManager.createNumberParameter (wcas::UiStateManager::Type::FLOAT2, "/oscilloscope/zoom", 1.0f, 0.0f, 5.0f);
    uiStateManager.createNumberParameter (wcas::UiStateManager::Type::INTEGER,
        "/preferences/ui/zoom",
        globalSettings.getValue ("uiZoom", "100").getIntValue(),
        70,
        200);
    uiStateManager.createNumberParameter (wcas::UiStateManager::Type::INTEGER, "/oscilloscope/samples", 2, 1, 16);
    uiStateManager.createChoiceParameter ("/preferences/ui/render_detail", 1, 0, 1);
    uiStateManager.createChoiceParameter ("/preferences/input", 1, 0, 1);
    uiStateManager.createStringParameter ("/save/name", "");
    uiStateManager.createStringParameter ("/save/tags", "");
    uiStateManager.createStringParameter ("/save/info", "");
    uiStateManager.createStringParameter ("/general/plugin_name", product);
    uiStateManager.createStringParameter ("/preset/name", "PRESET");
    uiStateManager.createChoiceParameter ("/preset/browser", 0, 0, 1);
    uiStateManager.createChoiceParameter ("/preset/sortby", 0, 0, 2);
    uiStateManager.createChoiceParameter ("/preset/origin", 0, 0, 1);
    uiStateManager.createChoiceParameter ("/inspection/type", 0, 0, 1);
    uiStateManager.createStringParameter ("/tooltip/content", "");
    uiStateManager.createStringParameter ("/valueGauge", "");
    uiStateManager.createStringParameter ("/general/info", "");

    if (!globalSettings.containsKey ("version"))
        globalSettings.setValue ("version", ProjectInfo::versionString);
}

//==============================================================================
const String NylonAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool NylonAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool NylonAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool NylonAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double NylonAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int NylonAudioProcessor::getNumPrograms()
{
    return 1; // NB: some hosts don't cope very well if you tell them there are 0 programs,
    // so this should be at least 1, even if you're not really implementing programs.
}

int NylonAudioProcessor::getCurrentProgram()
{
    return 0;
}

void NylonAudioProcessor::setCurrentProgram (int index)
{
}

const String NylonAudioProcessor::getProgramName (int index)
{
    ignoreUnused (index);
    return "Default";
}

void NylonAudioProcessor::changeProgramName (int index, const String& newName)
{
}

void NylonAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    synth.setCurrentPlaybackSampleRate (sampleRate);
    for (int i = 0; i < synth.getNumVoices(); i++)
        if (auto* voice = dynamic_cast<FaustVoice*> (synth.getVoice (i)))
            voice->prepareToPlay (sampleRate, samplesPerBlock);
}

void NylonAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool NylonAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    #if JucePlugin_IsMidiEffect
    ignoreUnused (layouts);
    return true;
    #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Nylon's voice graph is stereo; only advertise stereo out.
    if (layouts.getMainOutputChannelSet() != AudioChannelSet::stereo())
        return false;

        #if !JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
        #endif

    return true;
    #endif
}
#endif

void NylonAudioProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midiMessages)
{
    ScopedNoDenormals noDenormals;

    buffer.clear();

    // set current bpm
    if (auto* playhead = getPlayHead())
    {
        if (auto position = playhead->getPosition())
        {
            if (auto newBpm = position->getBpm(); newBpm && *newBpm != bpm)
            {
                bpm = *newBpm;
                synth.setBpm (bpm);
            }
        }
    }

    synth.updateVoices();
    stateManager.updateParameters (synth.lastStartedVoiceId);

    synth.renderNextBlock (buffer, midiMessages, 0, buffer.getNumSamples());

    auto nextGain = meter.gain;
    if (!std::isfinite (nextGain))
        nextGain = 0.0f;
    nextGain = jlimit (0.0f, 2.0f, nextGain);

    if (!std::isfinite (lastGain))
        lastGain = nextGain;

    buffer.applyGainRamp (0, buffer.getNumSamples(), lastGain, nextGain);
    lastGain = nextGain;

    if (auto* scope = scopeTarget.load (std::memory_order_acquire))
        scope->addSamples (buffer);

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    if (numChannels > 0)
        meter.setLevelL (buffer.getMagnitude (0, 0, numSamples));
    else
        meter.setLevelL (0.0f);

    if (numChannels > 1)
        meter.setLevelR (buffer.getMagnitude (1, 0, numSamples));
    else
        meter.setLevelR (numChannels > 0 ? buffer.getMagnitude (0, 0, numSamples) : 0.0f);

    // update wavetables, has to be at the end of processing
    wavetableManager.updateZones();
}

bool NylonAudioProcessor::hasEditor() const
{
    return true;
}

AudioProcessorEditor* NylonAudioProcessor::createEditor()
{
    return new NylonAudioProcessorEditor (*this);
}

/**
 * Tries to load a preset by name.
 * If the preset can't be found a random preset will be loaded.
 * If there are no presets, we init to base values.
 */
void NylonAudioProcessor::loadPresetByName (const std::string& presetName)
{
    auto& presets = presetManager.getPresets();

    if (auto* namedPreset = presetManager.getPresetByName (presetName))
        presetManager.loadPreset (*namedPreset);
    else if (!presets.empty())
        presetManager.loadPreset (presets.front());
    else
        stateManager.initCircle();
}

/**
 * The host will call this method when it wants to save the processor's internal state.
 */
void NylonAudioProcessor::getStateInformation (MemoryBlock& destData)
{
    uiStateManager.createStringParameter ("/general/info", ""); // reset to nothing. Otherwise the popup will show on startup.

    auto preset = presetManager.getCurrentPreset().withState (stateManager.makeJsonSnapshot());
    auto pluginState = preset.toJson();
    pluginState["ui"] = uiStateManager.getState().toXmlString().toStdString();
    auto pluginStateSer = String (pluginState.dump());

    destData.replaceAll (pluginStateSer.toUTF8(), pluginStateSer.getNumBytesAsUTF8());
}

/**
 * This must restore the processor's state from a block of data previously created using getStateInformation().
 */
void NylonAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (JUCEApplication::isStandaloneApp())
        return;

    try
    {
        auto processorState = Json::parse (MemoryBlock (data, static_cast<size_t> (sizeInBytes)).toString().toStdString());
        auto uiState = processorState["ui"];
        processorState["ui"] = nullptr;

        uiStateManager.restoreState (uiState.get<std::string>());
        linkUiStates();
        stateManager.clearUndoHistory();
        presetManager.loadPreset (Preset (processorState));

        // Bitwig on Windows may call this after the editor is created; re-link UI.
        if (auto* editor = dynamic_cast<NylonAudioProcessorEditor*> (this->getActiveEditor()))
            editor->getLayoutReader()->notifyListeners();

    } catch (std::exception&)
    {
        DBG ("Could not load state.");
    }
}

void NylonAudioProcessor::parameterValueChanged (int /* parameterIndex */, float newValue)
{
    auto value = static_cast<int> (newValue);
    jassert (0 <= value && value <= 1);
    auto newVoicesMode = static_cast<Voices> (value);
    if (voicesMode != newVoicesMode)
    {
        voicesMode = newVoicesMode;
        initializeSynthesizer (voicesMode);
    }
}

void NylonAudioProcessor::parameterGestureChanged (int parameterIndex, bool gestureIsStarting)
{
}

void NylonAudioProcessor::uiChoiceParameterChanged (const std::string& uiParameterId, int index)
{
    if (uiParameterId == "/preferences/input")
        setKeyboardInputMode();
}

void NylonAudioProcessor::setKeyboardInputMode()
{
    int mode = getValueOf ("/preferences/input");

    if (mode == 0)
        synth.enableLegacyMode (24);
    else
    {
        MPEZoneLayout zoneLayout;
        zoneLayout.setLowerZone (15);
        synth.setZoneLayout (zoneLayout);
    }
}

void NylonAudioProcessor::initializeSynthesizer (Voices voicesMode)
{
    suspendProcessing (true);

    synth.setVoiceStealingEnabled (true);
    setKeyboardInputMode();
    synth.turnOffAllVoices (false);
    synth.clearVoices();
    stateManager.clearZones();
    wavetableManager.clearZones();
    meter.initZones();

    switch (voicesMode)
    {
        case Voices::monophone:
        {
            auto graph = createAudioGraph();
            synth.addVoice (new FaustVoice (0, graph));
            break;
        }
        case Voices::polyphone:
        {
            for (int i = 0; i < maximumNumberOfVoices; i++)
            {
                auto graph = createAudioGraph();
                synth.addVoice (new FaustVoice (i, graph));
            }
            break;
        }
        default:
            break;
    }

    if (getSampleRate() != 0 && getBlockSize() != 0)
        prepareToPlay (getSampleRate(), getBlockSize());

    wavetableManager.updateWavetables();
    wavetableManager.updateZones();

    suspendProcessing (false);
}

void NylonAudioProcessor::reset()
{
    suspendProcessing (true);
    for (int i = 0; i < synth.getNumVoices(); i++)
    {
        auto voice = dynamic_cast<FaustVoice*> (synth.getVoice (i));
        voice->reset();
    }
    suspendProcessing (false);
}

std::unique_ptr<FaustProcessorGraph> NylonAudioProcessor::createAudioGraph()
{
    auto graph = std::make_unique<FaustProcessorGraph> (stateManager, wavetableManager);
    graph->setPlayConfigDetails (this->getTotalNumInputChannels(), this->getTotalNumOutputChannels(), this->getSampleRate(), this->getBlockSize());

    // Output node of the graph
    auto outputProcessor = std::make_unique<AudioProcessorGraph::AudioGraphIOProcessor> (AudioProcessorGraph::AudioGraphIOProcessor::IODeviceType::audioOutputNode);
    auto output = graph->addNode (std::move (outputProcessor));

    auto bypassZero = FaustProcessor::Bypass::zero;
    auto bypassThrough = FaustProcessor::Bypass::through;
    //auto bypassMix          = FaustProcessor::Bypass::mix;
    auto bypassNone = FaustProcessor::Bypass::none;

    auto copyStrategy = FaustProcessor::BufferStrategy::copy;
    auto inplaceStrategy = FaustProcessor::BufferStrategy::inplace;

    // create processors
    auto modulators = graph->createAndAdd (std::make_unique<faust::ModulatorsDsp>(), bypassNone);
    auto oscillatorA = graph->createAndAdd (std::make_unique<faust::GeometricOscillatorDsp>(), bypassZero, inplaceStrategy, "/a/oscillator/onoff", "/a");
    auto oscillatorB = graph->createAndAdd (std::make_unique<faust::GeometricOscillatorDsp>(), bypassZero, inplaceStrategy, "/b/oscillator/onoff", "/b");
    auto mixA = graph->createAndAdd (std::make_unique<faust::MixDsp>(), bypassNone, inplaceStrategy, "", "/a");
    auto mixB = graph->createAndAdd (std::make_unique<faust::MixDsp>(), bypassNone, inplaceStrategy, "", "/b");
    auto filterA = graph->createAndAdd (std::make_unique<faust::LadderFilterDsp>(), bypassThrough, inplaceStrategy, "/a/filter/onoff", "/a");
    auto filterB = graph->createAndAdd (std::make_unique<faust::LadderFilterDsp>(), bypassThrough, inplaceStrategy, "/b/filter/onoff", "/b");
    auto ampAProcessor = graph->create (std::make_unique<faust::AmpADsp>(), bypassZero, inplaceStrategy, "/a/amp/onoff", "/a");
    auto ampBProcessor = graph->create (std::make_unique<faust::AmpBDsp>(), bypassZero, inplaceStrategy, "/b/amp/onoff", "/b");
    auto ampA = graph->addFaustProcessor (std::move (ampAProcessor));
    auto ampB = graph->addFaustProcessor (std::move (ampBProcessor));
    auto chorus = graph->createAndAdd (std::make_unique<faust::SuperChorusDsp>(), bypassThrough, copyStrategy, "/chorus/onoff");
    auto delay = graph->createAndAdd (std::make_unique<faust::CFBDelayDsp>(), bypassThrough, inplaceStrategy, "/delay/onoff");

    // connect processors
    graph->connect (modulators, oscillatorA, { { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 }, { 5, 5 } });
    graph->connect (modulators, oscillatorB, { { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 }, { 5, 5 } });
    graph->connect (modulators, mixA, { { 0, 2 }, { 1, 3 }, { 2, 4 }, { 3, 5 }, { 4, 6 }, { 5, 7 } });
    graph->connect (modulators, mixB, { { 0, 2 }, { 1, 3 }, { 2, 4 }, { 3, 5 }, { 4, 6 }, { 5, 7 } });
    graph->connect (modulators, filterA, { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 4 }, { 4, 5 }, { 5, 6 } });
    graph->connect (modulators, filterB, { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 4 }, { 4, 5 }, { 5, 6 } });
    graph->connect (modulators, ampA, { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 4 }, { 4, 5 }, { 5, 6 } });
    graph->connect (modulators, ampB, { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 4 }, { 4, 5 }, { 5, 6 } });
    graph->connect (modulators, chorus, { { 0, 2 }, { 1, 3 }, { 2, 4 }, { 3, 5 }, { 4, 6 }, { 5, 7 } });
    graph->connect (modulators, delay, { { 0, 2 }, { 1, 3 }, { 2, 4 }, { 3, 5 }, { 4, 6 }, { 5, 7 } });
    graph->connect (oscillatorB, oscillatorA, { { 0, 6 } });
    graph->connect (oscillatorA, mixA, { { 0, 0 } });
    graph->connect (oscillatorB, mixA, { { 0, 1 } });
    graph->connect (oscillatorA, mixB, { { 0, 0 } });
    graph->connect (oscillatorB, mixB, { { 0, 1 } });
    graph->connect (mixA, filterA, { { 0, 0 } });
    graph->connect (mixB, filterB, { { 0, 0 } });
    graph->connect (filterA, ampA, { { 0, 0 } });
    graph->connect (filterB, ampB, { { 0, 0 } });
    graph->connect (ampA, chorus, { { 0, 0 }, { 1, 1 } });
    graph->connect (ampB, chorus, { { 0, 0 }, { 1, 1 } });
    graph->connect (chorus, delay, { { 0, 0 }, { 1, 1 } });
    graph->connect (delay, output, { { 0, 0 }, { 1, 1 } });

    auto ampEnvADone = std::make_shared<Receiver> (graph->getSignals(), "/modulator1/adsr/done");
    auto ampAonoff = stateManager.getParameter ("/a/amp/onoff");
    auto ampEnvBDone = std::make_shared<Receiver> (graph->getSignals(), "/modulator6/adsr/done");
    auto ampBonoff = stateManager.getParameter ("/b/amp/onoff");
    auto chorusDone = std::make_shared<Receiver> (graph->getSignals(), "/chorus/done");
    auto chorusOnoff = stateManager.getParameter ("/chorus/onoff");
    auto delayDone = std::make_shared<Receiver> (graph->getSignals(), "/delay/done");
    auto delayOnoff = stateManager.getParameter ("/delay/onoff");
    auto doneCheck = [ampAonoff, ampBonoff, chorusOnoff, delayOnoff, ampEnvADone, ampEnvBDone, chorusDone, delayDone]() {
        bool aIsDone = ampAonoff->getValueNormalized() == 0 || ampEnvADone->value() == 1;
        bool bIsDone = ampBonoff->getValueNormalized() == 0 || ampEnvBDone->value() == 1;
        bool chorusIsDone = chorusOnoff->getValueNormalized() == 0 || chorusDone->value() == 1;
        bool delayIsDone = delayOnoff->getValueNormalized() == 0 || delayDone->value() == 1;
        return aIsDone && bIsDone && chorusIsDone && delayIsDone;
    };

    graph->setDoneCheck (doneCheck);
    graph->initialize();

    return graph;
}

AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NylonAudioProcessor();
}
