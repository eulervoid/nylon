/*
 *  RoutingView.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class RoutingView : public Base
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            pathOffColourId = 0x2400000,
            pathOnColourId = 0x2400001
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            node = 0x3010000,
            connection = 0x3010001,
            dashOn = 0x3010002,
            dashOff = 0x3010003,
        };

        /**
         * Constructor.
         * @param base
         */
        explicit RoutingView (Base* base, int lineHeight)
            : Base (base),
              oscAonOff (false),
              oscBonOff (false),
              filterAonOff (false),
              filterBonOff (false),
              ampAonOff (false),
              ampBonOff (false),
              ampAGain (0),
              ampBGain (0),
              effectAonOff (false),
              effectBonOff (false),
              filterMixA (0),
              filterMixB (0),
              lineHeight (lineHeight)
        {
            registerParameter (oscAonOffId);
            registerParameter (oscBonOffId);
            registerParameter (filterAonOffId);
            registerParameter (filterBonOffId);
            registerParameter (ampAonOffId);
            registerParameter (ampBonOffId);
            registerParameter (ampAGainId);
            registerParameter (ampBGainId);
            registerParameter (effectAonOffId);
            registerParameter (effectBonOffId);
            registerParameter (filterMixAId);
            registerParameter (filterMixBId);

            registerUiParameterId (wcas::drawModulationId);
            registerUiParameterId (wcas::renderDetailId);
        }

        /**
         * Simple paint overload.
         * Replaces the paint methods for each unique slider.
         * @param g
         */
        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawRoutingView (g, *this);
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter (oscAonOffId))
                oscAonOff = p->getValueNormalized() >= .5f;

            if (auto* p = getParameter (oscBonOffId))
                oscBonOff = p->getValueNormalized() >= .5f;

            if (auto* p = getParameter (filterAonOffId))
                filterAonOff = p->getValueNormalized() >= .5f;

            if (auto* p = getParameter (filterBonOffId))
                filterBonOff = p->getValueNormalized() >= .5f;

            if (auto* p = getParameter (ampAonOffId))
                ampAonOff = p->getValueNormalized() >= .5f;

            if (auto* p = getParameter (ampBonOffId))
                ampBonOff = p->getValueNormalized() >= .5f;

            if (auto* p = getParameter (ampAGainId))
                ampAGain = p->getValueNormalized();

            if (auto* p = getParameter (ampBGainId))
                ampBGain = p->getValueNormalized();

            if (auto* p = getParameter (effectAonOffId))
                effectAonOff = p->getValueNormalized() >= .5f;

            if (auto* p = getParameter (effectBonOffId))
                effectBonOff = p->getValueNormalized() >= .5f;

            if (auto* p = getParameter (filterMixAId))
                filterMixA = p->getValueNormalized();

            if (auto* p = getParameter (filterMixBId))
                filterMixB = p->getValueNormalized();

            calculateNodeFlow();
            repaint();
        }

        void uiChoiceParameterChanged (const String& uiParameterId, int index) override
        {
            if (uiParameterId == wcas::renderDetailId)
                renderDetail = static_cast<RenderDetail> (index);
        }

        void calculateNodeFlow()
        {
            float oscA = isOscAonOff() ? 1 : 0;
            float oscB = isOscBonOff() ? 1 : 0;
            float ma = (getFilterMixA() - 0.5f) * 2;
            float mb = (getFilterMixB() - 0.5f) * 2;

            connOscAFilterA = ma < 0 ? oscA : oscA * (1 - ma);
            connOscBFilterA = ma < 0 ? oscB * (1 - std::abs (ma)) : oscB;
            connOscAFilterB = mb < 0 ? oscA : oscA * (1 - mb);
            connOscBFilterB = mb < 0 ? oscB * (1 - std::abs (mb)) : oscB;

            connFilterAAmpA = std::min (connOscAFilterA + connOscBFilterA, 1.f);
            connFilterBAmpB = std::min (connOscAFilterB + connOscBFilterB, 1.f);

            connAmpAAmpMix = isAmpAonOff() ? connFilterAAmpA * getAmpAGain() : 0;
            connAmpBAmpMix = isAmpBonOff() ? connFilterBAmpB * getAmpBGain() : 0;
            connAmpsEffectA = std::min (connAmpAAmpMix + connAmpBAmpMix, 1.f);

            connEffectAEffectB = connAmpsEffectA;
            connEffectBOut = connEffectAEffectB;
        }

        bool isOscAonOff() const
        {
            return oscAonOff;
        }

        bool isOscBonOff() const
        {
            return oscBonOff;
        }

        bool isAmpAonOff() const
        {
            return ampAonOff;
        }

        bool isAmpBonOff() const
        {
            return ampBonOff;
        }

        float getAmpAGain() const
        {
            return ampAGain;
        }

        float getAmpBGain() const
        {
            return ampBGain;
        }

        float getFilterMixA() const
        {
            return filterMixA;
        }

        float getFilterMixB() const
        {
            return filterMixB;
        }

        float getConnOscAFilterA() const
        {
            return connOscAFilterA;
        }

        float getConnOscAFilterB() const
        {
            return connOscAFilterB;
        }

        float getConnOscBFilterA() const
        {
            return connOscBFilterA;
        }

        float getConnOscBFilterB() const
        {
            return connOscBFilterB;
        }

        float getConnFilterAAmpA() const
        {
            return connFilterAAmpA;
        }

        float getConnFilterBAmpB() const
        {
            return connFilterBAmpB;
        }

        float getConnAmpAAmpMix() const
        {
            return connAmpAAmpMix;
        }

        float getConnAmpBAmpMix() const
        {
            return connAmpBAmpMix;
        }

        float getConnAmpsEffectA() const
        {
            return connAmpsEffectA;
        }

        float getConnEffectAEffectB() const
        {
            return connEffectAEffectB;
        }

        float getConnEffectBOut() const
        {
            return connEffectBOut;
        }

        int getLineHeight()
        {
            return lineHeight;
        }

        float getProgress()
        {
            return progress;
        }

        RenderDetail getRenderDetail()
        {
            return renderDetail;
        }

    protected:
        void observableTimerCallback() override
        {
            AudioStateObserver::observableTimerCallback();

            progress += 1.f / 90.f;
            if (progress > 1.f)
                progress = 0;

            repaint();
        }

    public:
        const String oscAonOffId = "/a/oscillator/onoff";
        const String oscBonOffId = "/b/oscillator/onoff";
        const String filterAonOffId = "/a/filter/onoff";
        const String filterBonOffId = "/b/filter/onoff";
        const String filterMixAId = "/a/filter/mix";
        const String filterMixBId = "/b/filter/mix";
        const String ampAonOffId = "/a/amp/onoff";
        const String ampBonOffId = "/b/amp/onoff";
        const String ampAGainId = "/a/amp/gain";
        const String ampBGainId = "/b/amp/gain";
        const String effectAonOffId = "/chorus/onoff";
        const String effectBonOffId = "/delay/onoff";

    private:
        bool oscAonOff, oscBonOff;
        bool filterAonOff, filterBonOff;
        bool ampAonOff, ampBonOff;
        float ampAGain, ampBGain;
        bool effectAonOff, effectBonOff;
        float filterMixA, filterMixB;

        float connOscAFilterA, connOscAFilterB, connOscBFilterA, connOscBFilterB;
        float connFilterAAmpA, connFilterBAmpB;
        float connAmpAAmpMix, connAmpBAmpMix;
        float connAmpsEffectA, connEffectAEffectB, connEffectBOut;

        float progress = 0.0f;
        int lineHeight;
        RenderDetail renderDetail;
    };
}
