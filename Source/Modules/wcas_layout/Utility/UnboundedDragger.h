/*
 *  UnboundedDragger.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class UnboundedDragger
    {
    public:
        void startUnboundedDrag()
        {
            lastDownPosition = Desktop::getInstance().getMainMouseSource().getLastMouseDownPosition();
            Desktop::getInstance().getMainMouseSource().enableUnboundedMouseMovement (true);
        }

        void endUnboundedDrag()
        {
            Desktop::getInstance().getMainMouseSource().setScreenPosition (lastDownPosition);
            Desktop::getInstance().getMainMouseSource().enableUnboundedMouseMovement (false);
        }

    private:
        juce::Point<float> lastDownPosition;
    };
}
