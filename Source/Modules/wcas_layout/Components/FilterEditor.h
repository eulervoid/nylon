/*
 *  FilterEditor.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class FilterEditor : public Base,
                         private ComponentListener
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            pathColourId = 0x2600000,
            backgroundMarkerColourId = 0x2600001
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            thickness = 0x3700000,
            handle = 0x3700001
        };

        /**
         * Constructor
         * @param base
         */
        explicit FilterEditor (Base* base)
            : Base (base),
              frequency (.5f),
              frequencyModulated (20),
              resonance (.5f),
              resonanceModulated (.5f),
              type (FilterType::lowpass),
              slope (FilterSlope::db12),
              drawModulation (false)
        {
            registerParameter (frequencyId);
            registerParameter (resonanceId);
            registerParameter (typeId);
            registerParameter (slopeId);
            registerUiParameterId (wcas::renderDetailId);
            registerUiParameterId ("/valueGauge");

            pad.handle.addMouseListener (this, false);
            pad.addListener (this);
            addAndMakeVisible (pad.handle);
        }

        /**
         * Mouse Down Event.
         * Checks if one of the handles was clicked.
         * If so, start dragging and call beginGesture().
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            Base::mouseDown (event);
            if (event.originalComponent == &pad.handle)
            {
                beginChangeGestureFor (frequencyId);
                beginChangeGestureFor (resonanceId);
            }
        }

        /**
         * Mouse Up Event.
         * Checks if one of the handles was released.
         * If so, call endGesture().
         * @param event
         */
        void mouseUp (const MouseEvent& event) override
        {
            if (event.originalComponent == &pad.handle)
            {
                endChangeGestureFor (frequencyId);
                endChangeGestureFor (resonanceId);
            }
        }

        /**
         * Simple paint overload.
         * @param g
         */
        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawFilterEditor (g, *this);
        }

        /**
         * Simple resize overload.
         * @param g
         */
        void resized() override
        {
            Base::resized();
            pad.reposition (getPaddedBounds(), dontSendNotification);
        }

        /**
         * Getter for frequency value object which holds the current frequency as a normalized value.
         * @return
         */
        float getFrequency()
        {
            return frequency;
        }

        /**
         * Getter for resonance value object which holds the current resonance as a normalized value.
         * @return
         */
        float getResonance()
        {
            return resonance;
        }

        float getFrequencyModulated()
        {
            return frequencyModulated;
        }

        float getResonanceModulated()
        {
            return resonanceModulated;
        }

        /**
         * Getter for the underlying pad.
         * @return
         */
        Pad& getPad()
        {
            return pad;
        }

        FilterType getType()
        {
            return type;
        }

        FilterSlope getSlope()
        {
            return slope;
        }

        bool shouldDrawModulation()
        {
            return drawModulation && (renderDetail == RenderDetail::high);
        }

        void parameterUpdated() override
        {
            bool drawModulation = false;

            if (auto* p = getParameter (frequencyId))
            {
                auto value = p->getValueNormalized();
                frequency = value;
                frequencyModulated = p->getValueModulated();
                drawModulation = drawModulation || p->hasModulation();
                pad.setRelativeX (value, false, dontSendNotification);
            }

            if (auto* p = getParameter (resonanceId))
            {
                auto value = p->getValueNormalized();
                resonance = value;
                resonanceModulated = p->getValueModulated();
                drawModulation = drawModulation || p->hasModulation();
                pad.setRelativeY (value, true, dontSendNotification);
            }

            if (auto* p = getParameter (slopeId))
                slope = static_cast<FilterSlope> (roundToIntAccurate (p->getValueDenormalized()));

            this->drawModulation = drawModulation;

            if (auto* p = getParameter (typeId))
            {
                auto v = static_cast<int> (std::roundf (p->getValueDenormalized()));
                if (v >= 0 && v < 3)
                    type = static_cast<FilterType> (v);
            }

            repaint();
        }

        void uiChoiceParameterChanged (const String& uiParameterId, int index) override
        {
            if (uiParameterId == wcas::renderDetailId)
                renderDetail = static_cast<RenderDetail> (index);
            repaint();
        }

    private:
        /**
         * Checks if the handle has moved and updates itself and the filter parameters accordingly.
         * @param component
         * @param wasMoved
         * @param wasResized
         */
        void componentMovedOrResized (Component& component, bool wasMoved, bool wasResized) override
        {
            if (&component == &pad.handle)
            {
                pad.saveNewPosition();
                signalFrequencyChanged (pad.getX (false));
                signalResonanceChanged (pad.getY (true));
            }

            repaint();
        }

        /**
         * Updates frequency value.
         * @param frequencyValue
         */
        void signalFrequencyChanged (float frequencyValue)
        {
            if (auto* p = getParameter (frequencyId))
            {
                p->setValueNormalized (frequencyValue);
                displayValueGauge (p->getValueAsString());
            }
        }

        /**
         * Updates resonance value.
         * @param frequencyValue
         */
        void signalResonanceChanged (float resonanceValue)
        {
            if (auto* p = getParameter (resonanceId))
            {
                p->setValueNormalized (resonanceValue);
                displayValueGauge (p->getValueAsString());
            }
        }

        void displayValueGauge (const String& text)
        {
            setParameterFromUi ("/valueGauge", text);
        }

    public:
        const String frequencyId = "/freq";
        const String resonanceId = "/res";
        const String typeId = "/type";
        const String slopeId = "/slope";

    private:
        Pad pad;
        float frequency, frequencyModulated, resonance, resonanceModulated;
        FilterType type;
        FilterSlope slope;
        bool drawModulation;
        RenderDetail renderDetail;
    };
}
