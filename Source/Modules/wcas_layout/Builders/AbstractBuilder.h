/*
 *  AbstractBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Base;

    class AbstractBuilder
    {
    public:
        AbstractBuilder (ObservableTimer& uiTimer)
            : uiTimer (uiTimer) {

              };

        /**
         * Virtual destructor.
         */
        virtual ~AbstractBuilder() = default;

        /**
         * Implement this to create your own builder
         * @param json The json object that represents the type to be build.
         * @return A pointer to the build component.
         */
        virtual wcas::Base* build (Json& json) = 0;

    protected:
        /**
         * Reads the colour property.
         * Each colourID is transformed to the int defined by its specific enum.
         * @param json The object to read the property from
         * @return A map of ids and colours.
         */
        std::map<int, juce::Colour> getColours (Json& json)
        {
            std::map<int, juce::Colour> colours;

            auto jsonColours = json["colours"];
            if (jsonColours.is_null() || !jsonColours.is_array())
                return colours;

            for (auto jsonColour : jsonColours)
            {
                if (!jsonColour.is_array() || jsonColour.size() != 2)
                    continue;

                colours.emplace (idFromString (jsonColour.at (0).get<std::string>()), wcas::colourFromString (jsonColour.at (1).get<std::string>()));
            }

            return colours;
        }

        Label::FontType getFontType (Json& from, const String& propertyName, Label::FontType defaultReturn)
        {
            auto& jsonFont = from[propertyName.toStdString()];
            if (jsonFont.is_null() || !jsonFont.is_string())
                return defaultReturn;

            wcas::Label::FontType fontType;
            if (jsonFont == "regular")
                fontType = wcas::Label::regular;
            else if (jsonFont == "bold")
                fontType = wcas::Label::bold;
            else
                fontType = defaultReturn;

            return fontType;
        }

        /**
         * Reads the size property.
         * Each sizeID is transformed to the int defined by its specific enum.
         * @param json The object to read the property from
         * @return A map of ids and values.
         */
        std::map<int, var> getSizes (Json& json)
        {
            std::map<int, var> sizes;

            auto& jsonSizes = json["sizes"];
            if (jsonSizes.is_null() || !jsonSizes.is_array())
                return sizes;

            for (auto&& jsonSize : jsonSizes)
            {
                if (!jsonSize.is_array() || jsonSize.size() != 2)
                    continue;

                // convert all values to var compatible types, so we can save them in a components properties.
                var value;
                auto jsonValue = jsonSize.at (1);
                if (jsonValue.is_number())
                    value = jsonValue.get<float>();
                else if (jsonValue.is_array())
                {
                    auto v = jsonValue.get<std::vector<float>>();
                    value = Array<var> (v.data(), static_cast<int> (v.size()));
                }
                else
                    continue;

                sizes.emplace (idFromString (jsonSize.at (0).get<std::string>()), value);
            }

            return sizes;
        }

        /**
         * Used to convert an idString to a colourID, sizeID, etc.
         * Each class is able to decode its own supported types to enums/integers.
         * Each enum should have a unique integer assigned to it.
         * @param idString The colourID, sizeID, etc.
         * @return The value defined by their respective ID enums.
         */
        virtual int idFromString (const String& idString)
        {
            return 0;
        };

    protected:
        ObservableTimer& uiTimer;
    };
}
