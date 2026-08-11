/*
 *  OscilloscopeBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class OscilloscopeBuilder : public BaseBuilder
    {
    public:
        OscilloscopeBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Oscilloscope component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            return new wcas::Oscilloscope (base.get());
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

            return 0;
        }
    };
}
