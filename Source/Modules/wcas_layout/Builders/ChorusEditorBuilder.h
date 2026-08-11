/*
 *  ChorusEditorBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ChorusEditorBuilder : public BaseBuilder
    {
    public:
        ChorusEditorBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a ChorusEditorBuilder component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            return new wcas::ChorusEditor (base.get());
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
                return ChorusEditor::ColourIds::backgroundMarkerColourId;
            else if (idString == "pathColourId")
                return ChorusEditor::ColourIds::pathColourId;
            else if (idString == "thickness")
                return ChorusEditor::SizeIds::thickness;
            else if (idString == "handle")
                return ChorusEditor::SizeIds::handle;
            else
                return 0;
        }
    };
}
