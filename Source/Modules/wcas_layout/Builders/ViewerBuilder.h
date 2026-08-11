/*
 *  ViewerBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ViewerBuilder : public BaseBuilder
    {
    public:
        ViewerBuilder (ObservableTimer& uiTimer)
            : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a Viewer component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        virtual Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto alignContent = getAlignContent (json);
            auto contentPadding = wcas::json::getFoursidedSize (json, "contentPadding");
            auto resizeAfterLayout = wcas::json::getBool (json, "resizeAfterLayout", false);
            auto spacing = wcas::json::getFloatPair (json, "spacing", { 0, 0 });
            auto emptyMessage = wcas::json::getString (json, "emptyMessage", "");
            auto emptySize = wcas::json::getFloatPair (json, "emptySize", { 0.8f, 0.8f });
            auto viewer = new wcas::Viewer (base.get(), json["element"], alignContent, contentPadding, resizeAfterLayout, spacing, emptyMessage);
            viewer->setEmptyMessageSize (emptySize);
            return viewer;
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

            if (idString == "scrollBarBg")
                return Viewer::scrollBarBg;
            else if (idString == "scrollBarThumb")
                return Viewer::scrollBarThumb;
            else if (idString == "messageColourId")
                return Viewer::messageColourId;
            else if (idString == "fontSize")
                return Viewer::fontSize;
            else
                return 0;
        }

        /**
         * Reads the direction property and converts it to a direction enum.
         * @param json The json object to read from.
         * @return A direction enum that represents the property.
         */
        FlexBox::AlignContent getAlignContent (Json& json, FlexBox::AlignContent defaultAlignContent = FlexBox::AlignContent::flexStart)
        {
            auto jsonAlignContent = json["alignContent"];
            if (jsonAlignContent.is_null())
                return defaultAlignContent;

            FlexBox::AlignContent alignContent;
            if (jsonAlignContent == "flexStart")
                alignContent = FlexBox::AlignContent::flexStart;
            else if (jsonAlignContent == "spaceBetween")
                alignContent = FlexBox::AlignContent::spaceBetween;
            else if (jsonAlignContent == "center")
                alignContent = FlexBox::AlignContent::center;
            else if (jsonAlignContent == "flexEnd")
                alignContent = FlexBox::AlignContent::flexEnd;
            else if (jsonAlignContent == "spaceAround")
                alignContent = FlexBox::AlignContent::spaceAround;
            else if (jsonAlignContent == "stretch")
                alignContent = FlexBox::AlignContent::stretch;
            else
            {
                DBG ("Unknown type of alignContent. Ignoring property.");
                return defaultAlignContent;
            }

            return alignContent;
        }
    };
}
