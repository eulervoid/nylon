/*
 *  AdsrEditor.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class AdsrEditor : public Base,
                       private ComponentListener
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            backgroundMarkerColourId = 0x2200000
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            thickness = 0x3500000,
            handle = 0x3500001
        };

        /**
         * Constructor
         * @param base
         */
        AdsrEditor (Base* base, int modIdx)
            : Base (base),
              modId (modIdx),
              attack (.5f),
              attackLevel (1),
              curve (1.f),
              decay (.5f),
              sustain (.5f),
              release (.5f)
        {
            registerParameter (attackId);
            registerParameter (attackLevelId);
            registerParameter (curveId);
            registerParameter (decayId);
            registerParameter (sustainId);
            registerParameter (releaseId);
            registerUiParameterId ("/valueGauge");

            a.handle.addMouseListener (this, false);
            b.handle.addMouseListener (this, false);
            c.handle.addMouseListener (this, false);

            a.addListener (this);
            b.addListener (this);
            c.addListener (this);

            addAndMakeVisible (a.handle);
            addAndMakeVisible (b.handle);
            addAndMakeVisible (c.handle);
        }

        /**
         * Simple resize overload.
         * Resizes all pads.
         * Most of the work is done in Base::resize
         */
        void resized() override
        {
            Base::resized();
            auto bounds = getPaddedBounds();
            auto padSize = roundToIntAccurate (bounds.getWidth() * .3f);
            a.reposition (bounds.removeFromLeft (padSize), dontSendNotification);
            b.reposition (bounds.removeFromLeft (padSize), dontSendNotification);
            c.reposition (bounds.removeFromRight (padSize), dontSendNotification);
            b.movePadToX (a.handle.getBounds().getCentreX(), dontSendNotification);
            repaint();
        }

        /**
         * Mouse Down Event.
         * Checks if one of the handles was clicked.
         * If so, start dragging and send beginGesture command.
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            Base::mouseDown (event);

            if (event.originalComponent == &a.handle)
            {
                beginChangeGestureFor (attackId);
                beginChangeGestureFor (attackLevelId);
                beginChangeGestureFor (decayId);
            }

            if (event.originalComponent == &b.handle)
            {
                beginChangeGestureFor (decayId);
                beginChangeGestureFor (sustainId);
            }

            if (event.originalComponent == &c.handle)
            {
                beginChangeGestureFor (sustainId);
                beginChangeGestureFor (releaseId);
            }
        }

        /**
         * Mouse Up Event.
         * Checks if one of the handles was release.
         * If so, send endGesture command.
         * @param event
         */
        void mouseUp (const MouseEvent& event) override
        {
            Base::mouseUp (event);

            if (event.originalComponent == &a.handle)
            {
                endChangeGestureFor (attackId);
                endChangeGestureFor (attackLevelId);
                endChangeGestureFor (decayId);
            }

            if (event.originalComponent == &b.handle)
            {
                endChangeGestureFor (decayId);
                endChangeGestureFor (sustainId);
            }

            if (event.originalComponent == &c.handle)
            {
                endChangeGestureFor (sustainId);
                endChangeGestureFor (releaseId);
            }
        }

        /**
         * Simple paint overload.
         * @param g
         */
        void paint (Graphics& g) override
        {
            Base::paint (g);
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                auto colour = look->getModulatorColourLight (*getLayout(), getModulatorId());
                a.handle.setColour (Handle::handleColourId, colour);
                b.handle.setColour (Handle::handleColourId, colour);
                c.handle.setColour (Handle::handleColourId, colour);
                look->drawAdsrEditor (g, *this);
            }

            if (debugDraw)
            {
                g.setColour (Colours::white);
                g.drawRect (a.constrainer.bounds, 1);
                g.drawRect (b.constrainer.bounds, 1);
                g.drawRect (c.constrainer.bounds, 1);
            }
        }

        float getCurve()
        {
            return curve;
        }

        const Pad& getPadA() const
        {
            return a;
        }

        const Pad& getPadB() const
        {
            return b;
        }

        const Pad& getPadC() const
        {
            return c;
        }

        int getModulatorId()
        {
            return modId;
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter (attackId))
            {
                auto value = p->getValueNormalized();
                a.setRelativeX (value, false, dontSendNotification);
                b.movePadToX (a.handle.getBounds().getCentreX(), dontSendNotification);
            }

            if (auto* p = getParameter (attackLevelId))
            {
                auto value = p->getValueNormalized();
                a.setRelativeY (value, true, dontSendNotification);
            }

            if (auto* p = getParameter (curveId))
            {
                curve = (p->getValueNormalized() - .5f) * 2.f;
            }

            if (auto* p = getParameter (decayId))
            {
                auto value = p->getValueNormalized();
                decay = value;
                b.setRelativeX (value, false, dontSendNotification);
            }

            if (auto* p = getParameter (sustainId))
            {
                auto value = p->getValueNormalized();
                sustain = value;
                b.setRelativeY (value, true, dontSendNotification);
                c.setRelativeY (value, true, dontSendNotification);
            }

            if (auto* p = getParameter (releaseId))
            {
                auto value = p->getValueNormalized();
                release = value;
                c.setRelativeX (value, true, dontSendNotification);
            }

            repaint();
        }

    private:
        /**
         * Checks for movement of the handles and notifies listeners.
         * @param component
         * @param wasMoved
         * @param wasResized
         */
        void componentMovedOrResized (Component& component, bool wasMoved, bool wasResized) override
        {
            if (&component == &a.handle)
            {
                a.saveNewPosition();
                b.movePadToX (a.handle.getBounds().getCentreX(), dontSendNotification);

                attack = a.getX (false);
                attackLevel = a.getY (true);
                signalAttackChanged (attack);
                signalAttackLevelChanged (attackLevel);
            }

            if (&component == &b.handle)
            {
                b.saveNewPosition();
                c.handle.setCentrePosition (c.handle.getBounds().getCentreX(), b.handle.getBounds().getCentreY());

                decay = b.getX (false);
                sustain = b.getY (true);
                signalDecayChanged (decay);
                signalSustainChanged (sustain);
            }

            if (&component == &c.handle)
            {
                c.saveNewPosition();
                b.handle.setCentrePosition (b.handle.getBounds().getCentreX(), c.handle.getBounds().getCentreY());

                release = c.getX (true);
                sustain = c.getY (true);
                signalReleaseChanged (release);
                signalSustainChanged (sustain);
            }

            repaint();
        }

        /**
         * Gets called when the attack changes.
         * Repositions the handle.
         * @param attackValue
         */
        void signalAttackChanged (float attackValue)
        {
            if (auto* p = getParameter (attackId))
            {
                p->setValueNormalized (attackValue);
                displayValueGauge (p->getValueAsString());
            }
        };

        /**
         * Gets called when the attackLevel changes.
         * Notifies all listeners, repositions the handle.
         * @param attackLevelValue
         */
        void signalAttackLevelChanged (float attackLevelValue)
        {
            if (auto* p = getParameter (attackLevelId))
            {
                p->setValueNormalized (attackLevelValue);
                displayValueGauge (p->getValueAsString());
            }
        }

        /**
         * Gets called when the decay changes.
         * Notifies all listeners, repositions the handle.
         * @param decayValue
         */
        void signalDecayChanged (float decayValue)
        {
            if (auto* p = getParameter (decayId))
            {
                p->setValueNormalized (decayValue);
                displayValueGauge (p->getValueAsString());
            }
        }

        /**
         * Gets called when the sustain changes.
         * Notifies all listeners, repositions the handle.
         * @param sustainValue
         */
        void signalSustainChanged (float sustainValue)
        {
            if (auto* p = getParameter (sustainId))
            {
                p->setValueNormalized (sustainValue);
                displayValueGauge (p->getValueAsString());
            }
        }

        /**
         * Gets called when the release changes.
         * Notifies all listeners, repositions the handle.
         * @param releaseValue
         */
        void signalReleaseChanged (float releaseValue)
        {
            if (auto* p = getParameter (releaseId))
            {
                p->setValueNormalized (releaseValue);
                displayValueGauge (p->getValueAsString());
            }
        }

        void displayValueGauge (const String& text)
        {
            setParameterFromUi ("/valueGauge", text);
        }

    public:
        const String attackId = "/attack";
        const String attackLevelId = "/attacklevel";
        const String curveId = "/curve";
        const String decayId = "/decay";
        const String sustainId = "/sustain";
        const String releaseId = "/release";

    private:
        int modId;
        Pad a, b, c;
        float attack, attackLevel, curve, decay, sustain, release;
    };

}
