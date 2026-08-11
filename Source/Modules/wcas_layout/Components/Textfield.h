/*
 *  Textfield.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Textfield : public Base,
                      public TextEditor::Listener
    {
    public:
        class Caret : public CaretComponent
        {
        public:
            Caret (Component* keyFocusOwner) : CaretComponent (keyFocusOwner) {}
            void setCaretPosition (const juce::Rectangle<int>& characterArea) override
            {
                CaretComponent::setCaretPosition (characterArea);
                setBounds (characterArea.withWidth (1).withTrimmedTop (2));
            }
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            fontSize = 0x3F00000,
            border = 0x3F00001
        };

        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            bgRegularColourId = 0x2F00000,
            bgFocusedColourId = 0x2F00001,
            borderRegularColourId = 0x2F00002,
            borderFocusedColourId = 0x2F00003,
            defaultColourId = 0x2F00004
        };

        /**
         * Constructor.
         * @param base The base is used here to reduce code.
         * @param iconFileName The name of the icon file. Looks like "name_svg"
         * @param toggle Defines whether or not this is a toggle button
         */
        Textfield (Base* base,
            const String& text,
            const String& defaultText,
            bool isPassword,
            const String& uiParameterId,
            Justification align,
            bool readOnly,
            bool multiline,
            int maxChars)
            : Base (base),
              editor ("", isPassword ? 0x2022 : 0)
        {
            registerUiParameterId (uiParameterId);
            copyAllExplicitColoursTo (editor);
            setFocusContainerType (FocusContainerType::keyboardFocusContainer);
            setWantsKeyboardFocus (false);
            setInterceptsMouseClicks (isClickable(), false);
            editor.setReadOnly (readOnly);
            editor.setMultiLine (multiline);
            editor.addListener (this);
            editor.setEscapeAndReturnKeysConsumed (false);
            editor.setInputFilter (new TextEditor::LengthAndCharacterRestriction (maxChars, ""), true);
            editor.setText (text);
            editor.setTextToShowWhenEmpty (defaultText, editor.findColour (Textfield::defaultColourId));
            editor.setJustification (align);
            editor.setScrollbarsShown (false);
            editor.setCaretPosition (0);
            editor.addMouseListener (this, true);
            addAndMakeVisible (editor);
        }

        void paint (Graphics& graphics) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawTextfield (graphics, *this);
        }

        void mouseUp (const MouseEvent& event) override
        {
            if (isClickable())
            {
                if (onClick)
                    onClick (event);
                repaint();
            }
        }

        /**
         * Simple resize overload.
         */
        void resized() override
        {
            int size = getProperties().getWithDefault (String (Textfield::SizeIds::fontSize), 12);
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                editor.applyFontToAllText (look->getFont (size, 0.02f), true);

            editor.setBounds (getPaddedBounds());
        }

        void lookAndFeelChanged() override
        {
            int size = getProperties().getWithDefault (String (Textfield::SizeIds::fontSize), 12);
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                editor.applyFontToAllText (look->getFont (size, 0.02f), true);
        }

        void focusOfChildComponentChanged (FocusChangeType cause) override
        {
            repaint();
        }

        void uiTextParameterChanged (const String& uiParameterId, const String& text) override
        {
            editor.setText (text, false);
            editor.repaint();
        }

        void textEditorTextChanged (TextEditor& editor) override
        {
            setParameterFromUi (getSingleUiParameter(), editor.getText());
            editor.repaint();
        }

        String getText()
        {
            return editor.getText();
        }

        void setText (const String& text)
        {
            return editor.setText (text);
        }

        TextEditor& getEditor()
        {
            return editor;
        }

        juce::Rectangle<int> getEditorBounds()
        {
            return editor.getBounds();
        }

        void setInputRestrictions (int maxNumChars, const String& allowedChars)
        {
            editor.setInputRestrictions (maxNumChars, allowedChars);
        }

    private:
        TextEditor editor;
    };
}
