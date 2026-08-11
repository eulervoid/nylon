/*
 *  Text.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Text : public Base
    {
    public:
        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            fontSize = 0x3100000,
            kerning = 0x3100001
        };

        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            textInactiveColourId = 0x2400000
        };

        /**
         * Constructor
         * @param base
         * @param labelString Text to be displayed.
         * @param align How to align the text.
         */
        Text (Base* base, const String& text, const String& uiParameterId, Justification justification)
            : Base (base),
              text (text),
              justification (justification)
        {
            setText (text);
            if (!uiParameterId.isEmpty())
                registerUiParameterId (uiParameterId);
        }

        /**
         * Simple paint overload.
         * @param g
         */
        void paint (Graphics& g) override
        {
            Base::paint (g);
            layout.draw (g, getPaddedBounds().toFloat());
        }

        void resized() override
        {
            Base::resized();
            setText (text);
        }

        void uiNumberParameterChanged (const String& id, const var& /**/, const var& /**/, const String& formatted) override
        {
            if (parameterIsRegistered (id))
                setText (formatted);
        }

        void uiTextParameterChanged (const String& uiParameterId, const String& text) override
        {
            if (parameterIsRegistered (uiParameterId))
                setText (text);
        }

        void setSuffix (const String& newSuffix)
        {
            suffix = newSuffix;
        }

        String getText() const
        {
            return text;
        }

        void lookAndFeelChanged() override
        {
            setText (text);
        }

        void setText (const String& newText)
        {
            auto withSuffix = newText + suffix;

            Font font { FontOptions {} }, boldFont { FontOptions {} };
            int size = getProperties().getWithDefault (String (wcas::Text::SizeIds::fontSize), 18);
            float kerning = getProperties().getWithDefault (String (wcas::Text::SizeIds::kerning), 0.05f);
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                font = look->getFont (size, kerning);
                boldFont = look->getBoldFont (size - 2, kerning);
            }

            std::vector<int> indices;
            for (int idx = 0; idx < withSuffix.length(); idx++)
                if (withSuffix[idx] == '*')
                    indices.push_back (idx);

            String text (withSuffix);
            text = text.removeCharacters (String ("*"));

            AttributedString attributedText;
            attributedText.setText (text);
            attributedText.setColour (findColour (juce::Label::textColourId));
            attributedText.setJustification (justification);
            attributedText.setFont (font);

            for (int i = 0; i < indices.size(); i += 2)
            {
                Range<int> r (indices[i] - i, indices[i + 1] - (i + 1));
                attributedText.setFont (r, boldFont);
            }

            this->text = withSuffix;
            this->attributedText = attributedText;
            auto padded = getPaddedBounds();
            layout.createLayout (attributedText, padded.getWidth(), padded.getHeight());
            repaint();
        }

    private:
        String text;
        String suffix;
        AttributedString attributedText;
        TextLayout layout;
        Justification justification;
    };
}
