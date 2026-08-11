/*
 *  RoutingViewBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class RoutingViewBuilder
        : public BaseBuilder
    {
    public:
        RoutingViewBuilder (ObservableTimer& uiTimer)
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
            auto lineHeight = wcas::json::getInt (json, "lineHeight");
            return new wcas::RoutingView (base.get(), lineHeight);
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

            if (idString == "pathOffColourId")
                return RoutingView::ColourIds::pathOffColourId;
            else if (idString == "pathOnColourId")
                return RoutingView::ColourIds::pathOnColourId;
            else if (idString == "node")
                return RoutingView::SizeIds::node;
            else if (idString == "connection")
                return RoutingView::SizeIds::connection;
            else if (idString == "dashOn")
                return RoutingView::SizeIds::dashOn;
            else if (idString == "dashOff")
                return RoutingView::SizeIds::dashOff;
            else
                return 0;
        }
    };
}
