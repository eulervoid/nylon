/*
 *  FilterEditorBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class FilterEditorBuilder : public BaseBuilder
    {
    public:
        FilterEditorBuilder (ObservableTimer& uiTimer)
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
            return new wcas::FilterEditor (base.get());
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
                return FilterEditor::ColourIds::backgroundMarkerColourId;
            else if (idString == "pathColourId")
                return FilterEditor::ColourIds::pathColourId;
            else if (idString == "thickness")
                return FilterEditor::SizeIds::thickness;
            else if (idString == "handle")
                return FilterEditor::SizeIds::handle;
            else
                return 0;
        }
    };
}
