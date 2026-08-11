/*
 *  BezierViewBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class BezierViewBuilder : public BaseBuilder
    {
    public:
        BezierViewBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a RoutingView component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            return new wcas::BezierView (base.get());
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

            if (idString == "pathColourId")
                return BezierView::ColourIds::pathColourId;
            else if (idString == "handleColourId")
                return BezierForm::ColourIds::handleColourId;
            else if (idString == "formThickness")
                return BezierForm::SizeIds::formThickness;
            else if (idString == "handleThickness")
                return BezierForm::SizeIds::handleThickness;
            else if (idString == "inbetweenThickness")
                return BezierView::SizeIds::inbetweenThickness;
            else if (idString == "morphThickness")
                return BezierView::SizeIds::morphThickness;
            else
                return 0;
        }
    };
}
