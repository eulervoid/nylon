/*
 *  TextfieldBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class TextfieldBuilder : public BaseBuilder
    {
    public:
        TextfieldBuilder (ObservableTimer& uiTimer)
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
            auto text = wcas::json::getString (json, "text");
            auto defaultText = wcas::json::getString (json, "default");
            auto isPassword = wcas::json::getBool (json, "isPassword", false);
            auto uiParameterId = wcas::json::getString (json, "uiParameterId", "");
            auto align = wcas::json::getAlign (json, "align", Justification::left);
            auto readOnly = wcas::json::getBool (json, "isReadOnly", false);
            auto multiline = wcas::json::getBool (json, "isMultiline", false);
            auto maxChars = wcas::json::getInt (json, "maxChars", -1);
            auto* textfield = new wcas::Textfield (base.get(), text, defaultText, isPassword, uiParameterId, align, readOnly, multiline, maxChars);
            textfield->setClickable (true);
            return textfield;
        }

        /**
         * See AbstractBuilder for documentation.
         * @param idString
         * @return
         */
        int idFromString (const String& idString) override
        {
            if (idString == "textColourId")
                return TextEditor::ColourIds::textColourId;
            else if (idString == "bgRegularColourId")
                return Textfield::ColourIds::bgRegularColourId;
            else if (idString == "bgFocusedColourId")
                return Textfield::ColourIds::bgFocusedColourId;
            else if (idString == "borderRegularColourId")
                return Textfield::ColourIds::borderRegularColourId;
            else if (idString == "borderFocusedColourId")
                return Textfield::ColourIds::borderFocusedColourId;
            else if (idString == "defaultColourId")
                return Textfield::ColourIds::defaultColourId;
            else if (idString == "caretColourId")
                return CaretComponent::caretColourId;
            else if (idString == "border")
                return Textfield::SizeIds::border;
            else if (idString == "fontSize")
                return Textfield::SizeIds::fontSize;
            else
                return BaseBuilder::idFromString (idString);
        }
    };

}
