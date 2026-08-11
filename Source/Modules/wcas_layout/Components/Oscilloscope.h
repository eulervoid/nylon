/*
 *  Oscilloscope.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Oscilloscope : public Base
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            pathColourId = 0x2500000,
            backgroundMarkerColourId = 0x2500001
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            thickness = 0x3800000
        };

        class DataProvider
        {
        public:
            virtual ~DataProvider() = default;
            virtual std::vector<float> getSignalData() = 0;
        };

        explicit Oscilloscope (Base* base)
            : Base (base),
              zoom (1.0f),
              wasZeroLastTime (false)
        {
            registerUiParameterId (zoomId);

            // Demo wavetable
            std::vector<float> wt;
            wt.reserve (512);
            for (int i = 0; i < 512; i++)
                wt.push_back (.6f * std::sin (i / 512.f * 1.8f * MathConstants<float>::pi) * std::sin (i / 512.f * 4 * MathConstants<float>::pi));
            wavetablePath = createPathFrom (wt);
        }

        /**
         * Simple paint overload.
         * Replaces the paint methods for each unique slider.
         * @param g
         */
        void paint (Graphics& g) override
        {
            Base::paint (g);
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawOscilloscope (g, *this);
        }

        void setWavetable (const std::vector<float>& wavetable)
        {
            if (!wavetable.empty())
                wavetablePath = createPathFrom (wavetable);
        }

        Path& getWavetablePath()
        {
            return wavetablePath;
        }

        float getZoom()
        {
            return zoom;
        }

        void uiNumberParameterChanged (const String& uiParameterId, const var& /**/, const var& valueDenormalized, const String& /**/) override
        {
            if (uiParameterId == zoomId)
                zoom = valueDenormalized;
            repaint();
        }

        void setDataProvider (DataProvider* dataProvider)
        {
            this->dataProvider = dataProvider;
            getTimer().addListener (this);
        }

    protected:
        void observableTimerCallback() override
        {
            AudioStateObserver::observableTimerCallback();

            if (dataProvider)
            {
                auto data = dataProvider->getSignalData();
                if (isNearZero (data, wcas::floatCompare))
                {
                    wavetablePath.clear();
                    if (!wasZeroLastTime)
                    {
                        wasZeroLastTime = true;
                        repaint();
                    }
                }
                else
                {
                    setWavetable (data);
                    wasZeroLastTime = false;
                    repaint();
                }
            }
        }

    private:
        /**
         * Create a an unscaled path from a set of floats.
         * Scaling happens when drawing.
         * @param wavetable
         * @return
         */
        Path createPathFrom (const std::vector<float>& wavetable)
        {
            Path p;
            p.startNewSubPath (0, wavetable[0]);
            for (int i = 1; i < wavetable.size(); i++)
                p.lineTo ((i / static_cast<float> (wavetable.size())), wavetable[i]);

            return p;
        }

    private:
        const String zoomId = "/oscilloscope/zoom";

    private:
        Path wavetablePath;
        float zoom;
        DataProvider* dataProvider;
        bool wasZeroLastTime;
    };

}
