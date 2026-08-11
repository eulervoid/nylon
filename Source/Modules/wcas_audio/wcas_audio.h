/*
 *  wcas_audio.h
 *  Nylon
 *
 *  Copyright (c) 2026 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#define WCAS_AUDIO_H_INCLUDED

#include <algorithm>

#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <juce_dsp/juce_dsp.h>
using namespace juce;

#include "wcas_core/wcas_core.h"
#include "wcas_state/wcas_state.h"

namespace faust
{
    using namespace std;
#include "Audio/Faust/meta.h"
#include "Audio/Faust/UI.h"
#include "Audio/Faust/dsp.h"
#include "Audio/Faust/utils.h"
}

#include "Audio/SignalRouter.h"
#include "Audio/WavetableManager.h"
#include "Audio/FaustMetaConnector.h"
#include "Audio/FaustParameterConnector.h"
#include "Audio/FaustProcessor.h"
#include "Audio/FaustProcessorGraph.h"
#include "Audio/FaustVoice.h"
#include "Audio/FaustSynthesiser.h"

namespace faust
{
    extern Soundfile* defaultsound;
}
