/*
 *  ObservableTimer.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    /**
     * An observable extension of the juce::Timer class.
     */
    class ObservableTimer : public juce::Timer
    {
    public:
        class Listener
        {
        public:
            virtual ~Listener() = default;
            virtual void observableTimerCallback() = 0;
        };

        /**
         * Create a timer that will notify all listeners with updateFrequency.
         * @param updateFrequency
         */
        ObservableTimer (int updateFrequency) : updateFrequency (updateFrequency)
        {
        }

        /**
         * Stop the timer on destruction.
         */
        ~ObservableTimer() override
        {
            stopTimer();
        }

        /**
         * Notify listeners on each timer callback.
         */
        void timerCallback() override
        {
            for (auto* l : listeners)
                l->observableTimerCallback();
        }

        /**
         * Add a new listener.
         * If this is the first listener the timer will start.
         * @param l
         */
        virtual void addListener (Listener* l)
        {
            if (std::find (listeners.begin(), listeners.end(), l) != listeners.end())
                return;

            listeners.push_back (l);
            if (listeners.size() == 1)
                startTimerHz (updateFrequency);
        }

        /**
         * Clear all listeners. The timer will stop.
         */
        void removeAllListeners()
        {
            stopTimer();
            listeners.clear();
        }

        /**
         * Remove a specific listener.
         * If this was the last listener the timer will stop.
         * @param l
         */
        void removeListener (Listener* l)
        {
            listeners.erase (std::remove (std::begin (listeners), std::end (listeners), l), std::end (listeners));
            if (listeners.empty())
                stopTimer();
        }

    private:
        int updateFrequency;
        std::vector<Listener*> listeners;
    };
}
