/*
 *  FaustParameter.h
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

struct FaustParameter
{
    FaustParameter (String id)
        : id (std::move (id)), defaultValue (0), minValue (0), maxValue (1), step (0), value (0)
    {
    }

    FaustParameter (String id, FAUSTFLOAT defaultValue, FAUSTFLOAT minValue, FAUSTFLOAT maxValue, FAUSTFLOAT step)
        : id (std::move (id)), defaultValue (defaultValue), minValue (minValue), maxValue (maxValue), step (step), value (defaultValue)
    {
    }

    FaustParameter (const FaustParameter& other)
        : id (other.id), defaultValue (other.defaultValue), minValue (other.minValue), maxValue (other.maxValue), step (other.step), value (other.value.load()), zones (other.zones)
    {
    }

    void setValue (FAUSTFLOAT value) { this->value.store (value); }
    FAUSTFLOAT getValue() const { return value.load(); }

    void addZone (FAUSTFLOAT* zone) { zones.push_back (zone); }
    void updateZones()
    {
        for (auto zone : zones)
            *zone = clip (value.load());
    }

    void restoreDefault() { value.store (defaultValue); }

    inline FAUSTFLOAT clip (FAUSTFLOAT value) const
    {
#ifdef JUCE_DEBUG
        if (value < minValue || value > maxValue)
            DBG ("Info: had to clip parameter: " + String (id));
#endif
        return std::max<FAUSTFLOAT> (maxValue, std::min<FAUSTFLOAT> (minValue, value));
    }

    String id;
    FAUSTFLOAT defaultValue, minValue, maxValue, step;

private:
    std::atomic<FAUSTFLOAT> value;
    std::vector<FAUSTFLOAT*> zones;
};
