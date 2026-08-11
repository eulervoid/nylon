/*
 *  ModulationReader.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ModulationReader : public AbstractGlobalDataReader
    {
    public:
        /**
         * Reads colours and mpe icons froms the globals property.
         * They don't fit anywhere else so this seemed like a good idea.
         * @param jsonModulation
         */
        void read (const Json& jsonModulation) override
        {
            // read colours
            auto& jsonColours = jsonModulation["colours"];
            if (!jsonColours.is_null())
            {
                for (auto&& jsonColour : jsonColours)
                {
                    if (!jsonColour.is_array() || jsonColour.size() != 2)
                        continue;

                    colours.emplace (idFromString (jsonColour.at (0).get<std::string>()), wcas::colourFromString (jsonColour.at (1).get<std::string>()));
                }
            }
            else
                DBG ("Unable to find colours property in global/modulation object.");

            // read mpeIcons
            auto& jsonMpeIcons = jsonModulation["mpeIcons"];
            if (!jsonMpeIcons.is_null())
            {
                auto stdStringIcon = jsonMpeIcons.get<std::vector<std::string>>();
                std::vector<String> juceStringIcons;
                for (const auto& s : stdStringIcon)
                    juceStringIcons.emplace_back (s);
                mpeIcons = juceStringIcons;
            }
            else
                DBG ("Unable to find mpeIcons property in global/modulation object.");
        }

        std::unordered_map<int, juce::Colour>& getColours()
        {
            return colours;
        };

        std::vector<String>& getMpeIcons()
        {
            return mpeIcons;
        }

    private:
        /**
         *
         * @param idString
         * @return
         */
        int idFromString (const String& idString)
        {
            if (idString == "modulator1LightId")
                return Layout::ColourIds::modulator1LightId;
            else if (idString == "modulator1DarkId")
                return Layout::ColourIds::modulator1DarkId;
            else if (idString == "modulator2LightId")
                return Layout::ColourIds::modulator2LightId;
            else if (idString == "modulator2DarkId")
                return Layout::ColourIds::modulator2DarkId;
            else if (idString == "modulator3LightId")
                return Layout::ColourIds::modulator3LightId;
            else if (idString == "modulator3DarkId")
                return Layout::ColourIds::modulator3DarkId;
            else if (idString == "modulator4LightId")
                return Layout::ColourIds::modulator4LightId;
            else if (idString == "modulator4DarkId")
                return Layout::ColourIds::modulator4DarkId;
            else if (idString == "modulator5LightId")
                return Layout::ColourIds::modulator5LightId;
            else if (idString == "modulator5DarkId")
                return Layout::ColourIds::modulator5DarkId;
            else if (idString == "modulator6LightId")
                return Layout::ColourIds::modulator6LightId;
            else if (idString == "modulator6DarkId")
                return Layout::ColourIds::modulator6DarkId;
            else if (idString == "mpeLightId")
                return Layout::ColourIds::mpeLightId;
            else if (idString == "mpeDarkId")
                return Layout::ColourIds::mpeDarkId;
            else
                return 0;
        }

    private:
        std::unordered_map<int, juce::Colour> colours;
        std::vector<String> mpeIcons;
    };

}
