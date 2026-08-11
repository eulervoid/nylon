/*
 *  TraitBuilders.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    namespace traits
    {

        namespace nameable
        {

            inline void readProperties (Nameable* nameable, Json json, Base* super)
            {
                nameable->setNameableName (wcas::json::getString (json, "name"));
                nameable->setContentJsonSize (wcas::json::getFloatPair (json, "contentSize", { 1, 1 }));
                nameable->setContentPadding (wcas::json::getFoursidedSize (json, "contentPadding"));
                nameable->setNameJsonSize (wcas::json::getFloatPair (json, "nameSize", { 1, 1 }));
                nameable->setContentAlign (wcas::json::getAlign (json, "contentAlign"));
                nameable->setNameAlign (wcas::json::getAlign (json, "nameAlign"));
                nameable->setTextAlign (wcas::json::getAlign (json, "textAlign"));

                if (super->isColourSpecified (Nameable::ColourIds::nameColourId))
                    nameable->setTextColour (super->findColour (Nameable::ColourIds::nameColourId));

                if (super->isColourSpecified (Nameable::ColourIds::nameHighlightedColourId))
                    nameable->setTextHighlightedColour (super->findColour (Nameable::ColourIds::nameHighlightedColourId));
            }

            inline int idFromString (const String& idString)
            {
                if (idString == "nameColourId")
                    return Nameable::nameColourId;
                else if (idString == "nameHighlightedColourId")
                    return Nameable::nameHighlightedColourId;
                else if (idString == "nameSize")
                    return wcas::Nameable::SizeIds::fontSize;
                else if (idString == "nameKerning")
                    return wcas::Nameable::SizeIds::kerning;
                else
                    return 0;
            }
        }

        namespace editable
        {

            inline void readProperties (Editable* editable, Json json, Base* super)
            {
                auto isEditable = wcas::json::getBool (json, "editable", true);
                editable->setEditable (isEditable);

                if (super->isColourSpecified (TextEditor::backgroundColourId))
                    editable->setEditorBackgroundColour (super->findColour (TextEditor::backgroundColourId));

                if (super->isColourSpecified (CaretComponent::caretColourId))
                    editable->setEditorBackgroundColour (super->findColour (CaretComponent::caretColourId));
            }

            inline int idFromString (const String& idString)
            {
                if (idString == "editorBackgroundColourId")
                    return TextEditor::backgroundColourId;
                else if (idString == "caretColourId")
                    return CaretComponent::caretColourId;
                else
                    return 0;
            }
        }
    }
}
