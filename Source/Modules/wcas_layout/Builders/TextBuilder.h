/*
 *  TextBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class TextBuilder
        : public BaseBuilder
    {
    public:
        explicit TextBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Button component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto text = wcas::json::getString (json, "text");
            auto uiParameterId = wcas::json::getString (json, "uiParameterId", "");
            auto suffix = wcas::json::getString (json, "suffix", "");
            auto justification = wcas::json::getAlign (json, "align");
            auto t = new wcas::Text (base.get(), text, uiParameterId, justification);
            t->setSuffix (suffix);
            return t;
        }

        /**
         * See AbstractBuilder for documentation.
         * @param idString
         * @return
         */
        int idFromString (const String& idString) override
        {
            if (idString == "textColourId")
                return juce::Label::ColourIds::textColourId;
            else if (idString == "textInactiveColourId")
                return wcas::Label::ColourIds::textInactiveColourId;
            else if (idString == "fontSize")
                return Text::SizeIds::fontSize;
            else if (idString == "kerning")
                return Text::SizeIds::kerning;
            else
                return BaseBuilder::idFromString (idString);
        }
    };
}
