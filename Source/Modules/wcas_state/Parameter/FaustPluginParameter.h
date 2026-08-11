/*
 *  FaustPluginParameter.h
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    /**
     *  Wraps a ParameterReal pointer to work with JUCE
     */
    class FaustPluginParameter : public AudioProcessorParameterWithID
    {
    public:
        enum Mapping { LINEAR = 1,
            LOGARITHMIC,
            STEPPED,
            SKEW03,
            SKEW05 };
        enum Type { REAL = 0,
            CHOICE = 1 };
        enum ModType { UNSIGNED = 0,
            SIGNED };

        bool automatable { false }, modulatable { false }, persistent { false };

        FaustPluginParameter (String id, UndoManager* undoManager)
            : AudioProcessorParameterWithID (ParameterID { id, 1 }, {}), undoManager (undoManager), lastTriggeredVoiceId (-1), mouseDownState ({ 0, 0, 0, 0, 0 }), modId0 (0), modId1 (0), valueNormalized (0), modAmount0 (0), modAmount1 (0), modulatedValueNormalized (0), numSteps (0), performingGesture (false), defaultValue (0), stringConversion (ValueStringConversion<float>::Type::FLOAT0), initialised (false)
        {
            // initialise
            setMapping (Mapping::LINEAR, 0, 1);
        }

        // Called by the host to find out the value of this parameter.
        float getValue() const override
        {
            return getValueNormalized();
        }

        // The host will call this method to change the value of one of the filter's parameters.
        void setValue (float newValue) override
        {
            valueNormalized = jlimit (0.0f, 1.0f, newValue);
        }

        // Sends a signal to the host to tell it that the user is about to start changing this parameter. More...
        void beginChangeGesture()
        {
            AudioProcessorParameterWithID::beginChangeGesture();
            performingGesture = true;
            undoManager->beginNewTransaction();
            mouseDownState = { getValueNormalized(), getModId (0), getModAmount (0), getModId (1), getModAmount (1) };
        }

        // Tells the host that the user has finished changing this parameter. More...
        void endChangeGesture()
        {
            commitStateChanges();
            AudioProcessorParameterWithID::endChangeGesture();
            performingGesture = false;
        }

        void commitStateChanges()
        {
            if (getValueNormalized() != mouseDownState.valueNormalized)
            {
                auto action = new SetParameterAction (*this, mouseDownState.valueNormalized, getValueNormalized());
                undoManager->perform (action, String (getName (100)) + ": " + String (getValueDenormalized()));
            }
            if (getModId (0) != mouseDownState.modId0 || getModAmount (0) != mouseDownState.modAmount0)
            {
                setModulationUndoable (0, mouseDownState.modId0, mouseDownState.modAmount0, getModId (0), getModAmount (0));
            }
            if (getModId (1) != mouseDownState.modId1 || getModAmount (1) != mouseDownState.modAmount1)
            {
                setModulationUndoable (1, mouseDownState.modId1, mouseDownState.modAmount1, getModId (1), getModAmount (1));
            }
        }

        // This should return the default value for this parameter. More...
        float getDefaultValue() const override
        {
            return normalize (defaultValue);
        }

        // Returns the name to display for this parameter, which should be made to fit within the given string length.
        String getName (int maximumStringLength) const override
        {
            // use id as name for now
            String id = getId();
            return id.substring (0, maximumStringLength);
        }

        // Some parameters may be able to return a label string for their units.
        String getLabel() const override
        {
            return stringConversion.getUnit();
        }

        // Returns the number of discrete interval steps that this parameter's range should be quantised into.
        int getNumSteps() const override
        {
            return numSteps;
        }

        // Returns a textual version of the supplied normalised parameter value.
        String getText (float value, int) const override
        {
            return stringConversion.convert (denormalize (jlimit (0.0f, 1.0f, value)));
        }

        // Parse a string and return a normalised 0-1 value (JUCE contract).
        float getValueForText (const String& text) const override
        {
            return normalize (mapping.snapToLegalValue (stringConversion.convert (text)));
        }

        // This can be overridden to tell the host that this parameter operates in the reverse direction.
        // virtual bool 	isOrientationInverted () const override;

        // Returns true if the host can automate this parameter.
        bool isAutomatable() const override
        {
            return automatable;
        }

        // Should return true if this parameter is a "meta" parameter.
        bool isMetaParameter() const override
        {
            return false;
        }

        // Returns the parameter's category. Not overridden at this point
        //virtual Category 	getCategory () const override;

        // Returns the index of this parameter in its parent processor's parameter list.
        // int 	getParameterIndex () const noexcept

        String getId() const
        {
            return this->paramID;
        }

        String getUnitLabel() const
        {
            return this->label;
        }

        String getValueAsString() const
        {
            return stringConversion.convert (denormalize (getValue()));
        }

        float getValueModulated() const
        {
            return modulatedValueNormalized.load();
        }

        float getValueNormalized() const
        {
            return valueNormalized;
        }

        float getValueDenormalized() const
        {
            return mapping.convertFrom0to1 (valueNormalized.load());
        }

        void setValueNormalized (float value)
        {
            setValueNotifyingHost (jlimit (0.0f, 1.0f, value));
        }

        void setValueDenormalized (float denormalizedValue)
        {
            setValueNotifyingHost (normalize (mapping.snapToLegalValue (denormalizedValue)));
        }

        void setValueAsString (String valueString)
        {
            setValueDenormalized (stringConversion.convert (valueString));
        }

        void setModulation (int slot, int mod_id, float amount)
        {
            setModId (slot, mod_id);
            setModAmount (slot, amount);
        }

        void setModulationUndoable (int slot, int oldModId, float oldModAmount, int newModId, float newModAmount)
        {
            auto action = new SetModulationAction (this, slot, oldModId, oldModAmount, newModId, newModAmount);
            String acName = "SetModulation " + String (getName (100)) + " " + String (slot) + " " + String (newModId) + " " + String (newModAmount);
            undoManager->perform (action, acName);
        }

        void deleteModulation (int slot)
        {
            setModId (slot, 0);
            setModAmount (slot, 0);
        }

        bool hasModulation()
        {
            return modId0 > 0 || modId1 > 0;
        }

        float normalize (float value) const
        {
            return mapping.convertTo0to1 (value);
        }

        float denormalize (float value) const
        {
            return mapping.convertFrom0to1 (value);
        }

        void restoreDefault()
        {
            valueNormalized.store (mapping.convertTo0to1 (defaultValue));
        }

        void clearModulations()
        {
            modId0 = modId1 = 0;
            modAmount0 = modAmount1 = 0;
        }

        /**
         * Creates a normalisable range based on a few enum type suggestions.
         * @param min The minimum of the range.
         * @param max The maximum of the range.
         * @param mappingType Defines the algorithm used.
         * @return
         */
        virtual NormalisableRange<float> createNormalisableRange (float min, float max, Mapping mappingType)
        {
            switch (mappingType)
            {
                case LINEAR:
                    return NormalisableRange<float> (min, max);
                case LOGARITHMIC:
                {
                    auto normalize = [] (float min, float max, float value) -> float { return clamp<float> (log (value / min) / log (max / min), 0.0f, 1.0f); };
                    auto denormalize = [] (float min, float max, float valueNorm) -> float { return clamp<float> (exp (log (min) + (valueNorm * log (max / min))), min, max); };
                    return NormalisableRange<float> (min, max, denormalize, normalize, nullptr);
                }
                case STEPPED:
                {
                    auto normalize = [] (float min, float max, float value) -> float {
                        auto stepSize = 1.f / (max - min + 1);
                        return (value - min) * stepSize;
                    };
                    auto denormalize = [] (float min, float max, float valueNorm) -> float {
                        auto v = std::max (0.0f, std::min (valueNorm, 0.99f));
                        auto stepSize = 1.f / (max - min + 1);
                        return roundToIntAccurate (min + std::floor (v / stepSize));
                    };
                    auto step = [] (float min, float max, float value) -> float {
                        return std::round (std::max (min, std::min (max, value)));
                    };
                    return NormalisableRange<float> (min, max, denormalize, normalize, step);
                }
                case SKEW03:
                    return NormalisableRange<float> (min, max, 0, .3f);
                case SKEW05:
                    return NormalisableRange<float> (min, max, 0, .5f);
                default:
                    return NormalisableRange<float>();
            }
        }

        void setModId (int slot, int id)
        {
            if (slot == 0)
                modId0.store (id);
            else if (slot == 1)
                modId1.store (id);
            // this happens if you use an invalid slot number
            else
            {
                jassert (false);
            }
        }

        int getModId (int slot)
        {
            if (slot == 0)
                return modId0.load();
            else if (slot == 1)
                return modId1.load();
            // this happens if you use an invalid slot number
            else
            {
                jassert (false);
                return -1;
            }
        }

        void setModAmount (int slot, float amount)
        {
            if (slot == 0)
                return modAmount0.store (amount);
            else if (slot == 1)
                return modAmount1.store (amount);
            // this happens if you use an invalid slot number
            else
            {
                jassert (false);
            }
        }

        float getModAmount (int slot)
        {
            if (slot == 0)
                return modAmount0.load();
            else if (slot == 1)
                return modAmount1.load();
            // this happens if you use an invalid slot number
            else
            {
                jassert (false);
                return -1;
            }
        }

        void setMapping (Mapping mapType, FAUSTFLOAT min, FAUSTFLOAT max)
        {
            mapping = createNormalisableRange (min, max, mapType);
        }

        void setStringConversion (ValueStringConversion<float>::Type conversionType)
        {
            stringConversion = ValueStringConversion<float> (conversionType);
        }

        void setDefault (FAUSTFLOAT defaultValue)
        {
            this->defaultValue = defaultValue;
            mouseDownState.valueNormalized = defaultValue;
            restoreDefault();
        }

        /**
         * Update all registered Zones (places where faust keeps its parameter values)
         * Only call this from the audio thread to be safe!
         */
        void updateZones()
        {
            for (auto value : valueZones)
            {
                if (modulatable)
                    *value = valueNormalized.load();
                else
                    *value = denormalize (getValue());
            }
            for (auto modId : modId0Zones)
            {
                *modId = modId0.load();
            }
            for (auto modId : modId1Zones)
            {
                *modId = modId1.load();
            }
            for (auto modAmount : modAmount0Zones)
            {
                *modAmount = modAmount0.load();
            }
            for (auto modAmount : modAmount1Zones)
            {
                *modAmount = modAmount1.load();
            }

            if (lastTriggeredVoiceId < 0)
            {
                modulatedValueNormalized.store (valueNormalized.load());
            }
            else if (!bargraphZones.empty() && bargraphZones.size() > lastTriggeredVoiceId)
            {
                auto id = static_cast<unsigned long> (lastTriggeredVoiceId);
                modulatedValueNormalized.store (*bargraphZones.at (id));
            }
        }

        void clearZones()
        {
            valueZones.clear();
            modId0Zones.clear();
            modId1Zones.clear();
            modAmount0Zones.clear();
            modAmount1Zones.clear();
            bargraphZones.clear();
        }

        void addValueZone (FAUSTFLOAT* zone) { valueZones.push_back (zone); }
        void addModId0Zone (FAUSTFLOAT* zone) { modId0Zones.push_back (zone); }
        void addModId1Zone (FAUSTFLOAT* zone) { modId1Zones.push_back (zone); }
        void addModAmount0Zone (FAUSTFLOAT* zone) { modAmount0Zones.push_back (zone); }
        void addModAmount1Zone (FAUSTFLOAT* zone) { modAmount1Zones.push_back (zone); }
        void addBargraphZone (FAUSTFLOAT* zone) { bargraphZones.push_back (zone); }

        void linkModTypeParameters (std::vector<FaustPluginParameter*> modTypeParams)
        {
            modTypeParameters = modTypeParams;
        }

        ModType getModType (int modId)
        {
            if (modTypeParameters.size() != 4 || modId <= 0)
                return ModType::UNSIGNED;

            // 1: amp-left
            // 6: amp-right
            // 7: midi noteOn velocity / mpe strike
            // 8: midi modWheel / mpe timbre/slide
            // 9: midi pitchbend / mpe glide
            // 10: mpe aftertouch / mpe pressure
            // 11: midi noteOff velocity / mpe lift
            if (modId == 1 || modId == 6 || modId == 7 || modId == 8 || modId == 10 || modId == 11)
                return ModType::UNSIGNED;

            // 9: midi pitchbend / mpe glide
            if (modId == 9)
                return ModType::SIGNED;

            if (modId >= 2 && modId <= 5)
            { // selectable for modulators 2-5
                unsigned modIdMapped = static_cast<unsigned> (modId - 2);
                if (modIdMapped >= modTypeParameters.size() || modTypeParameters[modIdMapped] == nullptr)
                    return ModType::UNSIGNED;
                float value = modTypeParameters[modIdMapped]->getValue();
                int ivalue = static_cast<int> (value);
                return ivalue == 0 ? ModType::UNSIGNED : ModType::SIGNED;
            }

            return ModType::UNSIGNED;
        }

        void setLastTriggeredVoiceId (int id)
        {
            lastTriggeredVoiceId = id;
        }

        bool isInitialised()
        {
            return initialised;
        }

        void doneInitialising()
        {
            initialised = true;
        }

    private:
        struct State
        {
            State (float valueNormalized, int modId0, float modAmount0, int modId1, float modAmount1) : valueNormalized (valueNormalized), modAmount0 (modAmount0), modAmount1 (modAmount1), modId0 (modId0), modId1 (modId1) {}

            float valueNormalized, modAmount0, modAmount1;
            int modId0, modId1;
        };

        UndoManager* undoManager;
        int lastTriggeredVoiceId;
        State mouseDownState;
        std::atomic<int> modId0, modId1;
        std::atomic<float> valueNormalized, modAmount0, modAmount1;
        std::atomic<float> modulatedValueNormalized;
        int numSteps;
        bool performingGesture;
        std::vector<FAUSTFLOAT*> valueZones, modId0Zones, modId1Zones,
            modAmount0Zones, modAmount1Zones, bargraphZones;
        FAUSTFLOAT defaultValue;
        NormalisableRange<float> mapping;
        ValueStringConversion<float> stringConversion;
        std::vector<FaustPluginParameter*> modTypeParameters;
        bool initialised;
    };

}
