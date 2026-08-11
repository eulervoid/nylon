/*
 *  DelayEditorBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class DelayEditorBuilder : public BaseBuilder
    {
    public:
        DelayEditorBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a DelayEditorBuilder component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            return new wcas::DelayEditor (base.get());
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
                return DelayEditor::ColourIds::backgroundMarkerColourId;
            else if (idString == "pathColourId")
                return DelayEditor::ColourIds::pathColourId;
            else if (idString == "thickness")
                return DelayEditor::SizeIds::thickness;
            else if (idString == "gap")
                return DelayEditor::SizeIds::gap;
            else
                return 0;
        }
    };
}
