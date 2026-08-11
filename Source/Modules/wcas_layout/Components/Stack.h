/*
 *  Stack.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Stack : public Base
    {
    public:
        /**
         * Enum used to define how the children are positioned. Should be self explanitory
         */
        enum class Direction {
            leftRight,
            rightLeft,
            topBottom,
            bottomTop,
            horizontalEven,
            verticalEven
        };

        enum class ChildAlign {
            start,
            center,
            end
        };

        /**
         * Constructor
         * @param base
         * @param direction
         */
        Stack (Base* base, Direction direction, ChildAlign childAlign, int spaceBetween)
            : Base (base),
              direction (direction),
              childAlign (childAlign),
              childJustification (Justification (Justification::centred)),
              spaceBetween (spaceBetween)
        {
            switch (direction)
            {
                case Direction::leftRight:
                case Direction::horizontalEven:
                    switch (childAlign)
                    {
                        case ChildAlign::start:
                            childJustification = Justification (Justification::topLeft);
                            break;
                        case ChildAlign::center:
                            childJustification = Justification (Justification::centredLeft);
                            break;
                        case ChildAlign::end:
                            childJustification = Justification (Justification::bottomLeft);
                            break;
                    }
                    break;
                case Direction::rightLeft:
                    switch (childAlign)
                    {
                        case ChildAlign::start:
                            childJustification = Justification (Justification::topRight);
                            break;
                        case ChildAlign::center:
                            childJustification = Justification (Justification::centredRight);
                            break;
                        case ChildAlign::end:
                            childJustification = Justification (Justification::bottomRight);
                            break;
                    }
                    break;
                case Direction::topBottom:
                case Direction::verticalEven:
                    switch (childAlign)
                    {
                        case ChildAlign::start:
                            childJustification = Justification (Justification::topLeft);
                            break;
                        case ChildAlign::center:
                            childJustification = Justification (Justification::centredTop);
                            break;
                        case ChildAlign::end:
                            childJustification = Justification (Justification::topRight);
                            break;
                    }
                    break;
                case Direction::bottomTop:
                    switch (childAlign)
                    {
                        case ChildAlign::start:
                            childJustification = Justification (Justification::bottomLeft);
                            break;
                        case ChildAlign::center:
                            childJustification = Justification (Justification::centredBottom);
                            break;
                        case ChildAlign::end:
                            childJustification = Justification (Justification::bottomRight);
                            break;
                    }
                    break;
            }
        }

        /**
         * First defines the size of its children, then positions them according to the direction.
         */
        void resized() override
        {
            sizeChildren (removeFixedSizes (getPaddedBounds()));
            place (getChildren(), getPaddedBounds(), direction);
        }

    protected:
        /**
         * Positions a child inside some bounds.
         * @param child The component to position
         * @param in The bounds used to position the component relative to.
         */
        void position (Base* child, const juce::Rectangle<int>& in) override
        {
            child->setBounds (childJustification.appliedToRectangle (child->getBounds(), in));
        }

    private:
        /**
         * Removes absolute values from some bounds.
         * This method is used when sizing components proportionally.
         * The proportions are defined as proportional to the space that is not otherwise used by absolute sizes.
         * @param from The bounds to be used for laying out the children
         * @return The bounds minus all absolute sizes of the children.
         */

        juce::Rectangle<int> removeFixedSizes (const juce::Rectangle<int> from)
        {
            juce::Rectangle<int> newBounds = from;

            for (auto* component : getChildren())
            {
                if (auto* child = dynamic_cast<Base*> (component))
                {
                    auto jw = child->getJsonWidth();
                    auto jh = child->getJsonHeight();
                    auto w = static_cast<int> ((jw <= 1.f) ? std::roundf (jw * from.getWidth()) : jw);
                    auto h = static_cast<int> ((jh <= 1.f) ? std::roundf (jh * from.getHeight()) : jh);

                    switch (direction)
                    {
                        case Direction::leftRight:
                        case Direction::horizontalEven:
                        case Direction::rightLeft:

                            if (jw > 1)
                                newBounds.removeFromRight (static_cast<int> (jw));
                            else if (jw < 0.0f)
                                newBounds.removeFromRight (static_cast<int> (std::round (h * std::abs (jw))));

                            break;
                        case Direction::topBottom:
                        case Direction::bottomTop:
                        case Direction::verticalEven:

                            if (jh > 1)
                                newBounds.removeFromBottom (static_cast<int> (jh));
                            else if (jh < 0.0f)
                                newBounds.removeFromBottom (static_cast<int> (std::round (w * std::abs (jh))));

                            break;
                    }
                }
            }

            return newBounds;
        }

        /**
         * Defines the size of all children.
         * @param in The bounds to use as a reference (for relative values).
         */
        void sizeChildren (juce::Rectangle<int> in)
        {
            for (auto component : getChildren())
                if (auto* child = dynamic_cast<Base*> (component))
                {
                    auto newSize = size (child->getJsonWidth(), child->getJsonHeight(), in);
                    child->setSize (newSize[0], newSize[1]);
                }
        }

        /**
         * Positions all children in a specific manner.
         * @param children The list of children.
         * @param inBounds The bounds to use as a reference.
         * @param inDirection The strategy to use.
         */
        void place (const Array<Component*> children, juce::Rectangle<int> inBounds, Direction inDirection)
        {
            if (direction == Direction::horizontalEven || direction == Direction::verticalEven)
                distribute (children, inBounds, inDirection);
            else
                stack (children, inBounds, inDirection);
        }

        /**
         * Stacks the elements in the specified direction.
         * When elements are stacked, there will be no space left between them.
         * @param components The list of children/components.
         * @param inBounds The bounds to use as a reference.
         * @param inDirection The strategy to use.
         */
        void stack (const Array<Component*> components, juce::Rectangle<int> inBounds, Direction inDirection)
        {
            for (auto* component : components)
            {
                if (auto child = dynamic_cast<Base*> (component))
                {
                    position (child, inBounds);

                    switch (inDirection)
                    {
                        case Direction::leftRight:
                            inBounds.translate (child->getWidth() + spaceBetween, 0);
                            break;
                        case Direction::rightLeft:
                            inBounds.translate (-(child->getWidth() + spaceBetween), 0);
                            break;
                        case Direction::topBottom:
                            inBounds.translate (0, child->getHeight() + spaceBetween);
                            break;
                        case Direction::bottomTop:
                            inBounds.translate (0, -(child->getHeight() + spaceBetween));
                            break;
                        default:
                            break;
                    }
                }
            }
        }

        /**
         * Distributes the elements in the specified bounds.
         * The elements are either horizontically or vertically evenly distributed.
         * @param components The list of children/components.
         * @param inBounds The bounds to use as a reference.
         * @param inDirection The strategy to use.
         */
        void distribute (const Array<Component*> components, juce::Rectangle<int> inBounds, Direction inDirection)
        {
            if (inDirection != Direction::horizontalEven && inDirection != Direction::verticalEven)
                return;

            auto totalChildrenSize = 0;
            for (auto component : components)
                totalChildrenSize += (inDirection == Direction::horizontalEven) ? component->getWidth() : component->getHeight();

            auto inSize = (inDirection == Direction::horizontalEven) ? inBounds.getWidth() : inBounds.getHeight();
            int gap = static_cast<int> (std::round (static_cast<float> (inSize - totalChildrenSize) / static_cast<float> (components.size() - 1)));

            for (auto component : components)
            {
                if (auto child = dynamic_cast<Base*> (component))
                {
                    position (child, inBounds);

                    if (inDirection == Direction::horizontalEven)
                    {
                        inBounds.removeFromLeft (child->getWidth());
                        inBounds.removeFromLeft (gap);
                    }
                    else
                    {
                        inBounds.removeFromTop (child->getHeight());
                        inBounds.removeFromTop (gap);
                    }
                }
            }
        }

    private:
        Direction direction;
        ChildAlign childAlign;
        Justification childJustification;
        int spaceBetween;
    };
}
