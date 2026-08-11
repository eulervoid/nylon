/*
 *  BezierController.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "Nylon.h"

namespace wcas
{

    class BezierController
    {
    public:
        struct Components
        {
            wcas::Button *aReset, *bReset;
            wcas::BezierView *aView, *bView;
        };

        explicit BezierController (Components components) : components (components)
        {
            auto* aReset = components.aReset;
            auto* aView = components.aView;
            if (aReset && aView)
                aReset->setOnButtonClickFunction ([aView]() {
                    aView->reset (BezierView::Reset::leftForm);
                    aView->reset (BezierView::Reset::rightForm);
                });

            auto* bReset = components.bReset;
            auto* bView = components.bView;
            if (bReset && bView)
                bReset->setOnButtonClickFunction ([bView]() {
                    bView->reset (BezierView::Reset::leftForm);
                    bView->reset (BezierView::Reset::rightForm);
                });
        }

    private:
        Components components;
    };
}
