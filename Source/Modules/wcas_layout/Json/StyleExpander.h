/*
 *  StyleExpander.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    /**
     * A Wrapper for saving styles.
     */
    struct JsonStyle
    {
        JsonStyle() = default;
        JsonStyle (Json colours, Json sizes) : colours (colours),
                                               sizes (sizes)
        {
        }

        Json colours, sizes;
    };

    class StyleExpander
    {
    public:
        /**
         * Parse the json layout file and replace all style elements into the actual layout
         * @param jsonApp
         */
        void parse (Json& jsonApp)
        {
            styles = findStyles (jsonApp);

            auto& jsonLayout = jsonApp["layout"];
            if (jsonLayout.is_null() || !jsonLayout.is_object())
            {
                DBG ("Unable to find layout property in main object.");
                return;
            }

            expand (jsonLayout);
        }

    private:
        /**
         * Reads the style propery from a json file and converts it to a map.
         * @param jsonApp The json layout file
         * @return A map of style IDs and their JsonStyle
         */
        std::map<std::string, JsonStyle> findStyles (const Json& jsonApp)
        {
            std::map<std::string, JsonStyle> styleMap {};

            auto jsonStyles = jsonApp["styles"];
            if (jsonStyles.is_null() || !jsonStyles.is_array())
            {
                DBG ("Unable to find styles property in main object.");
                return styleMap;
            }

            for (auto jsonStyle : jsonStyles)
            {
                auto styleId = jsonStyle["styleId"];
                if (styleId.is_null() || !styleId.is_string())
                    continue;

                styleMap.insert (std::make_pair (styleId.get<std::string>(), JsonStyle { jsonStyle["colours"], jsonStyle["sizes"] }));
            }

            return styleMap;
        }

        /**
         * Inject the style into the json object with the corresponding styleID.
         * @param json
         */
        void expand (Json& json)
        {
            auto styleId = getStyleId (json);
            if (styles.count (styleId))
                inject (styles[styleId], json);

            auto& elementTemplate = json["element"];
            if (!elementTemplate.is_null())
                expand (elementTemplate);

            auto& children = json["children"];
            if (!children.is_null())
                for (auto& child : children)
                    expand (child);
        }

        /**
         * Gets the styleID of an object. If only an ID is specified it is used as a styleID
         * @param json
         * @return
         */
        std::string getStyleId (Json json)
        {
            std::string id;
            auto styleId = json["styleId"];
            if (!styleId.is_null() && styleId.is_string())
            {
                id = styleId.get<std::string>();
            }
            else
            {
                auto jsonId = json["id"];
                if (!jsonId.is_null() && jsonId.is_string())
                    id = jsonId.get<std::string>();
            }

            return id;
        }

        /**
         * Inject new style properties into a json object.
         * @param style
         * @param into
         */
        void inject (JsonStyle style, Json& into)
        {
            if (!style.colours.is_null() && style.colours.is_array())
                into.emplace ("colours", style.colours);

            if (!style.sizes.is_null() && style.sizes.is_array())
                into.emplace ("sizes", style.sizes);
        }

    private:
        std::map<std::string, JsonStyle> styles;
    };

}
