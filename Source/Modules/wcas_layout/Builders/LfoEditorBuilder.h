/*
 *  LfoEditorBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class LfoEditorBuilder : public BaseBuilder
    {
    public:
        LfoEditorBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a LfoEditorBuilder component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto modIdx = wcas::json::getInt (json, "modIdx");
            return new wcas::LfoEditor (base.get(), modIdx);
        }

    protected:
        /**
         * See AbstractBuilder for documentation.
         * @param idString
         * @return
         */
        virtual int idFromString (const String& idString) override
        {
            int id = BaseBuilder::idFromString (idString);
            if (id > 0)
                return id;

            if (idString == "backgroundMarkerColourId")
                return LfoEditor::ColourIds::backgroundMarkerColourId;
            else if (idString == "pathColourId")
                return LfoEditor::ColourIds::pathColourId;
            else if (idString == "thickness")
                return LfoEditor::SizeIds::thickness;
            else if (idString == "handle")
                return LfoEditor::SizeIds::handle;
            else
                return 0;
        }
    };
}
