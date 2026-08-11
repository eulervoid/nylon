/*
 *  LayoutBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class LayoutBuilder
        : public BaseBuilder
    {
    public:
        explicit LayoutBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Layout component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto debugDraw = wcas::json::getBool (json, "debugDraw", false);
            auto* layout = new Layout (base.get());
            layout->setDebugDraw (debugDraw);
            return layout;
        }
    };
}
