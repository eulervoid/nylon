/*
 *  AdsrEditorBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class AdsrEditorBuilder : public BaseBuilder
    {
    public:
        AdsrEditorBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a AdsrEditorBuilder component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto modIdx = wcas::json::getInt (json, "modIdx");
            return new wcas::AdsrEditor (base.get(), modIdx);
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

            if (idString == "backgroundMarkerColourId")
                return AdsrEditor::ColourIds::backgroundMarkerColourId;
            else if (idString == "thickness")
                return AdsrEditor::SizeIds::thickness;
            else if (idString == "handle")
                return AdsrEditor::SizeIds::handle;
            else
                return 0;
        }
    };
}
