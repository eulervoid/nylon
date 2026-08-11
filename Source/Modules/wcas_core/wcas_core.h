/*
 *  wcas_core.h
 *  Nylon
 *
 *  Copyright (c) 2026 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#define WCAS_CORE_H_INCLUDED

#include <map>
#include <vector>
#include <array>
#include <memory>
#include <mutex>
#include <string>
#include <chrono>
#include <iostream>

#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>
using namespace juce;

#include "Data/LockFreeFifo.h"
#include "Data/ReleasePool.h"
#include "Data/SharedObjectSource.h"
#include "Data/SharedObjectBuffer.h"
#include "Json/json.hpp"
using Json = nlohmann::json;
#include "Utility/UtilityFunctions.h"
#include "Utility/ObservableTimer.h"
