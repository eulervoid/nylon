/*
 *  wcas_state.h
 *  Nylon
 *
 *  Copyright (c) 2026 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#define WCAS_STATE_H_INCLUDED

#include <fstream>
#include <map>
#include <memory>
#include <string>
#include <list>
#include <set>

#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <juce_audio_processors/juce_audio_processors.h>
using namespace juce;

#include "wcas_core/wcas_core.h"

#ifndef FAUSTFLOAT
    #define FAUSTFLOAT float
#endif

#include "Parameter/ValueStringConversion.h"
#include "Parameter/FaustParameter.h"
#include "Parameter/ModulationSlot.h"
#include "State/Preset.h"
#include "State/Actions.h"
#include "Parameter/FaustPluginParameter.h"
#include "State/StateManager.h"
#include "State/UiStateManager.h"
#include "State/UiStateObserver.h"
#include "State/AudioStateObserver.h"
#include "State/PresetManager.h"
