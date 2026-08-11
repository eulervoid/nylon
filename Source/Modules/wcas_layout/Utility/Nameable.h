/*
 *  Nameable.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Nameable : public DynamicSizer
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
            nameColourId = 0x2400000,
            nameHighlightedColourId = 0x2400001
        };

        enum NameState {
            regular,
            highlighted
        };

        void layoutName (juce::Rectangle<int> in)
        {
            auto sizeBounds = in;

            if (contentJsonSize[0] > 1.0f)
                sizeBounds.removeFromRight ((int) contentJsonSize[0]);

            if (contentJsonSize[1] > 1.0f)
                sizeBounds.removeFromBottom ((int) contentJsonSize[1]);

            if (nameJsonSize[0] > 1.0f)
                sizeBounds.removeFromRight ((int) nameJsonSize[0]);

            if (nameJsonSize[1] > 1.0f)
                sizeBounds.removeFromBottom ((int) nameJsonSize[1]);

            auto contentSize = DynamicSizer::size (contentJsonSize[0], contentJsonSize[1], sizeBounds);
            auto nameSize = DynamicSizer::size (nameJsonSize[0], nameJsonSize[1], sizeBounds);

            contentBounds.setSize (contentSize[0], contentSize[1]);
            nameBounds.setSize (nameSize[0], nameSize[1]);

            contentBounds = contentAlign.appliedToRectangle (contentBounds, in);
            nameBounds = nameAlign.appliedToRectangle (nameBounds, in);

            attributedText.setText (name);
            attributedText.setColour ((nameState == NameState::regular) ? textColour : textHighlightedColour);
            attributedText.setJustification (textAlign);
            attributedText.setFont (font);

            layout.createLayout (attributedText, nameBounds.getWidth(), nameBounds.getHeight());
        }

        void drawName (Graphics& g)
        {
            if (nameBounds.getWidth() > 0 && nameBounds.getHeight() > 0)
                layout.draw (g, nameBounds.toFloat());
        }

        juce::Rectangle<int> getContentBounds()
        {
            auto padded = contentBounds;

            padded.removeFromLeft (contentPadding[0]);
            padded.removeFromRight (contentPadding[1]);
            padded.removeFromTop (contentPadding[2]);
            padded.removeFromBottom (contentPadding[3]);

            return padded;
        }

        juce::Rectangle<int> getNameBounds()
        {
            return nameBounds;
        }

        void setNameState (NameState state)
        {
            nameState = state;
        }

        void setNameableName (const String& name)
        {
            Nameable::name = name;
        }

        void setContentJsonSize (const std::array<float, 2>& contentJsonSize)
        {
            Nameable::contentJsonSize = contentJsonSize;
        }

        void setNameJsonSize (const std::array<float, 2>& nameJsonSize)
        {
            Nameable::nameJsonSize = nameJsonSize;
        }

        void setContentPadding (const std::array<int, 4>& contentPadding)
        {
            Nameable::contentPadding = contentPadding;
        }

        void setContentAlign (const Justification& contentAlign)
        {
            Nameable::contentAlign = contentAlign;
        }

        void setNameAlign (const Justification& nameAlign)
        {
            Nameable::nameAlign = nameAlign;
        }

        void setTextAlign (const Justification& textAlign)
        {
            Nameable::textAlign = textAlign;
        }

        void setTextColour (const Colour& textColour)
        {
            Nameable::textColour = textColour;
        }

        void setTextHighlightedColour (const Colour& textHighlightedColour)
        {
            Nameable::textHighlightedColour = textHighlightedColour;
        }

        void setFont (const Font& font)
        {
            Nameable::font = font;
        }

        float getNameWidth()
        {
            return GlyphArrangement::getStringWidth (font, name);
        }

        Justification getTextAlign()
        {
            return textAlign;
        }

    private:
        std::array<float, 2> contentJsonSize { 1, 1 }, nameJsonSize { 1, 1 };
        std::array<int, 4> contentPadding;
        juce::Rectangle<int> contentBounds, nameBounds;
        Justification contentAlign { Justification::centred }, nameAlign { Justification::centred };
        String name;
        AttributedString attributedText;
        TextLayout layout;
        Justification textAlign { Justification::centred };
        Colour textColour { Colours::pink }, textHighlightedColour { Colours::pink };
        Font font { FontOptions {} };
        NameState nameState { NameState::regular };
    };
}
