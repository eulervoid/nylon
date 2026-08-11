/*
 *  wcas_layout.h
 *  Nylon
 *
 *  Copyright (c) 2026 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#define WCAS_LAYOUT_H_INCLUDED
#define NOGDI

#include <unordered_map>
#include <deque>
#include <set>
#include <list>
#include <string>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <locale>

#include <juce_core/juce_core.h>
#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_events/juce_events.h>
using namespace juce;

#include "wcas_core/wcas_core.h"
#include "wcas_state/wcas_state.h"

#include "Json/StyleExpander.h"
#include "Json/TemplateExpander.h"
#include "Json/ConstantExpander.h"
#include "Json/JsonExpander.h"

#include "LookAndFeel/LookAndFeel.h"
#include "Utility/Pad.h"
#include "Utility/Draggable.h"
#include "Utility/Chooseable.h"
#include "Utility/UnboundedDragger.h"
#include "Utility/LayoutReader.h"
#include "Utility/Editable.h"
#include "Utility/DynamicSizer.h"
#include "Utility/Nameable.h"

#include "Components/Base.h"
#include "Components/Text.h"
#include "Components/DropTarget.h"
#include "Components/TriggeredScope.h"
#include "Connections/Group.h"
#include "Components/Layout.h"
#include "Components/Popup.h"
#include "Components/Overlay.h"
#include "Components/BezierForm.h"
#include "Components/BezierView.h"
#include "Components/FilterEditor.h"
#include "Components/AdsrEditor.h"
#include "Components/ChorusEditor.h"
#include "Components/DelayEditor.h"
#include "Components/LfoEditor.h"
#include "Components/Oscilloscope.h"
#include "Components/Indicator.h"
#include "Components/ModulatorIcon.h"
#include "Components/Knob.h"
#include "Components/Label.h"
#include "Components/Button.h"
#include "Components/ValueLabel.h"
#include "Components/Stack.h"
#include "Components/IconChoice.h"
#include "Components/TextChoice.h"
#include "Components/RoutingView.h"
#include "Components/Textfield.h"
#include "Connections/GroupCollector.h"
#include "Connections/Connector.h"

#include "Json/AbstractGlobalDataReader.h"
#include "Json/ModulationReader.h"

#include "Components/Viewer.h"
#include "Builders/TraitBuilders.h"
#include "Builders/AbstractBuilder.h"
#include "Builders/BaseBuilder.h"
#include "Builders/TextBuilder.h"
#include "Builders/DropTargetBuilder.h"
#include "Builders/TriggerScopeBuilder.h"
#include "Builders/ViewerBuilder.h"
#include "Builders/OverlayBuilder.h"
#include "Builders/ButtonBuilder.h"
#include "Builders/KnobBuilder.h"
#include "Builders/LabelBuilder.h"
#include "Builders/ValueLabelBuilder.h"
#include "Builders/ModulatorIconBuilder.h"
#include "Builders/AdsrEditorBuilder.h"
#include "Builders/FilterEditorBuilder.h"
#include "Builders/StackBuilder.h"
#include "Builders/LayoutBuilder.h"
#include "Builders/ChorusEditorBuilder.h"
#include "Builders/DelayEditorBuilder.h"
#include "Builders/BezierViewBuilder.h"
#include "Builders/LfoEditorBuilder.h"
#include "Builders/OscilloscopeBuilder.h"
#include "Builders/IconChoiceBuilder.h"
#include "Builders/TextChoiceBuilder.h"
#include "Builders/RoutingViewBuilder.h"
#include "Builders/TextfieldBuilder.h"
#include "Builders/IndicatorBuilder.h"
#include "Builders/ComponentBuilder.h"
#include "Builders/AppBuilder.h"
