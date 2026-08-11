/*
 *  Actions.h
 *  Nylon
 *
 *  Copyright (c) 2017 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class FaustPluginParameter;
    class PresetManager;
    class Preset;

    struct SetParameterAction : public UndoableAction
    {
        FaustPluginParameter& parameter;
        float oldNormalizedValue, newNormalizedValue;

        SetParameterAction (FaustPluginParameter& parameter, float oldNormalizedValue, float newNormalizedValue);
        bool perform() override;
        bool undo() override;
        UndoableAction* createCoalescedAction (UndoableAction* nextAction) override;
    };

    struct SetModulationAction : public UndoableAction
    {
        FaustPluginParameter* parameter;
        int slot, newModId, oldModId;
        float newModAmount, oldModAmount;

        SetModulationAction (FaustPluginParameter* parameter,
            int slot,
            int oldModId,
            float oldModAmount,
            int newModId,
            float newModAmount);
        bool perform() override;
        bool undo() override;
        UndoableAction* createCoalescedAction (UndoableAction* nextAction) override;
    };

    struct LoadPresetAction : public UndoableAction
    {
        using Json = nlohmann::json;

        PresetManager& presetManager;
        Preset oldPreset, newPreset;

        LoadPresetAction (PresetManager& presetManager, Preset& preset);
        bool perform() override;
        bool undo() override;
        UndoableAction* createCoalescedAction (UndoableAction* nextAction) override;
    };

}
