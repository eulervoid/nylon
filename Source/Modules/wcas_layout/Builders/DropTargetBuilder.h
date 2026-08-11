/*
 *  DropTargetBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class DropTargetBuilder : public BaseBuilder
    {
    public:
        explicit DropTargetBuilder (ObservableTimer& uiTimer) : BaseBuilder (uiTimer)
        {
        }

        /**
         * Building a DelayEditorBuilder component.
         * @param json The json object that represents the type to be build.
         * @return Pointer to the build component.
         */
        Base* build (Json& json) override
        {
            std::unique_ptr<Base> base (BaseBuilder::build (json));
            auto text = wcas::json::getString (json, "text", "");
            auto overText = wcas::json::getString (json, "overText", "");
            auto dashes = wcas::json::getFloatPair (json, "dashes", { 0.0f, 0.0f });
            auto* dropTarget = new wcas::DropTarget (base.get());
            dropTarget->setText (text);
            dropTarget->setOverText (overText);
            dropTarget->setDashLengths (dashes);
            return dropTarget;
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
            else if (idString == "textColourId")
                return DropTarget::ColourIds::textColourId;
            else
                return 0;
        }
    };
}
