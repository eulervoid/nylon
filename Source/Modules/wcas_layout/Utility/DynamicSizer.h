/*
 *  DynamicSizer.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class DynamicSizer
    {
    public:
        virtual ~DynamicSizer() = default;

    protected:
        /**
         * Sets the size of a child of this component based on its jsonWidth and jsonHeight in relation to some bounds.
         * @param child The child to set the size of.
         * @param in The bounds to use as a reference frame.
         */
        virtual std::array<int, 2> size (float jw, float jh, const juce::Rectangle<int>& in)
        {
            auto w = static_cast<int> ((jw <= 1.f) ? std::roundf (jw * in.getWidth()) : jw);
            auto h = static_cast<int> ((jh <= 1.f) ? std::roundf (jh * in.getHeight()) : jh);

            if (jw < 0.f)
                w = static_cast<int> (std::round (h * std::abs (jw)));
            else if (jh < 0.f)
                h = static_cast<int> (std::round (w * std::abs (jh)));

            return { w, h };
        }
    };
}
