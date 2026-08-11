/*
 *  IndicatorBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class IndicatorBuilder : public BaseBuilder
    {
    public:
        IndicatorBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building an Indicator component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto parameterId = wcas::json::getString (json, "parameterId", "");
            auto uiParameterId = wcas::json::getString (json, "uiParameterId", "");
            auto mode = getMode (json, Indicator::Mode::lamp);
            return new wcas::Indicator (base.get(), parameterId, uiParameterId, mode);
        }

        Indicator::Mode getMode (Json& from, const Indicator::Mode& defaultMode)
        {
            auto jsonMode = from["mode"];
            if (jsonMode == nullptr)
                return defaultMode;

            Indicator::Mode mode;
            if (jsonMode == "lamp")
                mode = Indicator::Mode::lamp;
            else if (jsonMode == "meter")
                mode = Indicator::Mode::meter;
            else
            {
                jassertfalse;
                DBG ("Unknown type of mode. Ignoring property. Was: " + jsonMode.get<std::string>());
                return defaultMode;
            }

            return mode;
        }

        /**
         * See AbstractBuilder for documentation.
         * @param idString
         * @return
         */
        int idFromString (const String& idString) override
        {
            if (idString == "indicatorLowColourId")
                return wcas::Indicator::indicatorLowColourId;
            else if (idString == "indicatorHighColourId")
                return wcas::Indicator::indicatorHighColourId;
            else if (idString == "backgroundColourId")
                return wcas::Indicator::backgroundColourId;
            else if (idString == "limitColourId")
                return wcas::Indicator::limitColourId;
            else
                return BaseBuilder::idFromString (idString);
        }
    };

}
