/*
 *  wcas_audio.cpp
 *  Nylon
 *
 *  Copyright (c) 2026 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "wcas_audio.h"

faust::Soundfile* faust::defaultsound = []() {
    auto sound = new faust::Soundfile();
    sound->fBuffers = new FAUSTFLOAT*[1];
    sound->fBuffers[0] = new FAUSTFLOAT[1024];
    sound->fLength[0] = 1024;
    sound->fChannels = 1;
    sound->fSampleRate[0] = 44100;
    sound->fOffset[0] = 0;
    for (int i = 0; i < sound->fLength[0]; i++)
        sound->fBuffers[0][i] = 0;
    return sound;
}();
