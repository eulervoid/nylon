/*
 *  DelayEditor.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class DelayEditor : public Base
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            pathColourId = 0x2700000,
            backgroundMarkerColourId = 0x2700001
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            thickness = 0x3900000,
            gap = 0x3900001
        };

        /**
         * Constructor
         * @param base
         */
        DelayEditor (Base* base)
            : Base (base),
              timeL (0),
              timeLModulated (0),
              timeR (0),
              timeRModulated (0),
              feedback (0),
              feedbackModulated (0),
              linked (false),
              synced (false)
        {
            registerParameter (timeLId);
            registerParameter (timeRId);
            registerParameter (timeLSyncedId);
            registerParameter (timeRSyncedId);
            registerParameter (feedbackId);
            registerParameter (linkId);
            registerParameter (syncId);
        }

        /**
         * Simple paint overload.
         * Replaces the paint methods for each unique slider.
         * @param g
         */
        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawDelayEditor (g, *this);
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter (syncId))
                synced = std::round (p->getValueDenormalized()) != 0;

            if (synced)
            {
                if (auto* p = getParameter (timeLSyncedId))
                    timeL = p->getValueNormalized();

                if (auto* p = getParameter (timeRSyncedId))
                    timeR = p->getValueNormalized();
            }
            else
            {
                if (auto* p = getParameter (timeLId))
                    timeL = p->getValueNormalized();

                if (auto* p = getParameter (timeRId))
                    timeR = p->getValueNormalized();
            }

            if (auto* p = getParameter (feedbackId))
                feedback = p->getValueNormalized();

            if (auto* p = getParameter (linkId))
                linked = std::round (p->getValueDenormalized()) != 0;

            repaint();
        }

        float getTimeL() const
        {
            return timeL;
        }

        float getTimeLModulated() const
        {
            return timeLModulated;
        }

        float getTimeR() const
        {
            return timeR;
        }

        float getTimeRModulated() const
        {
            return timeRModulated;
        }

        float getFeedback() const
        {
            return feedback;
        }

        float getFeedbackModulated() const
        {
            return feedbackModulated;
        }

        bool isLinked()
        {
            return linked;
        }

    public:
        const String timeLId = "/timel";
        const String timeRId = "/timer";
        const String timeLSyncedId = "/timels";
        const String timeRSyncedId = "/timers";
        const String feedbackId = "/feedback";
        const String linkId = "/link";
        const String syncId = "/sync";

    private:
        float timeL, timeLModulated, timeR, timeRModulated, feedback, feedbackModulated;
        bool linked, synced;
    };

}
