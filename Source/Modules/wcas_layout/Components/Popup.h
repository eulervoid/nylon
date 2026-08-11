/*
 *  Popup.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Popup : public Component
    {
    public:
        /**
         * A simple item baseclass for our own popup class.
         */
        class Item
            : public Component
        {
        public:
            Item (std::function<void()> onSelect)
                : onSelect (onSelect),
                  selected (false)
            {
            }

            bool isSelected()
            {
                return selected;
            }

            void setSelected (bool selected)
            {
                this->selected = selected;
                if (selected && onSelect)
                    onSelect();
            }

        private:
            std::function<void()> onSelect;
            bool selected;
        };

        /**
         * A simple text item.
         */
        class StringItem
            : public Item
        {
        public:
            StringItem (String text, const std::function<void()>& onSelect)
                : Item (onSelect),
                  text (text)
            {
            }

            void paint (Graphics& g) override
            {
                if (isSelected())
                    g.setColour (Colours::grey);
                else
                    g.setColour (Colours::white);
                g.drawFittedText (text, getLocalBounds(), Justification::centred, 1);
            }

        private:
            String text;
        };

        Popup (bool modal)
            : modal (modal)
        {
        }

        /**
         * Add a new item to the popup.
         * @param item
         */
        void addItem (Item& item)
        {
            item.addMouseListener (this, true);
            addAndMakeVisible (item);
            items.push_back (&item);
            selectItem (items.front());
        }

        /**
         * Select an item by index.
         * @param idx
         */
        void selectItem (int idx)
        {
            if (items.size() > 0 && idx >= 0 && idx < items.size())
                selectItem (items[idx]);
        }

        /**
         * Select an item by reference.
         * @param item
         */
        void selectItem (Item* item)
        {
            for (auto i : items)
                i->setSelected (i == item);
        }

        /**
         * Adds the menu to another base component.
         * The size will be calculated according to the dimensions
         * of the component the menu gets attached to.
         * @param attachTo
         */
        void showAttachedTo (Base* attachTo)
        {
            if (isCurrentlyModal())
            {
                exit (0);
                return;
            }

            if (!attachTo)
                return;

            if (!getParentComponent())
                if (auto* layout = attachTo->getLayout())
                    layout->addAndMakeVisible (this);

            if (auto* parent = getParentComponent())
            {
                auto b = parent->getLocalArea (attachTo, attachTo->getLocalBounds());
                auto height = 18;
                setBounds (b.getX(), b.getBottom(), b.getWidth(), height);
                layoutItems();

                if (modal)
                    enterModalState();
            }
        }

        /**
         * Simple paint override.
         * @param g
         */
        void paint (Graphics& g) override
        {
            g.fillAll (Colours::green);
        }

        /**
         * Overriden method.
         * Gets called, when component is modal and the user attempts to click somewhere else.
         */
        void inputAttemptWhenModal() override
        {
            exit (0);
        }

        /**
         * Mouse down event.
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            for (auto&& i : items)
                if (event.eventComponent == i)
                    selectItem (i);
            exit (1);
        }

        void leave()
        {
            exit (0);
        }

    private:
        /**
         * Position items.
         */
        void layoutItems()
        {
            auto num = getNumChildComponents();
            auto b = getLocalBounds().toFloat();
            auto height = b.getHeight() / num;
            for (auto&& item : getChildren())
                item->setBounds (b.removeFromTop (height).toNearestInt());
        }

        /**
         * Exits modal state, if in modal state.
         * @param exitCode
         */
        void exit (int exitCode)
        {
            removeFromParent();

            if (modal)
                exitModalState (exitCode);
        }

        /**
         * Remove component from parent if it has one.
         */
        void removeFromParent()
        {
            if (auto parent = getParentComponent())
                parent->removeChildComponent (this);
        }

    private:
        std::vector<Item*> items;
        bool modal;
    };
}
