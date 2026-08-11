/*
 *  ChorusEditor.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ChorusEditor : public Base
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            pathColourId = 0x2800000,
            backgroundMarkerColourId = 0x2800001
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            thickness = 0x3A00000,
            handle = 0x3A00001
        };

        /**
         * Constructor
         * @param base
         */
        ChorusEditor (Base* base)
            : Base (base),
              animationStatePhase (0),
              animationState (0),
              animationStep (1.0f / 30.0f)
        {
            registerParameter (rateId);
            registerParameter (depthId);
        }

        /**
         * Juce override
         * @param g
         */
        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawChorusEditor (g, *this);
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter (rateId))
                rate = p->getValueDenormalized();

            if (auto* p = getParameter (depthId))
                depth = p->getValueNormalized();

            repaint();
        }

        float getRate() const
        {
            return rate;
        }

        float getDepth() const
        {
            return depth;
        }

        float getRateModulated() const
        {
            return rateModulated;
        }

        float getDepthModulated() const
        {
            return depthModulated;
        }

        float getAnimationPhase()
        {
            return animationStatePhase;
        }

    protected:
        void observableTimerCallback() override
        {
            AudioStateObserver::observableTimerCallback();

            animationState += animationStep;
            animationStatePhase = animationState / (1.0f / rate);
            if (animationStatePhase > 1.0f)
            {
                animationState = 0;
                animationStatePhase = 0;
            }

            repaint();
        }

    public:
        const String rateId = "/rate";
        const String depthId = "/depth";

    private:
        float rate, rateModulated, depth, depthModulated;
        float animationStatePhase, animationState, animationStep;
    };

}
