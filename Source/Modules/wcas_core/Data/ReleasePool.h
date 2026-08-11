/*
 *  ReleasePool.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ReleasePool : Timer
    {
    public:
        /**
         * Constructor.
         * Check the pool every 500 ms.
         */
        ReleasePool()
        {
            startTimer (500);
        }

        /**
         * Add a new shared object to the pool.
         * @param object
         */
        void add (const std::shared_ptr<void>& object)
        {
            if (std::find (pool.begin(), pool.end(), object) == pool.end())
            {
                std::lock_guard<std::mutex> lock (m);
                pool.push_back (object);
            }
        }

    private:
        /**
         * Check the pool. If this object has the only reference to one of the shared objects
         * release them.
         */
        void timerCallback() override
        {
            if (pool.empty())
                return;

            std::lock_guard<std::mutex> lock (m);
            pool.erase (std::remove_if (pool.begin(),
                            pool.end(),
                            [] (const std::shared_ptr<void>& object) {
                                return object.use_count() <= 1;
                            }),
                pool.end());
        }

    private:
        std::vector<std::shared_ptr<void>> pool;
        std::mutex m;
    };
}
