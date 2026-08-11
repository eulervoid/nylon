/*
 *  ModulatorIconBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ModulatorIconBuilder : public BaseBuilder
    {
    public:
        ModulatorIconBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Base component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto iconFileNames = wcas::json::getStringVector (json, "iconFiles");
            auto parameterId = wcas::json::getString (json, "parameterId", "");
            return new wcas::ModulatorIcon (base.get(), parameterId, iconFileNames);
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

            if (idString == "fontColourId")
                return ModulatorIcon::ColourIds::fontColourId;
            else if (idString == "unfinishedColourId")
                return ModulatorIcon::ColourIds::unfinishedColourId;
            else if (idString == "progressColourId")
                return ModulatorIcon::ColourIds::progressColourId;
            else if (idString == "thickness")
                return ModulatorIcon::SizeIds::thickness;
            else if (idString == "fontSize")
                return ModulatorIcon::SizeIds::fontSize;
            else
                return 0;
        }
    };
}
