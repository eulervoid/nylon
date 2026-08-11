/*
 *  UndoController.h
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

    class UndoController
    {
    public:
        struct Components
        {
            wcas::Button *undo, *redo;
        };

        UndoController (Components components, StateManager& stateManager) : components (components),
                                                                             stateManager (stateManager)
        {
            auto* undo = components.undo;
            auto* redo = components.redo;

            if (undo)
                undo->setOnButtonClickFunction ([&stateManager]() {
                    stateManager.undo();
                });

            if (redo)
                redo->setOnButtonClickFunction ([&stateManager]() {
                    stateManager.redo();
                });
        }

    private:
        Components components;
        StateManager& stateManager;
    };
}
