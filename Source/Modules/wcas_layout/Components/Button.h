/*
 *  Button.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "Label.h"

namespace wcas
{

    class Button : public Base,
                   public SharedObjectSource<Path>::Listener,
                   private juce::Button::Listener,
                   public Nameable
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            outlineActiveColourId = 0x2300000,
            outlineInactiveColourId = 0x2300001,
            fillActiveColourId = 0x2300002,
            fillInactiveColourId = 0x2300003,
            bgOffColourId = 0x2300004,
            bgOnColourId = 0x2300005,
            borderOffColourId = 0x2300006,
            borderOnColourId = 0x2300007
        };

        enum SizeIds {
            stroke = 0x3030000
        };

        /**
         * Constructor.
         * @param base The base is used here to reduce code.
         * @param iconFileName The name of the icon file. Looks like "name_svg"
         * @param toggle Defines whether or not this is a toggle button
         */
        Button (Base* base, const String& parameterId, const String& uiParameterId, bool stateIsOn, bool active, bool toggle, bool upperCase)
            : Base (base),
              iconAlign (Justification::centred),
              button (""),
              upperCase (upperCase),
              fontType (Label::regular),
              uiParameterId (uiParameterId)
        {
            registerParameter (parameterId);
            registerUiParameterId (uiParameterId);

            // initialize button
            button.setInterceptsMouseClicks (isClickable(), false);
            button.setToggleState (stateIsOn, NotificationType::dontSendNotification);
            button.setClickingTogglesState (toggle);
            button.addListener (this);
            button.addMouseListener (this, false);
            addAndMakeVisible (button);

            copyAllExplicitColoursTo (label);
            addAndMakeVisible (label);
            label.setInterceptsMouseClicks (false, false);

            setWantsKeyboardFocus (true);

            if (active)
                activate();
            else
                deactivate();
        }

        void paint (Graphics& g) override
        {
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawButton (g, *this);

            Nameable::drawName (g);
        }

        /**
         * Simple resize overload.
         */
        void resized() override
        {
            Nameable::layoutName (getPaddedBounds());
            button.setBounds (getLocalBounds());
            label.setFont (getFont());
            label.setBounds (Nameable::getContentBounds());
        }

        void lookAndFeelChanged() override
        {
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                int nameSize = look->getProperty (*this, Nameable::fontSize, 18);
                int nameKerning = look->getProperty (*this, Nameable::kerning, 0.001f);
                Nameable::setFont (look->getFont (nameSize, nameKerning));
                Nameable::layoutName (getPaddedBounds());
            }

            label.setFont (getFont());
        }

        /**
         * If this button is part of a group, it's state can be toggled by group actions.
         * @param activeInGroup
         */
        void setActiveInGroup (bool activeInGroup) override
        {
            Base::setActiveInGroup (activeInGroup);
            button.setClickingTogglesState (false);
            button.setToggleState (activeInGroup, NotificationType::sendNotification);
            Nameable::setNameState (activeInGroup ? Nameable::highlighted : Nameable::regular);
            Nameable::layoutName (getPaddedBounds());

            if (!text.isEmpty())
                label.setColour (juce::Label::textColourId, activeInGroup ? findColour (juce::Label::textColourId) : findColour (wcas::Label::textInactiveColourId));
            repaint();
        }

        /**
         * Handle shared data.
         * @param obj
         * @param id
         */
        void sharedObjectReceived (std::shared_ptr<Path> obj, const String& id) override
        {
            icon.swapWithPath (*obj);
            repaint();
        }

        /**
         * Set an onCLick lambda.
         * @param onClick
         */
        void setOnButtonClickFunction (std::function<void()> onClick)
        {
            button.onClick = std::move (onClick);
        }

        /**
         * Audio parameter changed. Update.
         */
        void parameterUpdated() override
        {
            if (auto* p = getParameter())
            {
                auto stateIsOn = std::roundf (p->getValueDenormalized()) != 0;
                button.setToggleState (stateIsOn, NotificationType::dontSendNotification);
                repaint();
            }
        }

        /**
         * Overrides the Base mouseevent.
         * Look for right clicks of the mouse and switches between knobs.
         * Remember to call base classes method.
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            Base::mouseDown (event);
            if (event.mods == ModifierKeys::Flags::leftButtonModifier && getParameter() != nullptr)
                getParameter()->beginChangeGesture();
        }

        /**
         * Overrides the Base mouseevent.
         * Remember to call base classes method.
         * @param event
         */
        void mouseUp (const MouseEvent& event) override
        {
            Base::mouseUp (event);
            if (event.mods == ModifierKeys::Flags::leftButtonModifier && getParameter() != nullptr)
                getParameter()->endChangeGesture();
        }

        void setText (const String& text, const Justification& justification)
        {
            this->text = text;
            String t (text);
            label.setText (upperCase ? t.toUpperCase() : t, dontSendNotification);
            label.setJustificationType (justification);
        }

        Font getFont()
        {
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                int size = look->getProperty (*this, Label::fontSize, 18);
                float kerning = look->getProperty (*this, Label::kerning, 0.005f);

                switch (fontType)
                {
                    case Label::regular:
                        return look->getFont (size, kerning);
                    case Label::bold:
                        return look->getBoldFont (size, kerning);
                }
            }

            return Font (FontOptions {});
        }

        void setFontType (Label::FontType fontType)
        {
            this->fontType = fontType;
        }

        void setIcon (const String& iconFileName, Justification iconAlign)
        {
            setIcon (wcas::getPath (iconFileName), iconAlign);
        }

        void setIcon (const Path& path, Justification iconAlign)
        {
            icon = path;
            this->iconAlign = iconAlign;
        }

        void setToggleState (bool shouldBeOn)
        {
            button.setToggleState (shouldBeOn, sendNotification);
            repaint();
        }

        bool getToggleState()
        {
            return button.getToggleState();
        }

        String& getText()
        {
            return text;
        }

        bool isDown()
        {
            return button.isDown();
        }

        TextButton& getButton()
        {
            return button;
        }

        void activate()
        {
            button.setInterceptsMouseClicks (true, true);
        }

        void deactivate()
        {
            button.setInterceptsMouseClicks (false, false);
        }

        void uiChoiceParameterChanged (const String& uiParameterId, int index) override
        {
            button.setToggleState (index != 0, NotificationType::dontSendNotification);
        }

        void uiTextParameterChanged (const String& uiParameterId, const String& text) override
        {
            if (this->uiParameterId == uiParameterId && parameterIsRegistered (uiParameterId))
                setText (text, label.getJustificationType());
        }

        Path& getIcon()
        {
            return icon;
        }

        Justification getIconAlign()
        {
            return iconAlign;
        }

    private:
        /**
         * Button clicked. Update parameter.
         * @param button
         */
        void buttonClicked (juce::Button* button) override
        {
            if (auto* p = getParameter())
                p->setValueDenormalized (button->getToggleState() ? 1 : 0);
            repaint();
        }

    private:
        Path icon;
        Justification iconAlign;
        TextButton button;
        juce::Label label;
        String text;
        bool upperCase;
        Label::FontType fontType;
        String uiParameterId;
    };
}
