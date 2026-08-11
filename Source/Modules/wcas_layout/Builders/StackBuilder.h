/*
 *  StackBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class StackBuilder : public BaseBuilder
    {
    public:
        StackBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Base component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto direction = getDirection (json);
            auto childAlign = getChildAlign (json);
            auto spaceBetween = wcas::json::getInt (json, "spaceBetween");
            return new Stack (base.get(), direction, childAlign, spaceBetween);
        }

    protected:
        /**
         * Reads the direction property and converts it to a direction enum.
         * @param json The json object to read from.
         * @return A direction enum that represents the property.
         */
        Stack::Direction getDirection (Json& json, Stack::Direction defaultDirection = Stack::Direction::leftRight)
        {
            auto jsonDirection = json["direction"];
            if (jsonDirection.is_null())
                return defaultDirection;

            Stack::Direction direction;
            if (jsonDirection == "leftRight")
                direction = Stack::Direction::leftRight;
            else if (jsonDirection == "rightLeft")
                direction = Stack::Direction::rightLeft;
            else if (jsonDirection == "topBottom")
                direction = Stack::Direction::topBottom;
            else if (jsonDirection == "bottomTop")
                direction = Stack::Direction::bottomTop;
            else if (jsonDirection == "horizontalEven")
                direction = Stack::Direction::horizontalEven;
            else if (jsonDirection == "verticalEven")
                direction = Stack::Direction::verticalEven;
            else
            {
                DBG ("Unknown type of direction. Ignoring property. Was: " + jsonDirection.get<std::string>());
                jassertfalse;
                return defaultDirection;
            }

            return direction;
        }

        /**
         * Reads the childAlign property and converts it to a childAlign enum.
         * @param json The json object to read from.
         * @return A childAlign enum that represents the property.
         */
        Stack::ChildAlign getChildAlign (Json& json, Stack::ChildAlign defaultChildAlign = Stack::ChildAlign::center)
        {
            auto jsonChildAlign = json["childAlign"];
            if (jsonChildAlign.is_null())
                return defaultChildAlign;

            Stack::ChildAlign childAlign;
            if (jsonChildAlign == "start")
                childAlign = Stack::ChildAlign::start;
            else if (jsonChildAlign == "center")
                childAlign = Stack::ChildAlign::center;
            else if (jsonChildAlign == "end")
                childAlign = Stack::ChildAlign::end;
            else
            {
                DBG ("Unknown type of childAlign. Ignoring property.");
                return defaultChildAlign;
            }

            return childAlign;
        }
    };
}
