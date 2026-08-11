/*
 *  ValueLabelBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ValueLabelBuilder : public BaseBuilder
    {
    public:
        ValueLabelBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a ValueLabel component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto parameterId = wcas::json::getString (json, "parameterId", "");
            auto uiParameterId = wcas::json::getString (json, "uiParameterId", "");
            auto align = wcas::json::getAlign (json, "align");
            auto* valueLabel = new wcas::ValueLabel (base.get(), parameterId, uiParameterId, align);
            wcas::traits::nameable::readProperties (valueLabel, json, valueLabel);
            wcas::traits::editable::readProperties (valueLabel, json, valueLabel);
            return valueLabel;
        }

    protected:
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

            if (idString == "textColourId")
                return juce::Label::ColourIds::textColourId;
            else if (idString == "nameColourId")
                return Nameable::nameColourId;
            else if (idString == "nameHighlightedColourId")
                return Nameable::nameHighlightedColourId;
            else if (idString == "fontSize")
                return wcas::ValueLabel::SizeIds::fontSize;
            else if (idString == "nameSize")
                return wcas::Nameable::SizeIds::fontSize;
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
