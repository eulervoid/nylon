/*
 *  ButtonBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ButtonBuilder : public BaseBuilder
    {
    public:
        explicit ButtonBuilder (ObservableTimer& uiTimer)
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
            auto parameterId = wcas::json::getString (json, "parameterId", "");
            auto uiParameterId = wcas::json::getString (json, "uiParameterId", "");
            auto text = wcas::json::getString (json, "text", "");
            auto iconFileName = wcas::json::getString (json, "iconFile");
            auto isOn = wcas::json::getBool (json, "isOn", false);
            auto active = wcas::json::getBool (json, "active", true);
            auto toggle = wcas::json::getBool (json, "toggle");
            auto textAlign = wcas::json::getAlign (json, "textAlign");
            auto iconAlign = wcas::json::getAlign (json, "iconAlign");
            auto upperCase = wcas::json::getBool (json, "upperCase", false);
            auto fontType = getFontType (json, "fontType", Label::regular);
            auto* button = new wcas::Button (base.get(), parameterId, uiParameterId, isOn, active, toggle, upperCase);

            button->setText (text, textAlign);
            button->setIcon (iconFileName, iconAlign);
            button->setFontType (fontType);
            wcas::traits::nameable::readProperties (button, json, button);
            return button;
        }

        /**
         * See AbstractBuilder for documentation.
         * @param idString
         * @return
         */
        int idFromString (const String& idString) override
        {
            if (idString == "outlineActiveColourId")
                return wcas::Button::ColourIds::outlineActiveColourId;
            else if (idString == "outlineInactiveColourId")
                return wcas::Button::ColourIds::outlineInactiveColourId;
            else if (idString == "fillActiveColourId")
                return wcas::Button::ColourIds::fillActiveColourId;
            else if (idString == "fillInactiveColourId")
                return wcas::Button::ColourIds::fillInactiveColourId;
            else if (idString == "bgOnColourId")
                return wcas::Button::bgOnColourId;
            else if (idString == "bgOffColourId")
                return wcas::Button::bgOffColourId;
            else if (idString == "borderOnColourId")
                return wcas::Button::borderOnColourId;
            else if (idString == "borderOffColourId")
                return wcas::Button::borderOffColourId;
            else if (idString == "textColourId")
                return juce::Label::ColourIds::textColourId;
            else if (idString == "textInactiveColourId")
                return wcas::Label::ColourIds::textInactiveColourId;
            else if (idString == "fontSize")
                return wcas::Label::SizeIds::fontSize;
            else if (idString == "stroke")
                return wcas::Button::SizeIds::stroke;
            else if (idString == "kerning")
                return wcas::Label::SizeIds::kerning;
            else
            {
                auto bbId = BaseBuilder::idFromString (idString);
                if (bbId == 0)
                    return wcas::traits::nameable::idFromString (idString);
                else
                    return bbId;
            }
        }
    };

}
