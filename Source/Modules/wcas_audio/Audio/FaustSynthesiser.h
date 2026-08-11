/*
 *  FaustSynthesiser.h
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class FaustSynthesiser : public MPESynthesiser
    {
    public:
        void handleController (int midiChannel, int controllerNumber, int controllerValue) override
        {
            if (controllerNumber == 1)
                for (auto* voice : voices)
                    if (auto* faustVoice = dynamic_cast<FaustVoice*> (voice))
                        faustVoice->setModWheel (controllerValue / 127.0f);
        }

        void setBpm (float bpm)
        {
            for (auto i = voices.size(); --i >= 0;)
            {
                auto* voice = dynamic_cast<FaustVoice*> (voices.getUnchecked (i));
                voice->setCurrentBpm (bpm);
            }
        }

        void updateVoices()
        {
            int i = lastStartedVoiceId.load();
            if (i >= voices.size() || (i >= 0 && !voices.getUnchecked (i)->isActive()))
            {
                lastStartedVoiceId.store (-1);
            }
        }

    protected:
        void noteReleased (MPENote finishedNote) override
        {
            const ScopedLock sl (voicesLock);

            for (auto i = voices.size(); --i >= 0;)
            {
                auto* voice = voices.getUnchecked (i);

                if (voice->isCurrentlyPlayingNote (finishedNote))
                {
                    stopVoice (voice, finishedNote, true);
                    if (lastStartedNoteId.load() == finishedNote.noteID)
                    {
                        lastStartedNoteId.store (-1);
                        //lastStartedVoiceId.store(-1);
                    }
                }
            }

        }

    private:
        void noteAdded (MPENote newNote) override
        {
            const ScopedLock sl (voicesLock);

            if (auto* voice = dynamic_cast<FaustVoice*> (findFreeVoice (newNote, true)))
            {
                startVoice (voice, newNote);
                lastStartedVoiceId.store (voice->getId());
                lastStartedNoteId.store (newNote.noteID);
            }

        }

    public:
        std::atomic<int> lastStartedVoiceId { -1 };
        std::atomic<int> lastStartedNoteId { -1 };
    };
}
