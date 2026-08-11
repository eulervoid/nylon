/*
 *  ConstantExpander.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ConstantExpander
    {
    public:
        /**
         * Parse the json layout file and replace all constants
         * @param jsonApp The json layout file.
         */
        void parse (Json& jsonApp)
        {
            constants = findConstants (jsonApp);

            for (auto* json : { &jsonApp["layout"], &jsonApp["globals"] })
            {
                if (json->is_null() || !json->is_object())
                {
                    DBG ("Unable to find layout property in main object.");
                    return;
                }

                expand (*json);
            }
        }

    private:
        /**
         * Creates a map of all constants defined in the json layout file.
         * @param jsonApp The json layout file.
         * @return A map of all constants.
         */
        std::map<std::string, Json> findConstants (const Json& jsonApp)
        {
            std::map<std::string, Json> constantMap {};

            auto jsonConstants = jsonApp["constants"];
            if (jsonConstants.is_null() || !jsonConstants.is_array())
            {
                DBG ("Unable to find constants property in main object.");
                return constantMap;
            }

            for (auto jsonConstant : jsonConstants)
            {
                auto name = jsonConstant.at (0).get<std::string>();
                auto value = jsonConstant.at (1);
                constantMap.insert (std::make_pair (name, value));
            }

            return constantMap;
        }

        /**
         * Replace all constants with their defined value.
         * @param json
         */
        void expand (Json& json)
        {
            if (json.is_string() && constants.count (json))
                json = constants[json.get<std::string>()];
            else if (json.is_array() || json.is_object())
                for (auto& e : json)
                    expand (e);
        }

    private:
        std::map<std::string, Json> constants;
    };
}
