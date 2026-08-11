/*
 *  Chooseable.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{
    class Chooseable
    {
    public:
        explicit Chooseable (int size) : idx (0),
                                         size (size),
                                         enabled (true)
        {
        }

        /**
         * Counts to the next index.
         * @return The next index.
         */
        int chooseNext()
        {
            idx = clampIndex (idx + 1);
            return idx;
        }

        /**
         * Counts to the previous index.
         * @return The previous index.
         */
        int choosePrevious()
        {
            idx = clampIndex (idx - 1);
            return idx;
        }

        /**
         * Sets a new maximum size of this chooseable.
         * @param newSize
         * @return Returns the new index. The index may change due to a smaller size.
         */
        int setChoiceSize (int newSize)
        {
            idx = clampIndex (newSize);
            return idx;
        }

        /**
         * Sets a new selected index.
         * @param newIndex
         * @return Returns the new index. This might be adjusted due to the set size.
         */
        int setChoiceIndex (int newIndex)
        {
            idx = clampIndex (newIndex);
            return idx;
        }

        /**
         * Getter
         * @return
         */
        int getCurrentChoiceIndex()
        {
            return idx;
        }

        void enableChoice()
        {
            enabled = true;
        }

        void disableChoice()
        {
            enabled = false;
        }

        bool isChoiceEnabled()
        {
            return enabled;
        }

    private:
        /**
         * Clamps the index between 0 and size.
         * @param newIdx The index you want to get checked.
         * @return The new index.
         */
        int clampIndex (int newIdx)
        {
            if (size > 0)
            {
                if (newIdx > size - 1)
                    newIdx = 0;
                if (newIdx < 0)
                    newIdx = size - 1;

                if (newIdx != idx)
                    return newIdx;
                else
                    return idx;
            }
            else
                return 0;
        }

    private:
        int idx, size;
        bool enabled;
    };
}
