/*
 *  IconChoice.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class IconChoice : public Base,
                       public Draggable,
                       public Chooseable,
                       public Nameable
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            strokeColourId = 0x2C00000,
            fillColourId = 0x2C00001,
            dragColourId = 0x2C00002
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            stroke = 0x3E00000
        };

        /**
         * Constructor.
         * @param base The base is used here to reduce code.
         * @param iconFileName The name of the icon file. Looks like "name_svg"
         * @param toggle Defines whether or not this is a toggle button
         */
        IconChoice (Base* base, const String& parameterId, const String& uiParameterId, const std::vector<String>& iconFiles, Justification align, int dragId = 0)
            : Base (base),
              Draggable (dragId),
              Chooseable (static_cast<int> (iconFiles.size())),
              align (align)
        {
            registerParameter (parameterId);
            registerUiParameterId (uiParameterId);

            for (auto& iconFile : iconFiles)
            {
                auto path = wcas::getPath (iconFile);
                if (!path.isEmpty())
                    icons.push_back (path);
            }

            if (icons.size() != iconFiles.size())
                icons.clear();

            // initialize draggable
            if (dragId)
            {
                Colour dragColour = findColour (dragColourId);
                Image dragImage (Image::PixelFormat::ARGB, 10, 10, true);
                Graphics g (dragImage);
                g.setColour (dragColour);
                g.fillEllipse (0, 0, 10, 10);
                setDragImage (dragImage);
                setDragColour (dragColour);
                disableChoice();
            }
            else
            {
                disableDrag();
                enableChoice();
            }

            // initialize chooseable
            setChoiceIndex (0);
        }

        /**
         * Simple override. See Base class.
         * @param g
         */
        void paint (Graphics& g) override
        {
            Base::paint (g);
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawIconChoice (g, *this);
            Nameable::drawName (g);
        }

        void resized() override
        {
            Base::resized();
            Nameable::layoutName (getPaddedBounds());
        }

        void lookAndFeelChanged() override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                int nameSize = look->getProperty (*this, Nameable::fontSize, 18);
                Nameable::setFont (look->getFont (nameSize));
            }
        }

        /**
         * Get the currently shown icon.
         * @return
         */
        Path getCurrentPath()
        {
            auto idx = getCurrentChoiceIndex();
            auto size = icons.size();
            if (size > 0 && idx >= 0 && idx < size)
                return icons[idx];
            else
                return Path();
        }

        /**
         * Listen for click.
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            Base::mouseUp (event);

            if (!isChoiceEnabled())
                return;

            if (event.mods == ModifierKeys::Flags::leftButtonModifier || event.mods == ModifierKeys::Flags::rightButtonModifier)
                if (auto* p = getParameter())
                    p->beginChangeGesture();
        }

        /**
         * Mouse listener.
         * @param event
         */
        void mouseUp (const MouseEvent& event) override
        {
            Base::mouseUp (event);

            if (!isChoiceEnabled())
                return;

            if (event.mouseWasClicked() && event.mods == ModifierKeys::Flags::leftButtonModifier)
                signalOptionChanged (chooseNext());
            else if (event.mouseWasClicked() && event.mods == ModifierKeys::Flags::rightButtonModifier)
                signalOptionChanged (choosePrevious());

            if ((event.mods == ModifierKeys::Flags::leftButtonModifier || event.mods == ModifierKeys::Flags::rightButtonModifier) && getParameter() != nullptr)
                getParameter()->endChangeGesture();
        }

        /**
         * Overrides mouse drag listener. Starts drag and drop for this component.
         * @param event
         */
        void mouseDrag (const MouseEvent& event) override
        {
            Draggable::drag (this, getCurrentChoiceIndex());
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
                setChoiceIndex (roundToIntAccurate (p->getValueDenormalized()));
            repaint();
        }

        void uiChoiceParameterChanged (const String& uiParameterId, int index) override
        {
            setChoiceIndex (index);
            repaint();
        }

        Justification getAlign()
        {
            return align;
        }

    private:
        /**
         * Option changed. Update parameter.
         * @param newIdx
         */
        void signalOptionChanged (float newIdx)
        {
            if (auto p = getParameter())
                p->setValueDenormalized (newIdx);

            UiStateObserver::setParameterFromUi (getSingleUiParameter(), newIdx);
        }

    private:
        std::vector<Path> icons;
        Justification align;
    };
}
