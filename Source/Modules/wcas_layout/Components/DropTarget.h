/*
 *  DropTarget.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class DropTarget : public Base,
                       public FileDragAndDropTarget
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            textColourId = 0x2030000
        };

        /**
         * Constructor
         * @param base
         * @param labelString Text to be displayed.
         * @param align How to align the text.
         */
        explicit DropTarget (Base* base) : Base (base)
        {
        }

        void paint (Graphics& g) override
        {
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawDropTarget (g, *this);
        }

        bool isInterestedInFileDrag (const StringArray& files) override
        {
            return files.size() == 1;
        }

        void fileDragEnter (const StringArray& files, int x, int y) override
        {
            over = true;
            repaint();
        }

        void fileDragExit (const StringArray& files) override
        {
            over = false;
            repaint();
        }

        void filesDropped (const StringArray& files, int x, int y) override
        {
            if (onFilesDropped)
                onFilesDropped (files, x, y);

            over = false;
            repaint();
        }

        [[nodiscard]] const String& getText() const
        {
            return text;
        }

        void setText (const String& newText)
        {
            text = newText;
        }

        [[nodiscard]] const std::array<float, 2>& getDashLengths() const
        {
            return dashLengths;
        }

        void setDashLengths (const std::array<float, 2>& newDashLengths)
        {
            dashLengths = newDashLengths;
        }

        [[nodiscard]] const String& getOverText() const
        {
            return overText;
        }

        void setOverText (const String& newOverText)
        {
            overText = newOverText;
        }

        [[nodiscard]] bool isOver() const
        {
            return over;
        }

    public:
        std::function<void (const StringArray& files, int x, int y)> onFilesDropped;

    private:
        String text, overText;
        bool over { false };
        std::array<float, 2> dashLengths { 0, 0 };
    };
}
