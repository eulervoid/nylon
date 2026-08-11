/*
 *  Editable.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Editable
    {
    public:
        Editable()
        {
            editor.setSize (50, 18);
            editor.setColour (TextEditor::ColourIds::backgroundColourId, Colours::transparentBlack);
            editor.setColour (TextEditor::ColourIds::textColourId, Colours::white);
            editor.setColour (CaretComponent::caretColourId, Colours::white);
            editor.setJustification (Justification::centred);
            editor.setInputRestrictions (6, "0123456789-.");
            editor.setIndents (0, 1);

            auto hideEditor = [this]() {
                setEditorVisibility (false);
            };

            editor.onEscapeKey = hideEditor;
            editor.onFocusLost = hideEditor;
        }

        virtual ~Editable() = default;

        virtual void setEditorVisibility (bool shouldBeVisible)
        {
            if (!editable)
                return;

            if (shouldBeVisible)
            {
                editor.setVisible (true);
                editor.toFront (true);
            }
            else
            {
                editor.setVisible (false);
                editor.toBack();
            }
        }

        void initialKeyStroke (const KeyPress& key)
        {
            if (!editable)
                return;

            auto input = String::charToString (key.getTextCharacter());
            input = input.removeCharacters ("0123456789-.");
            if (input.isEmpty())
            {
                editor.setText (String::charToString (key.getTextCharacter()), true);
                setEditorVisibility (true);
            }
        }

        TextEditor& getEditor()
        {
            return editor;
        }

        void setEditable (bool shouldBeEditable)
        {
            editable = shouldBeEditable;
        }

        void setEditorBackgroundColour (Colour colour)
        {
            editor.setColour (TextEditor::ColourIds::backgroundColourId, colour);
        }

        void setEditorCaretColour (Colour colour)
        {
            editor.setColour (CaretComponent::caretColourId, colour);
        }

    protected:
        TextEditor editor;
        bool editable { true };
    };
}
