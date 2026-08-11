/*
 *  JsonExpander.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class JsonExpander
    {
    public:
        /**
         * Replaces templates, colours and constants into the actual layout in the json file.
         * @param jsonApp
         */
        void expand (Json& jsonApp)
        {
            templates (jsonApp);
            colours (jsonApp);
            constants (jsonApp);
        }

    private:
        /**
         * Replaces all templates.
         * @param jsonApp
         */
        void templates (Json& jsonApp)
        {
            TemplateExpander templateExpander;
            templateExpander.parse (jsonApp);
        }

        /**
         * Replaces all colours.
         * @param jsonApp
         */
        void colours (Json& jsonApp)
        {
            StyleExpander styleExpander;
            styleExpander.parse (jsonApp);
        }

        /**
         * Replaces all constants.
         * @param jsonApp
         */
        void constants (Json& jsonApp)
        {
            ConstantExpander constantExpander;
            constantExpander.parse (jsonApp);
        }
    };

}
