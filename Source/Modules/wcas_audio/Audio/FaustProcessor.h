/*
 *  FaustProcessor.h
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    /**
     * A Processor type to wrap a Faust dsp object, automatically adding parameters etc.
     * @tparam FaustDspType
     * @tparam T
     */
    class FaustProcessor
        : public AudioProcessor,
          public AudioStateObserver
    {
    public:
        enum Bypass {
            zero,
            through,
            mix,
            none
        };

        enum BufferStrategy {
            inplace,
            copy
        };

        FaustProcessor (std::unique_ptr<faust::dsp> dsp,
            StateManager& stateManager,
            WavetableManager& wavetableManager,
            SignalRouter& signals,
            const BusesProperties& busses,
            Bypass bypassMode,
            BufferStrategy bufferStrategy = BufferStrategy::copy,
            const std::string& onoffParameter = "",
            const String& prefix = "")
            : AudioProcessor (busses),
              dsp (std::move (dsp)),
              ui (std::make_unique<FaustParameterConnector> (this, &stateManager, &wavetableManager, &signals, prefix)),
              meta (std::make_unique<FaustMetaConnector>()),
              bypassMode (bypassMode),
              bufferStrategy (bufferStrategy),
              signals (signals)
        {
            // add bypass parameter
            auto bypassParameter = stateManager.registerAndOrGetParameter (onoffParameter);
            bypassParameter->addValueZone (&onoffZone);

            this->dsp->buildUserInterface (this->ui.get());
            registerParameter (onoffParameter);
            linkParameters (stateManager.getParameterVector());
        }

        void prepareToPlay (double sampleRate, int maximumExpectedSamplesPerBlock) override
        {
            faustInputPointers = std::vector<FAUSTFLOAT*> (static_cast<unsigned long> (dsp->getNumInputs()));
            faustOutputPointers = std::vector<FAUSTFLOAT*> (static_cast<unsigned long> (dsp->getNumOutputs()));
            output.setSize (jmax (1, dsp->getNumOutputs()),
                jmax (1, maximumExpectedSamplesPerBlock),
                false,
                true,
                true);

            setFaustPointers (faustOutputPointers, output);
            dsp->init (static_cast<int> (sampleRate));
        }

        void processBlock (AudioBuffer<float>& buffer, MidiBuffer& midiMessages) override
        {
            if (onoffZone == 0 && bypassMode != Bypass::none)
            {
                processBlockBypassed (buffer, midiMessages);
                return;
            }

            const int numSamples = buffer.getNumSamples();
            if (numSamples <= 0)
                return;

            if (bufferStrategy == BufferStrategy::copy
                && output.getNumSamples() < numSamples)
            {
                output.setSize (jmax (1, dsp->getNumOutputs()), numSamples, false, true, true);
                setFaustPointers (faustOutputPointers, output);
            }

            if (bufferStrategy == BufferStrategy::copy)
            {
                setFaustPointers (faustInputPointers, buffer);
                dsp->compute (numSamples, faustInputPointers.data(), faustOutputPointers.data());
                const int channelsToCopy = jmin (buffer.getNumChannels(), dsp->getNumOutputs(), output.getNumChannels());
                for (int chIdx = 0; chIdx < channelsToCopy; ++chIdx)
                    buffer.copyFrom (chIdx, 0, output, chIdx, 0, numSamples);
            }
            else
            { // BufferStrategy::inplace
                setFaustPointers (faustInputPointers, buffer);
                dsp->compute (numSamples, faustInputPointers.data(), faustInputPointers.data());
            }
        }

        void processBlockBypassed (AudioBuffer<float>& buffer, MidiBuffer& midiMessages) override
        {
            if (bypassMode == Bypass::zero)
            {
                // clears audio channels from the buffer
                int outs = dsp->getNumOutputs();
                for (int i = 0; i < buffer.getNumChannels() && i < outs; i++)
                    buffer.clear (i, 0, buffer.getNumSamples());
            }
        }

        static void setFaustPointers (std::vector<FAUSTFLOAT*>& faustPointers, AudioBuffer<float>& buffer)
        {
            const int channels = jmin ((int) faustPointers.size(), buffer.getNumChannels());
            for (int chIdx = 0; chIdx < channels; ++chIdx)
                faustPointers[(size_t) chIdx] = buffer.getWritePointer (chIdx);

            for (int chIdx = channels; chIdx < (int) faustPointers.size(); ++chIdx)
                faustPointers[(size_t) chIdx] = nullptr;
        }

        void addParameterReference()
        {
                    }

        void addRawParameter (FAUSTFLOAT* zone, FAUSTFLOAT init)
        {
            *zone = init;
            rawParameters.push_back (zone);
        }

        void setRawParameter (int index, FAUSTFLOAT value)
        {
            jassert (index >= 0 && rawParameters.size() > index);
            *rawParameters[index] = value;
        }

        void setBpm (FAUSTFLOAT bpm)
        {
            for (auto* z : bpmZones)
            {
                *z = bpm;
            }
        }
        void setGate (FAUSTFLOAT gate)
        {
            for (auto* z : gateZones)
                *z = gate;
        }
        void setNoteNumber (FAUSTFLOAT number)
        {
            for (auto* z : noteNumberZones)
            {
                *z = number;
            }
        }
        void setNoteFrequency (FAUSTFLOAT freq)
        {
            for (auto* z : noteFrequencyZones)
            {
                *z = freq;
            }
        }
        void setNoteOnVelocity (FAUSTFLOAT velocity)
        {
            for (auto* z : noteOnVelocityZones)
            {
                *z = velocity;
            }
        }
        void setNoteOffVelocity (FAUSTFLOAT velocity)
        {
            for (auto* z : noteOffVelocityZones)
            {
                *z = velocity;
            }
        }
        void setNotePressure (FAUSTFLOAT pressure)
        {
            for (auto* z : notePressureZones)
            {
                *z = pressure;
            }
        }
        void setNotePitchbend (FAUSTFLOAT bend)
        {
            for (auto* z : noteBendZones)
            {
                *z = bend;
            }
        }
        void setNoteTimbre (FAUSTFLOAT timbre)
        {
            for (auto* z : noteTimbreZones)
            {
                *z = timbre;
            }
        }
        bool isDone()
        {
            bool done = true;
            for (auto z : doneZones)
                done = done && (int (*z) == 1);
            return done;
        }
        bool isBypassed()
        {
            bool bypassed = false;
            for (auto z : bypassZones)
                bypassed = bypassed || (int (*z) == 1);
            return bypassed;
        }

        void addBpmZone (FAUSTFLOAT* zone) { bpmZones.push_back (zone); }
        void addGateZone (FAUSTFLOAT* zone) { gateZones.push_back (zone); }
        void addNoteNumberZone (FAUSTFLOAT* zone) { noteNumberZones.push_back (zone); }
        void addNoteFrequencyZone (FAUSTFLOAT* zone) { noteFrequencyZones.push_back (zone); }
        void addNoteOnVelocityZone (FAUSTFLOAT* zone) { noteOnVelocityZones.push_back (zone); }
        void addNoteOffVelocityZone (FAUSTFLOAT* zone) { noteOffVelocityZones.push_back (zone); }
        void addNotePressureZone (FAUSTFLOAT* zone) { notePressureZones.push_back (zone); }
        void addNotePitchbendZone (FAUSTFLOAT* zone) { noteBendZones.push_back (zone); }
        void addNoteTimbreZone (FAUSTFLOAT* zone) { noteTimbreZones.push_back (zone); }
        void addDoneZone (FAUSTFLOAT* zone) { doneZones.push_back (zone); }
        void addBypassZone (FAUSTFLOAT* zone) { bypassZones.push_back (zone); }

        void reset() override
        {
            dsp->init (static_cast<int> (getSampleRate()));
        }

        void parameterUpdated() override
        {
            if (auto* p = AudioStateObserver::getParameter())
                this->bypass = ((int) std::round (p->getValueNormalized())) == 0;
        }

        void setBypassMode (Bypass bypassMode)
        {
            this->bypassMode = bypassMode;
        }

        void setBypassCondition (std::function<bool()> condition)
        {
            this->bypassCondition = std::move (condition);
        }

        void setBypassMixer (std::function<void (AudioBuffer<float>& buffer, MidiBuffer& midiMessages)> bypassMixFunc)
        {
            this->bypassMixFunc = bypassMixFunc;
        }

        void getStateInformation (juce::MemoryBlock& destData) override
        {
            ignoreUnused (destData);
        }

        void setStateInformation (const void* data, int sizeInBytes) override
        {
            ignoreUnused (data, sizeInBytes);
        }

        const String getName() const override
        {
            return String();
        }

        void releaseResources() override
        {
        }

        double getTailLengthSeconds() const override
        {
            return 0;
        }

        bool acceptsMidi() const override
        {
            return false;
        }

        bool producesMidi() const override
        {
            return false;
        }

        AudioProcessorEditor* createEditor() override
        {
            return nullptr;
        }

        bool hasEditor() const override
        {
            return false;
        }

        int getNumPrograms() override
        {
            return 0;
        }

        int getCurrentProgram() override
        {
            return 0;
        }

        void setCurrentProgram (int index) override
        {
        }

        const String getProgramName (int index) override
        {
            return String();
        }

        void changeProgramName (int index, const String& newName) override
        {
        }

    private:
        std::unique_ptr<faust::dsp> dsp;
        std::unique_ptr<faust::UI> ui;
        std::unique_ptr<faust::Meta> meta;

        std::vector<FAUSTFLOAT*> faustInputPointers;
        std::vector<FAUSTFLOAT*> faustOutputPointers;

        std::vector<FAUSTFLOAT*> rawParameters;
        std::vector<FAUSTFLOAT*> bpmZones, gateZones, noteNumberZones, noteFrequencyZones, noteOnVelocityZones, noteOffVelocityZones,
            notePressureZones, noteBendZones, noteTimbreZones, doneZones, bypassZones;

        AudioBuffer<FAUSTFLOAT> output;

        std::atomic<bool> bypass { false };
        Bypass bypassMode;
        BufferStrategy bufferStrategy;
        SignalRouter& signals;
        std::function<void (AudioBuffer<float>& buffer, MidiBuffer& midiMessages)> bypassMixFunc;
        std::function<bool()> bypassCondition;
        float onoffZone;
    };

}
