/*
 *  IconChoiceBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class IconChoiceBuilder : public BaseBuilder
    {
    public:
        explicit IconChoiceBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Button component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto parameterId = wcas::json::getString (json, "parameterId", "");
            auto uiParameterId = wcas::json::getString (json, "uiParameterId", "");
            auto iconFileNames = wcas::json::getStringVector (json, "iconFiles");
            auto align = wcas::json::getAlign (json, "align");
            auto dragId = wcas::json::getInt (json, "dragId");
            auto* iconChoice = new wcas::IconChoice (base.get(), parameterId, uiParameterId, iconFileNames, align, dragId);
            wcas::traits::nameable::readProperties (iconChoice, json, iconChoice);
            return iconChoice;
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

            if (idString == "strokeColourId")
                return wcas::IconChoice::ColourIds::strokeColourId;
            else if (idString == "fillColourId")
                return wcas::IconChoice::ColourIds::fillColourId;
            else if (idString == "dragColourId")
                return wcas::IconChoice::ColourIds::dragColourId;
            else if (idString == "stroke")
                return wcas::IconChoice::SizeIds::stroke;
            else
                return wcas::traits::nameable::idFromString (idString);
        }
    };
}
