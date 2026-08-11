/*
 *  Label.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Label : public Base,
                  public Timer,
                  public FocusChangeListener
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

        enum FontType {
            regular,
            bold
        };

        /**
         * Constructor
         * @param base
         * @param labelString Text to be displayed.
         * @param align How to align the text.
         */
        Label (Base* base, const String& uiParameterId, const String& labelString, Justification align, bool upperCase, bool autoResize, int hideAfterMs = 0)
            : Base (base),
              label ("", labelString),
              text (labelString),
              upperCase (upperCase),
              autoResize (autoResize),
              reResizeBlock (false),
              hideAfterMs (hideAfterMs)
        {
            if (!uiParameterId.isEmpty())
                registerUiParameterId (uiParameterId);

            label.setJustificationType (align);
            label.setMinimumHorizontalScale (1);
            copyAllExplicitColoursTo (label);
            addAndMakeVisible (label);
            if (!isClickable())
            {
                setInterceptsMouseClicks (false, false);
                label.setInterceptsMouseClicks (false, false);
            }
            else
                addMouseListener (this, true);
        }

        ~Label() override
        {
            setFocusWithSiblings (false);
        }

        void mouseUp (const MouseEvent& event) override
        {
            Base::mouseUp (event);
        }

        /**
         * Simple paint overload.
         * @param g
         */
        void paint (Graphics& g) override
        {
            Base::paint (g);
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawTextLabel (g, *this);
        }

        /**
         * Simple resize overload.
         * Most of the work is done in Base::resize
         */
        void resized() override
        {
            if (reResizeBlock)
                return;

            ScopedValueSetter<bool> svs (reResizeBlock, true);
            auto font = getFont();
            if (autoResize)
            {
                auto width = GlyphArrangement::getStringWidthInt (font, label.getText (false));
                auto padding = getPadding();
                setBounds (getBounds().withWidth (width + padding[0] + padding[1] + 12));
            }

            label.setFont (font);
            label.setBounds (getPaddedBounds());
        }

        void lookAndFeelChanged() override
        {
            label.setFont (getFont());
        }

        Font getFont()
        {
            int size = getProperties().getWithDefault (String (wcas::Label::SizeIds::fontSize), 18);
            float kerning = getProperties().getWithDefault (String (wcas::Label::SizeIds::kerning), 0.05f);

            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                switch (fontType)
                {
                    case regular:
                        return look->getFont (size, kerning);
                    case bold:
                        return look->getBoldFont (size, kerning);
                }

            return Font (FontOptions {});
        }

        void uiNumberParameterChanged (const String& uiParameterId, const var& /**/, const var& /**/, const String& formatted) override
        {
            if (parameterIsRegistered (uiParameterId))
            {
                setText (formatted);
                if (hideAfterMs > 0)
                {
                    setVisible (true);
                    setAlpha (1);
                    startTimer (hideAfterMs);
                }
            }
        }

        void uiTextParameterChanged (const String& uiParameterId, const String& text) override
        {
            if (parameterIsRegistered (uiParameterId))
            {
                setText (text);
                if (hideAfterMs > 0)
                {
                    if (!text.isEmpty())
                    {
                        Desktop::getInstance().getAnimator().cancelAnimation (this, true);
                        Desktop::getInstance().getAnimator().fadeIn (this, 50);
                        startTimer (hideAfterMs);
                    }
                    else
                    {
                        setVisible (false);
                    }
                }
            }
        }

        void timerCallback() override
        {
            Desktop::getInstance().getAnimator().fadeOut (this, 100);
            stopTimer();
        }

        void setText (const String& newText)
        {
            String t (newText + suffix);
            label.setText (upperCase ? t.toUpperCase() : t, dontSendNotification);
            if (autoResize)
                resized();
        }

        void setSuffix (const String& newSuffix)
        {
            suffix = newSuffix;
        }

        void setFontType (FontType fontType)
        {
            this->fontType = fontType;
        }

        juce::Label& getLabel()
        {
            return label;
        }

        void globalFocusChanged (Component* focusedComponent) override
        {
            if (!focusWithSiblings)
                return;

            for (auto* sibling : getParentComponent()->getChildren())
                if (sibling != this && (sibling == focusedComponent || sibling->isParentOf (focusedComponent)))
                {
                    setActiveInGroup (true);
                    return;
                }

            setActiveInGroup (false);
        }

        void setFocusWithSiblings (bool shouldFocus)
        {
            focusWithSiblings = shouldFocus;
            if (focusWithSiblings)
            {
                Desktop::getInstance().addFocusChangeListener (this);
                setWantsKeyboardFocus (true);
            }
            else
            {
                Desktop::getInstance().removeFocusChangeListener (this);
                setWantsKeyboardFocus (false);
            }
        }

    private:
        juce::Label label;
        String text, suffix;
        FontType fontType;
        bool upperCase;
        bool autoResize, reResizeBlock;
        int hideAfterMs;
        bool focusWithSiblings;
    };
}
