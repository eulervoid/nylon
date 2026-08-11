/*
 *  ModulationSlot.h
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#define MAXMODULATORS 9

struct ModulationSlot
{
    ModulationSlot (const std::string& id, int slot)
        : modId (modIdId (id, slot), 0, 0, MAXMODULATORS, 0),
          modAmount (modAmountId (id, slot), 0, 0, MAXMODULATORS, 0) {}

    void updateZones()
    {
        modId.updateZones();
        modAmount.updateZones();
    }

    int getModId() { return static_cast<int> (modId.getValue()); }
    float getModAmount() { return modAmount.getValue(); }

private:
    FaustParameter modId, modAmount;

    // private helpers to give parameters meaningful ids

    std::string modIdId (std::string paramId, int slot)
    {
        std::stringstream modIdId;
        modIdId << paramId << "/" << slot << "modId";
        return modIdId.str();
    }

    std::string modAmountId (std::string paramId, int slot)
    {
        std::stringstream modIdId;
        modIdId << paramId << "/" << slot << "modAmount";
        return modIdId.str();
    }
};
