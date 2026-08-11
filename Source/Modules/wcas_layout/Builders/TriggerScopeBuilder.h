/*
 *  TriggerScopeBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class TriggeredScopeBuilder : public BaseBuilder
    {
    public:
        TriggeredScopeBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a TriggerScope component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            return new wcas::TriggeredScope (base.get());
        }

    protected:
        /**
         * See AbstractBuilder for documentation.
         * @param idString
         * @return
         */
        int idFromString (const String& idString) override
        {
            if (idString == "lineColourId")
                return TriggeredScope::ColourIds::lineColourId;
            if (idString == "traceColourId")
                return TriggeredScope::ColourIds::traceColourId;
            else
                return BaseBuilder::idFromString (idString);
        }
    };
}
