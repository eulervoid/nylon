/*
 *  KnobBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class KnobBuilder : public BaseBuilder
    {
    public:
        KnobBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Knob component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto parameterId = wcas::json::getString (json, "parameterId");
            auto uiParameterId = wcas::json::getString (json, "uiParameterId");
            auto style = static_cast<Knob::Type> (idFromString (wcas::json::getString (json, "style", "rotary")));
            auto numberOfTicks = wcas::json::getInt (json, "numberOfTicks", 0);
            auto modulatable = wcas::json::getBool (json, "modulatable");
            auto excludeModIds = wcas::json::getIntVector (json, "excludeModIds");
            auto* knob = new Knob (base.get(), parameterId, uiParameterId, style, numberOfTicks, modulatable, excludeModIds);
            wcas::traits::nameable::readProperties (knob, json, knob);
            wcas::traits::editable::readProperties (knob, json, knob);
            return knob;
        }

        /**
         * See AbstractBuilder for documentation.
         * @param idString
         * @return
         */
        int idFromString (const String& idString) override
        {
            int id = BaseBuilder::idFromString (idString);
            if (id > 0)
                return id;

            if (idString == "rotarySliderOutlineColourId")
                return juce::Slider::ColourIds::rotarySliderOutlineColourId;
            else if (idString == "rotarySliderFillColourId")
                return juce::Slider::ColourIds::rotarySliderFillColourId;
            else if (idString == "thickness")
                return Knob::SizeIds::thickness;
            else if (idString == "rotary")
                return Knob::Type::rotary;
            else if (idString == "rotaryCentered")
                return Knob::Type::rotaryCentered;
            else if (idString == "faderVertical")
                return Knob::Type::faderVertical;
            else if (idString == "faderVerticalWithHandle")
                return Knob::Type::faderVerticalWithHandle;
            else if (idString == "faderHorizontal")
                return Knob::Type::faderHorizontal;
            else if (idString == "faderHorizontalWithHandle")
                return Knob::Type::faderHorizontalWithHandle;
            else
            {
                auto nameableId = wcas::traits::nameable::idFromString (idString);
                if (nameableId)
                    return nameableId;
                else
                    return wcas::traits::editable::idFromString (idString);
            }
        }
    };
}
