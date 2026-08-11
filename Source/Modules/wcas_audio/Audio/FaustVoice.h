/*
 *  FaustVoice.h
 *  Nylon
 *
 *  Copyright (c) 2017 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class FaustVoice : public MPESynthesiserVoice
    {
    public:
        FaustVoice (int id, std::unique_ptr<FaustProcessorGraph>& graph)
            : id (id), graph (std::move (graph))
        {
        }

        virtual void prepareToPlay (double sampleRate, uint32 samplesPerBlock)
        {
            preparedBlockSize = (int) samplesPerBlock;
            output.setSize (jmax (2, graph->getTotalNumOutputChannels()),
                jmax (1, preparedBlockSize),
                false,
                true,
                true);
            graph->prepareToPlay (sampleRate, (int) samplesPerBlock);
        }

        void noteStarted() override
        {
            jassert (currentlyPlayingNote.isValid());
            jassert (currentlyPlayingNote.keyState == MPENote::keyDown || currentlyPlayingNote.keyState == MPENote::keyDownAndSustained);

            graph->setGate (1);
            graph->setNoteNumber (currentlyPlayingNote.initialNote);
            graph->setNoteFrequency (currentlyPlayingNote.getFrequencyInHertz());
            graph->setNoteOnVelocity (currentlyPlayingNote.noteOnVelocity.asUnsignedFloat());
            graph->setNoteTimbre (currentlyPlayingNote.initialTimbre.asUnsignedFloat());
        }

        void noteStopped (bool allowTailOff) override
        {
            if (allowTailOff)
            {
                graph->setGate (0);
                graph->setNoteOffVelocity (currentlyPlayingNote.noteOffVelocity.asUnsignedFloat());
            }
            else
                clearCurrentNote();
        }

        void notePressureChanged() override
        {
            graph->setNotePressure (currentlyPlayingNote.pressure.asUnsignedFloat());
        }

        void notePitchbendChanged() override
        {
            graph->setNotePitchbend (currentlyPlayingNote.pitchbend.asSignedFloat());
            graph->setNoteFrequency (currentlyPlayingNote.getFrequencyInHertz());
        }

        void noteTimbreChanged() override
        {
            graph->setNoteTimbre (currentlyPlayingNote.timbre.asUnsignedFloat());
        }

        void noteKeyStateChanged() override
        {
        }

        void renderNextBlock (AudioBuffer<float>& buffer, int startSample, int numSamples) override
        {
            if (numSamples <= 0)
                return;

            const int outChannels = jmin (2, buffer.getNumChannels(), output.getNumChannels());
            if (outChannels <= 0)
                return;

            if (numSamples > output.getNumSamples())
                output.setSize (jmax (2, output.getNumChannels()), numSamples, false, true, true);

            MidiBuffer dummy;
            AudioBuffer<float> voiceBuffer (output.getArrayOfWritePointers(), outChannels, 0, numSamples);
            voiceBuffer.clear();
            graph->processBlock (voiceBuffer, dummy);
            graph->updateSignals();

            for (int chIdx = 0; chIdx < outChannels; ++chIdx)
                buffer.addFrom (chIdx, startSample, output, chIdx, 0, numSamples);

            if (graph->isDone())
                clearCurrentNote();
        }

        void setCurrentBpm (double bpm)
        {
            graph->setBpm (static_cast<float> (bpm));
        }

        void setModWheel (float value)
        {
            graph->setNoteTimbre (value);
        }

        int getId() const
        {
            return id;
        }

        void reset()
        {
            graph->reset();
        }

    private:
        int id;
        std::unique_ptr<FaustProcessorGraph> graph;
        AudioBuffer<FAUSTFLOAT> output;
        int preparedBlockSize = 0;
    };

}
