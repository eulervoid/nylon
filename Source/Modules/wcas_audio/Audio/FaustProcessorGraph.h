/*
 *  FaustProcessorGraph.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class FaustProcessorGraph : public AudioProcessorGraph
    {
    public:
        FaustProcessorGraph (StateManager& stateManager, WavetableManager& wavetableManager)
            : stateManager (stateManager), wavetableManager (wavetableManager)
        {
        }

        /**
         * Collects all FaustProcessors from the graph so we can use all the getters in this class.
         */
        void initialize()
        {
            getFaustProcessors();
        }

        void setBpm (FAUSTFLOAT bpm)
        {
            for (auto* p : processors)
                p->setBpm (bpm);
        }

        void setGate (FAUSTFLOAT gate)
        {
            for (auto* p : processors)
                p->setGate (gate);
        }

        void setNoteNumber (FAUSTFLOAT number)
        {
            for (auto* p : processors)
                p->setNoteNumber (number);
        }

        void setNoteOnVelocity (FAUSTFLOAT velocity)
        {
            for (auto* p : processors)
                p->setNoteOnVelocity (velocity);
        }

        void setNoteOffVelocity (FAUSTFLOAT velocity)
        {
            for (auto* p : processors)
                p->setNoteOffVelocity (velocity);
        }

        void setNotePressure (FAUSTFLOAT pressure)
        {
            for (auto* p : processors)
                p->setNotePressure (pressure);
        }

        void setNotePitchbend (FAUSTFLOAT bend)
        {
            for (auto* p : processors)
                p->setNotePitchbend (bend);
        }

        void setNoteFrequency (FAUSTFLOAT freq)
        {
            for (auto* p : processors)
                p->setNoteFrequency (freq);
        }

        void setNoteTimbre (FAUSTFLOAT timbre)
        {
            for (auto* p : processors)
                p->setNoteTimbre (timbre);
        }

        /**
         * Defines if this graph has finished processing completely.
         * @return
         */
        bool isDone()
        {
            if (doneCheck)
                return doneCheck();
            else
                return false;
        }

        /**
         * Call prepare to play on all child processors.
         * Todo: this should be a function of the audiograph, b
         * @param sampleRate
         * @param maximumExpectedSamplesPerBlock
         */
        void prepareToPlay (double sampleRate, int maximumExpectedSamplesPerBlock) override
        {
            AudioProcessorGraph::prepareToPlay (sampleRate, maximumExpectedSamplesPerBlock);
            for (auto p : processors)
            {
                p->prepareToPlay (sampleRate, maximumExpectedSamplesPerBlock);
            }
        }

        /**
         * Create a new FaustProcessor that can be added to this graph.
         * @param dsp               The faust generated dsp class.
         * @param bypassMode        Defines the way in which this processors behaves, when it is bypassed/deactivated.
         * @param onoffParameter    The parameter ID that turns this processor on/off.
         * @param prefix            The parameter prefix of this processor.
         * @return
         */
        std::unique_ptr<FaustProcessor> create (std::unique_ptr<faust::dsp> dsp,
            FaustProcessor::Bypass bypassMode,
            FaustProcessor::BufferStrategy bufferStrategy = FaustProcessor::BufferStrategy::copy,
            const std::string& onoffParameter = "",
            const String& prefix = "")
        {
            auto inputs = dsp->getNumInputs();
            auto outputs = dsp->getNumOutputs();

            BusesProperties busses;
            if (inputs > 0)
                busses = busses.withInput ("Input", AudioChannelSet::discreteChannels (inputs));
            if (outputs > 0)
                busses = busses.withOutput ("Output", AudioChannelSet::discreteChannels (outputs));

            return std::make_unique<FaustProcessor> (
                std::move (dsp),
                stateManager,
                wavetableManager,
                signals,
                busses,
                bypassMode,
                bufferStrategy,
                onoffParameter,
                prefix);
        }

        /**
         * Just a small helper to make intent clear. Adds a processor to the graph.
         * @param processor The processor to add.
         * @return
         */
        AudioProcessorGraph::Node::Ptr addFaustProcessor (std::unique_ptr<FaustProcessor> processor)
        {
            return addNode (std::move (processor));
        }

        /**
         * Creates a new processor and adds it to the graph.
         * @param dsp               The faust generated dsp class.
         * @param bypassMode        Defines the way in which this processors behaves, when it is bypassed/deactivated.
         * @param onoffParameter    The parameter ID that turns this processor on/off.
         * @param prefix            The parameter prefix of this processor.
         * @return
         */
        AudioProcessorGraph::Node::Ptr createAndAdd (std::unique_ptr<faust::dsp> dsp,
            FaustProcessor::Bypass bypassMode,
            FaustProcessor::BufferStrategy bufferStrategy = FaustProcessor::BufferStrategy::copy,
            const std::string& onoffParameter = "",
            const String& prefix = "")
        {
            return addNode (create (std::move (dsp), bypassMode, bufferStrategy, onoffParameter, prefix));
        }

        /**
         * Connects two nodes with each other.
         * @param sender    The node that sends signals.
         * @param receiver  The node that receives signals.
         * @param channels  A list of senderOutput-receiverInput pairs of channel indices.
         */
        void connect (AudioProcessorGraph::Node::Ptr& sender, AudioProcessorGraph::Node::Ptr& receiver, const std::vector<std::pair<int, int>>& channels)
        {
            for (auto& c : channels)
            {
                AudioProcessorGraph::Connection connection ({ sender->nodeID, c.first }, { receiver->nodeID, c.second });
                if (!canConnect (connection) || !addConnection (connection))
                    jassertfalse;
            }
        }

        void updateSignals()
        {
            signals.update();
        }

        SignalRouter* getSignals()
        {
            return &signals;
        }

        void setDoneCheck (std::function<bool()> doneCheck)
        {
            this->doneCheck = doneCheck;
        }

        void reset() override
        {
            for (auto p : processors)
                p->reset();
        }

    private:
        /**
         * Gets all FaustProcessors from this graph.
         * They are used to update synth events. like notes played, etc.
         */
        void getFaustProcessors()
        {
            auto nodes = this->getNodes();
            processors.clear();
            processors.reserve (static_cast<unsigned long> (this->getNumNodes()));
            for (auto* node : nodes)
                if (auto* fp = dynamic_cast<FaustProcessor*> (node->getProcessor()))
                    processors.push_back (fp);
        }

    private:
        StateManager& stateManager;
        WavetableManager& wavetableManager;
        SignalRouter signals;
        std::vector<FaustProcessor*> processors;
        std::function<bool()> doneCheck;
    };
}
