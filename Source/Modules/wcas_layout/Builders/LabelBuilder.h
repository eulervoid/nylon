/*
 *  LabelBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class LabelBuilder : public BaseBuilder
    {
    public:
        LabelBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Label component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto uiParameterId = wcas::json::getString (json, "uiParameterId");
            auto label = wcas::json::getString (json, "label");
            auto align = wcas::json::getAlign (json, "align");
            auto upperCase = wcas::json::getBool (json, "upperCase", false);
            auto autoResize = wcas::json::getBool (json, "autoResize", false);
            auto hideAfterMs = wcas::json::getInt (json, "hideAfterMs", 0);
            auto wantsFocus = wcas::json::getBool (json, "wantsFocus", false);
            auto suffix = wcas::json::getString (json, "suffix", "");
            auto fontType = getFontType (json, "fontType", Label::regular);

            auto* newLabel = new wcas::Label (base.get(), uiParameterId, label, align, upperCase, autoResize, hideAfterMs);
            newLabel->setWantsKeyboardFocus (wantsFocus);
            newLabel->setFontType (fontType);
            newLabel->setSuffix (suffix);

            return newLabel;
        }

    protected:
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
            else if (idString == "textInactiveColourId")
                return wcas::Label::ColourIds::textInactiveColourId;
            else if (idString == "fontSize")
                return wcas::Label::SizeIds::fontSize;
            else if (idString == "kerning")
                return wcas::Label::SizeIds::kerning;
            else
                return 0;
        }
    };
}
