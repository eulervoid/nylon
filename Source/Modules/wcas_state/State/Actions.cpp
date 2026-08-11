/*
 *  Actions.cpp
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "wcas_state.h"

wcas::SetParameterAction::SetParameterAction (FaustPluginParameter& parameter, float oldNormalizedValue, float newNormalizedValue) : parameter (parameter),
                                                                                                                                     oldNormalizedValue (oldNormalizedValue),
                                                                                                                                     newNormalizedValue (newNormalizedValue)
{
}

bool wcas::SetParameterAction::perform()
{
    parameter.setValueNormalized (newNormalizedValue);
    return true;
}

bool wcas::SetParameterAction::undo()
{
    parameter.setValueNormalized (oldNormalizedValue);
    return true;
}

UndoableAction* wcas::SetParameterAction::createCoalescedAction (UndoableAction* nextAction)
{
    return nullptr;
}

wcas::SetModulationAction::SetModulationAction (FaustPluginParameter* parameter, int slot, int oldModId, float oldModAmount, int newModId, float newModAmount) : parameter (parameter),
                                                                                                                                                                 slot (slot),
                                                                                                                                                                 newModId (newModId),
                                                                                                                                                                 oldModId (oldModId),
                                                                                                                                                                 newModAmount (newModAmount),
                                                                                                                                                                 oldModAmount (oldModAmount)
{
}

bool wcas::SetModulationAction::perform()
{
    parameter->setModId (slot, newModId);
    parameter->setModAmount (slot, newModAmount);
    return true;
}

bool wcas::SetModulationAction::undo()
{
    parameter->setModId (slot, oldModId);
    parameter->setModAmount (slot, oldModAmount);
    return true;
}

UndoableAction* wcas::SetModulationAction::createCoalescedAction (UndoableAction* nextAction)
{
    return nullptr;
}

wcas::LoadPresetAction::LoadPresetAction (PresetManager& presetManager, Preset& preset) : presetManager (presetManager),
                                                                                          oldPreset (presetManager.currentPreset.withState (presetManager.stateManager.makeJsonSnapshot())),
                                                                                          newPreset (preset)
{
}

bool wcas::LoadPresetAction::perform()
{
    presetManager.stateManager.restoreJsonSnapshot (newPreset.getSettings());
    presetManager.currentPreset = newPreset;
    return true;
}

bool wcas::LoadPresetAction::undo()
{
    presetManager.stateManager.restoreJsonSnapshot (oldPreset.getSettings());
    presetManager.currentPreset = oldPreset;
    return true;
}

UndoableAction* wcas::LoadPresetAction::createCoalescedAction (UndoableAction* nextAction)
{
    return nullptr;
}
