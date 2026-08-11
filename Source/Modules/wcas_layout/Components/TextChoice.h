/*
 *  TextChoice.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class TextChoice : public Base,
                       public Chooseable,
                       public Nameable
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            fontSize = 0x3300000
        };

        /**
         * Constructor.
         * @param base The base is used here to reduce code.
         * @param iconFileName The name of the icon file. Looks like "name_svg"
         * @param toggle Defines whether or not this is a toggle button
         */
        TextChoice (Base* base, const String& parameterId, const String& uiParameterId, const std::vector<String>& options, const Justification& align)
            : Base (base),
              Chooseable (static_cast<int> (options.size())),
              choiceAlign (align),
              options (options),
              idx (0)
        {
            registerParameter (parameterId);
            registerUiParameterId (uiParameterId);
            setChoiceIndex (0);
            loadCurrentOption();
            setWantsKeyboardFocus (true);
        }

        /**
         * Simple override. See Base class.
         * @param g
         */
        void paint (Graphics& g) override
        {
            Base::paint (g);
            Nameable::drawName (g);
            choiceLayout.draw (g, Nameable::getContentBounds().toFloat());
        }

        /**
         * Simple resize overload.
         * Most of the work is done in Base::resize
         */
        void resized() override
        {
            Base::resized();
            Nameable::layoutName (getPaddedBounds());
            auto contentSize = Nameable::getContentBounds();
            choiceLayout.createLayout (choiceString, contentSize.getWidth(), contentSize.getHeight());

            repaint();
        }

        void lookAndFeelChanged() override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                int nameSize = look->getProperty (*this, Nameable::fontSize, 18);
                Nameable::setFont (look->getFont (nameSize));
                loadCurrentOption();
            }
        }

        /**
         * Listen for click.
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            Base::mouseDown (event);

            if (event.mods == ModifierKeys::Flags::leftButtonModifier || event.mods == ModifierKeys::Flags::rightButtonModifier)
                if (auto* p = getParameter())
                    p->beginChangeGesture();

            if (event.mouseWasClicked() && event.mods == ModifierKeys::Flags::leftButtonModifier)
                signalOptionChanged (chooseNext());
            else if (event.mouseWasClicked() && event.mods == ModifierKeys::Flags::rightButtonModifier)
                signalOptionChanged (choosePrevious());
        }

        /**
         * Overrides the Base mouseevent.
         * Remember to call base classes method.
         * @param event
         */
        void mouseUp (const MouseEvent& event) override
        {
            Base::mouseUp (event);
            if ((event.mods == ModifierKeys::Flags::leftButtonModifier || event.mods == ModifierKeys::Flags::rightButtonModifier) && getParameter() != nullptr)
                getParameter()->endChangeGesture();
        }

        void focusGained (FocusChangeType cause) override
        {
            Base::focusGained (cause);
            Nameable::setNameState (NameState::highlighted);
            Nameable::layoutName (getPaddedBounds());
            repaint();
        }

        void focusLost (FocusChangeType cause) override
        {
            Base::focusLost (cause);
            Nameable::setNameState (NameState::regular);
            Nameable::layoutName (getPaddedBounds());
            repaint();
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter())
                loadOption (setChoiceIndex (roundToIntAccurate (p->getValueDenormalized())));
        }

        void setChoiceText (const String& choiceText)
        {
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                int valueSize = look->getProperty (*this, SizeIds::fontSize, 18);
                choiceString.setText (choiceText);
                choiceString.setColour (findColour (juce::Label::textColourId));
                choiceString.setFont (look->getFont (valueSize));
                choiceString.setJustification (choiceAlign);

                auto contentSize = Nameable::getContentBounds();
                choiceLayout.createLayout (choiceString, contentSize.getWidth(), contentSize.getHeight());
                repaint();
            }
        }

        void uiChoiceParameterChanged (const String& uiParameterId, int index) override
        {
            loadOption (setChoiceIndex (index));
        }

        /**
         * Reset the available options.
         * @param options
         */
        void setOptions (std::vector<String> options)
        {
            this->options = options;
            loadCurrentOption();
        }

        std::vector<String>& getOptions()
        {
            return options;
        }

    protected:
        /**
         * Display the option that belongs to the current index.
         */
        void loadCurrentOption()
        {
            loadOption (getCurrentChoiceIndex());
        }

        /**
         * Load an arbitrary option.
         * @param idx
         */
        void loadOption (int idx)
        {
            auto size = options.size();
            if (size == 0)
            {
                DBG ("No text options available.");
                return;
            }

            if (idx >= 0 and idx < size)
                setChoiceText (options[idx]);
        }

        /**
         * Option changed, inform parameter.
         * @param newIdx
         */
        void signalOptionChanged (int newIdx)
        {
            loadCurrentOption();
            if (auto p = getParameter())
                p->setValueDenormalized (newIdx);
        }

    private:
        AttributedString choiceString;
        TextLayout choiceLayout;
        Justification choiceAlign;
        std::vector<String> options;
        int idx;
    };
}
