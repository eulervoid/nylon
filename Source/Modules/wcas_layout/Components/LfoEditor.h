/*
 *  LfoEditor.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class LfoEditor : public Base,
                      private ComponentListener,
                      private Slider::Listener
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            backgroundMarkerColourId = 0x2900000,
            pathColourId = 0x2900001
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            thickness = 0x3B00000,
            handle = 0x3B00001
        };

        /**
         * Constructor
         * @param base
         */
        LfoEditor (Base* base, int modIdx)
            : Base (base),
              modId (modIdx),
              frequency (.5f),
              delay (.5f),
              wave (.5f)
        {
            registerParameter (frequencyId);
            registerParameter (frequencySyncedId);
            registerParameter (phaseId);
            registerParameter (delayId);
            registerParameter (waveId);
            registerParameter (retriggerId);
            registerParameter (syncedId);
            registerUiParameterId ("/valueGauge");

            frequencySlider.setSliderStyle (Slider::SliderStyle::RotaryHorizontalDrag);
            frequencySlider.setTextBoxStyle (Slider::TextEntryBoxPosition::NoTextBox, false, 0, 0);
            frequencySlider.setRange (0, 1);
            frequencySlider.addListener (this);
            frequencySlider.addMouseListener (this, false);
            addAndMakeVisible (frequencySlider);

            delayPad.lockY();
            delayPad.handle.addMouseListener (this, false);
            delayPad.addListener (this);
            addAndMakeVisible (delayPad.handle);
        }

        /**
         * Simple paint overload.
         * Replaces the paint methods for each unique slider.
         * @param g
         */
        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                auto colour = look->getModulatorColourLight (*getLayout(), getModulatorId());
                delayPad.handle.setColour (Handle::handleColourId, colour);
                look->drawLfoEditor (g, *this);
            }
        }

        /**
         * Simple resize overload.
         * Resizes all pads.
         * Most of the work is done in Base::resize
         */
        void resized() override
        {
            Base::resized();
            auto b = getPaddedBounds();
            delayPad.reposition (b.removeFromTop (1), dontSendNotification);
            frequencySlider.setBounds (b);
            frequencySlider.setMouseDragSensitivity (std::max (b.getWidth() * 2, 100));
            repaint();
        }

        /**
         * Mouse Down Event.
         * Checks if one of the handles was clicked. If so, start dragging.
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            Base::mouseDown (event);

            if (event.eventComponent == &delayPad.handle)
            {
                if (auto* p = getParameter (LfoEditor::delayId))
                    p->beginChangeGesture();
            }
            else if (event.eventComponent == &frequencySlider)
            {
                if (auto* p = getParameter (LfoEditor::frequencyId))
                    p->beginChangeGesture();
            }
        }

        /**
         * Mouse up Event.
         * Checks if one of the handles was released.
         * @param event
         */
        void mouseUp (const MouseEvent& event) override
        {
            Base::mouseUp (event);

            if (event.eventComponent == &delayPad.handle)
            {
                if (auto* p = getParameter (LfoEditor::delayId))
                    p->endChangeGesture();
            }
            else if (event.eventComponent == &frequencySlider)
            {
                if (auto* p = getParameter (LfoEditor::frequencyId))
                    p->endChangeGesture();
            }
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter (syncedId))
                synced = p->getValueDenormalized() != 0;

            if (synced)
            {
                if (auto* p = getParameter (frequencySyncedId))
                {
                    int index = roundToIntAccurate (p->getValueDenormalized()) - 1;
                    std::array<float, 8> freqLookup = { 16, 8, 5.33f, 4, 3.2f, 2.66f, 2, 1 };
                    frequency = freqLookup[index];
                    frequencySlider.setValue (p->getValueNormalized(), NotificationType::dontSendNotification);
                }
            }
            else
            {
                if (auto* p = getParameter (frequencyId))
                {
                    frequency = p->getValueDenormalized();
                    frequencySlider.setValue (1.f - p->getValueNormalized(), NotificationType::dontSendNotification);
                }
            }

            if (auto* p = getParameter (phaseId))
                phase = p->getValueNormalized();

            if (auto* p = getParameter (delayId))
            {
                auto value = p->getValueNormalized();
                delay = value;
                delayPad.setRelativeX (value, false, dontSendNotification);
            }

            if (auto* p = getParameter (waveId))
                wave = p->getValueDenormalized();

            repaint();
        }

        float getFrequency() const
        {
            return frequency;
        }

        float getPhase() const
        {
            return phase;
        }

        float getDelay() const
        {
            return delay;
        }

        float getWave() const
        {
            return wave;
        }

        Wave getWaveType()
        {
            return static_cast<Wave> (static_cast<int> (std::roundf (wave)));
        }

        const Pad& getDelayPad() const
        {
            return delayPad;
        }

        int getModulatorId()
        {
            return modId;
        }

        bool isSynced()
        {
            return synced;
        }

    private:
        /**
         * Checks if the handle has moved and updates itself and the lfo parameters accordingly.
         * @param component
         * @param wasMoved
         * @param wasResized
         */
        void componentMovedOrResized (Component& component, bool wasMoved, bool wasResized) override
        {
            if (&component == &delayPad.handle)
            {
                delayPad.saveNewPosition();
                delay = delayPad.getX (false);
                signalDelayChanged (delay);
            }
        }

        /**
         * Gets called when the frequency changes.
         * Notifies all listeners.
         * @param releaseValue
         */
        void signalFrequencyChanged (float frequencyValue)
        {
            if (auto* p = getParameter (frequencyId))
            {
                p->setValueDenormalized (frequencyValue);
                displayValueGauge (p->getValueAsString());
            }
        }

        /**
         * Gets called when the frequency changes.
         * Notifies all listeners.
         * @param releaseValue
         */
        void signalFrequencySyncedChanged (float frequencyValue)
        {
            if (auto* p = getParameter (frequencySyncedId))
            {
                p->setValueDenormalized (frequencyValue);
                displayValueGauge (p->getValueAsString());
            }
        }

        /**
         * Gets called when the delay changes.
         * Notifies all listeners.
         * @param releaseValue
         */
        void signalDelayChanged (float delayValue)
        {
            if (auto* p = getParameter (delayId))
            {
                p->setValueNormalized (delayValue);
                displayValueGauge (p->getValueAsString());
            }
        }

        /**
         * Slider value listener.
         * @param slider
         */
        void sliderValueChanged (Slider* slider) override
        {
            if (synced)
            {
                if (auto* p = getParameter (frequencySyncedId))
                {
                    auto newValue = p->denormalize (static_cast<float> (slider->getValue()));
                    signalFrequencySyncedChanged (newValue);
                }
            }
            else
            {
                if (auto* p = getParameter (frequencyId))
                    signalFrequencyChanged (p->denormalize (1.f - static_cast<float> (slider->getValue())));
            }
        }

        void displayValueGauge (const String& text)
        {
            setParameterFromUi ("/valueGauge", text);
        }

    public:
        const String frequencyId = "/freq";
        const String frequencySyncedId = "/freqsynced";
        const String phaseId = "/phase";
        const String delayId = "/delay";
        const String waveId = "/wave";
        const String retriggerId = "/retrigger";
        const String syncedId = "/sync";

    private:
        int modId;
        float frequency, delay, phase, wave;
        bool synced;
        Pad delayPad;
        Slider frequencySlider;
    };
}
