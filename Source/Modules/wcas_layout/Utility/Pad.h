/*
 *  Pad.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Handle : public Component
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            handleColourId = 0x2E00000
        };

        Handle()
        {
            setBounds (0, 0, 20, 20);
        }

        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawHandle (g, *this);
        }

        juce::Point<float> getCentre()
        {
            return getBounds().toFloat().getCentre();
        }
    };

    // ----------------------------------------------------------------------------------------------------------------

    /**
     * A pad describes the area in which a handle is able to move.
     * This is not a component, because a component gets clipped to its bounds.
     * The handles would get cut off which looks bad.
     */
    class Pad : public MouseListener
    {
    public:
        /**
         * Holds the pads bounds and constrains the movement of the handle to these bounds.
         */
        class Constrainer : public ComponentBoundsConstrainer
        {
        public:
            juce::Rectangle<int> bounds;
            bool lockX, lockY;

            void checkBounds (juce::Rectangle<int>& current, const juce::Rectangle<int>& prev, const juce::Rectangle<int>& /**/, bool /**/, bool /**/, bool /**/, bool /**/) override
            {
                auto constrained = bounds.getConstrainedPoint (current.getCentre());
                if (lockX)
                    constrained.setX (prev.getCentreX());
                if (lockY)
                    constrained.setY (prev.getCentreY());
                current.setCentre (constrained);
            }
        };

        /**
         * Constructor
         */
        explicit Pad (bool lockXAxis = false, bool lockYAxis = false)
            : position (.5f, .5f)
        {
            handle.setInterceptsMouseClicks (true, true);
            handle.addMouseListener (this, false);
            setRelativePosition (position.getX(), position.getY(), NotificationType::dontSendNotification);
            constrainer.lockX = lockXAxis;
            constrainer.lockY = lockYAxis;
        }

        void mouseDown (const MouseEvent& event) override
        {
            startDragging (event);
        }

        void mouseDrag (const MouseEvent& event) override
        {
            drag (event);
        }

        /**
         * Start dragging a component using a component dragger.
         * @param event
         */
        void startDragging (const MouseEvent& event)
        {
            if (event.originalComponent == &handle)
                dragger.startDraggingComponent (&handle, event);
        }

        /**
         * Move a component using a component dragger and
         * a constrainer to restrict the actual movement.
         * @param event
         */
        void drag (const MouseEvent& event)
        {
            if (event.originalComponent == &handle)
                dragger.dragComponent (&handle, event, &constrainer);
        }

        /**
         * Updates to new bounds and repositions the handle inside those bounds.
         * @param in
         */
        void reposition (const juce::Rectangle<int>& in, NotificationType notificationType)
        {
            constrainer.bounds = in;
            setRelativePosition (position.getX(), position.getY(), notificationType);
        }

        /**
         * Move the handle to the desired position.
         * @param position Relative position values. These have to be in the range from 0 to 1.
         * @param invertX Whether or not the relative value of x should be inverted.
         * @param invertY Whether or not the relative value of y should be inverted.
         */
        void setRelativePosition (juce::Point<float> position, bool invertX, bool invertY, NotificationType notificationType)
        {
            if (invertX)
                position.x = invert (position.x);

            if (invertY)
                position.y = invert (position.y);

            this->position = position;
            setRelativePosition (position.getX(), position.getY(), notificationType);
        }

        /**
         * Move the handle to the desired position.
         * @param x Relative position value. This has to be in the range from 0 to 1.
         * @param invertX Whether or not the relative value of x should be inverted.
         */
        void setRelativeX (float x, bool invertX, NotificationType notificationType)
        {
            setRelativePosition (juce::Point<float> (x, position.y), invertX, false, notificationType);
        }

        /**
         * Move the handle to the desired position.
         * @param y Relative position value. This has to be in the range from 0 to 1.
         * @param invertY Whether or not the relative value of y should be inverted.
         */
        void setRelativeY (float y, bool invertY, NotificationType notificationType)
        {
            setRelativePosition (juce::Point<float> (position.x, y), false, invertY, notificationType);
        }

        /**
         * Save the current position of the handle.
         * Usually called after the handle has been moved.
         */
        void saveNewPosition()
        {
            auto b = constrainer.bounds.toFloat();
            if (!b.getWidth() || !b.getHeight())
                return;

            auto constrained = b.getConstrainedPoint (handle.getCentre());
            auto relX = (constrained.getX() - b.getX()) / b.getWidth();
            auto relY = (constrained.getY() - b.getY()) / b.getHeight();
            position.setXY (relX, relY);
        }

        /**
         * Convert the position of the handle to a value.
         * The user defines if the values should be inverted or not.
         * @param invertX
         * @param invertY
         * @return
         */
        /*Point<float> getValueFromPosition(bool invertX, bool invertY) {
            auto values = position;

            if (invertX)
                invert(values.x);

            if (invertY)
                invert(values.y);

            return values;
        }*/

        float getX (bool inv)
        {
            if (inv)
                return invert (position.x);
            else
                return position.x;
        }

        float getY (bool inv)
        {
            if (inv)
                return invert (position.y);
            else
                return position.y;
        }

        /**
         * Reposition the pad.
         * This will also reposition the handle so it stays at the correct position
         * in relation to the pad.
         * @param newLeft The new x coordinate of the pad.
         */
        void movePadToX (int newX, NotificationType notificationType)
        {
            constrainer.bounds.setX (newX);
            setRelativePosition (position.getX(), position.getY(), notificationType);
        }

        /**
         * Lock movement on the x axis.
         */
        void lockX()
        {
            constrainer.lockX = true;
        }

        /**
         * Lock movement on the y axis.
         */
        void lockY()
        {
            constrainer.lockY = true;
        }

        /**
         * Unlock movement on the x axis.
         */
        void unlockX()
        {
            constrainer.lockX = false;
        }

        /**
         * Unlock movement on the y axis.
         */
        void unlockY()
        {
            constrainer.lockY = false;
        }

        void addListener (ComponentListener* listener)
        {
            listeners.push_back (listener);
            handle.addComponentListener (listener);
        }

    private:
        /**
         * Positions the handle in relation to the relative coordinates
         * @param relX
         * @param relY
         */
        void setRelativePosition (float relX, float relY, NotificationType notificationType)
        {
            if (notificationType == NotificationType::dontSendNotification)
                for (auto* l : listeners)
                    handle.removeComponentListener (l);

            handle.setCentrePosition (constrainer.bounds.getRelativePoint (relX, relY));

            if (notificationType == NotificationType::dontSendNotification)
                for (auto* l : listeners)
                    handle.addComponentListener (l);
        }

        /**
         * Invert a relative value in the range of 0 to 1.
         * @param value This is a reference to save as much writing a possible.
         */
        float invert (float value)
        {
            return 1.f - value;
        }

    public:
        juce::Point<float> position;
        Handle handle;
        ComponentDragger dragger;
        Constrainer constrainer;
        std::vector<ComponentListener*> listeners;
    };
}
