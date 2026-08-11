/*
 *  TextChoiceBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class TextChoiceBuilder : public BaseBuilder
    {
    public:
        TextChoiceBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Button component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto parameterId = wcas::json::getString (json, "parameterId", "");
            auto uiParameterId = wcas::json::getString (json, "uiParameterId", "");
            auto options = wcas::json::getStringVector (json, "options");
            auto align = wcas::json::getAlign (json, "align");
            auto* textChoice = new wcas::TextChoice (base.get(), parameterId, uiParameterId, options, align);
            wcas::traits::nameable::readProperties (textChoice, json, textChoice);
            return textChoice;
        }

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

            if (idString == "textColourId")
                return juce::Label::ColourIds::textColourId;
            else if (idString == "fontSize")
                return wcas::TextChoice::SizeIds::fontSize;
            else
                return wcas::traits::nameable::idFromString (idString);
        }
    };
}
