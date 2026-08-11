/*
 *  Overlay.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Overlay : public Base
    {
    public:
        /**
         * Constructor
         * @param base
         * @param labelString Text to be displayed.
         * @param align How to align the text.
         */
        Overlay (Base* base, bool hideOnClick) : Base (base),
                                                 hideOnClick (hideOnClick)
        {
            setHideOnClick (hideOnClick);
        }

        void setHideOnClick (bool shouldHide)
        {
            hideOnClick = shouldHide;

            if (shouldHide)
                setOnClickFunction ([this] (const MouseEvent& event) {
                    this->setVisible (false);
                });
            else
                setOnClickFunction (nullptr);
        }

    private:
        bool hideOnClick;
    };
}
