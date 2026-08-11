/*
 *  BaseBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class BaseBuilder : public AbstractBuilder
    {
    public:
        BaseBuilder (ObservableTimer& uiTimer)
            : AbstractBuilder (uiTimer)
        {
        }

        /**
         * Building a Base component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        Base* build (Json& json) override
        {
            auto id = wcas::json::getString (json, "id");
            auto size = wcas::json::getFloatPair (json, "size");
            auto padding = wcas::json::getFoursidedSize (json, "padding");
            auto anchor = wcas::json::getAnchor (json, "anchor");
            auto visible = wcas::json::getBool (json, "visible");
            auto group = wcas::json::getString (json, "group");
            auto parameterGroup = wcas::json::getString (json, "parameterGroup");
            auto clickable = wcas::json::getBool (json, "clickable", true);
            auto tooltip = wcas::json::getString (json, "tooltip", "");
            auto ignoreAutoVisibility = wcas::json::getBool (json, "ignoreAutoVisibility", true);
            auto base = new Base (uiTimer, id, parameterGroup, size[0], size[1], padding, anchor, clickable, tooltip);

            base->setVisible (visible);
            base->setIgnoreAutoVisibility (ignoreAutoVisibility);

            // set colours in juce component
            for (auto& c : getColours (json))
                base->setColour (c.first, c.second);

            // store sizes in juce components properties.
            for (auto& s : getSizes (json))
                base->getProperties().set (Identifier (String (s.first)), s.second);

            // save groupname as a component property
            base->getProperties().set (Identifier ("group"), var (group));

            return base;
        }

    protected:
        /**
         *
         * @param idString
         * @return
         */
        int idFromString (const String& idString) override
        {
            if (idString == "backgroundColourId")
                return Base::ColourIds::backgroundColourId;
            else if (idString == "backgroundHighlightedColourId")
                return Base::ColourIds::backgroundHighlightedColourId;
            else if (idString == "overlayColourId")
                return Base::ColourIds::overlayColourId;
            else if (idString == "outlineColourId")
                return Base::ColourIds::outlineColourId;
            else if (idString == "border")
                return Base::SizeIds::border;
            else if (idString == "cornerRadius")
                return Base::SizeIds::cornerRadius;
            else
                return 0;
        }
    };
}
