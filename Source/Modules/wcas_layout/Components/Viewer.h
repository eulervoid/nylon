/*
 *  Viewer.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Viewer : public Base
    {
    public:
        class Adaptor
        {
        public:
            Adaptor (ObservableTimer& uiTimer) : uiTimer (uiTimer) {}
            virtual ~Adaptor() = default;
            virtual std::shared_ptr<wcas::Base> create (Json elementTemplate, const Json& elementData) = 0;

        protected:
            ObservableTimer& uiTimer;
            WeakReference<Adaptor>::Master masterReference;
            friend class WeakReference<Adaptor>;
        };

        class Container : public Base
        {
        public:
            Container (ObservableTimer& uiTimer)
                : Base (uiTimer, "", "", 1, 1, { 0, 0, 0, 0 }, RectanglePlacement::doNotResize, false, ""),
                  resizeChildren (true)
            {
            }

            void setBoundsWithoutSizingChildren (juce::Rectangle<int> newBounds)
            {
                ScopedValueSetter<bool> svs (resizeChildren, false);
                setBounds (newBounds);
            }

            /**
             * Override from base class.
             * We want the children inside the container not be resized relative to the
             * container as a whole but only relative to the viewers bounds.
             * Since the flexbox is doing the positioning we only resize the component here.
             */
            void resized() override
            {
                if (resizeChildren)
                    for (auto* component : getChildren())
                        if (auto* child = dynamic_cast<Base*> (component))
                        {
                            auto newSize = size (child->getJsonWidth(), child->getJsonHeight(), getPaddedBounds());
                            child->setSize (newSize[0], newSize[1]);
                        }
            }

        private:
            bool resizeChildren;
        };

        class CleverViewport : public Viewport
        {
        public:
            void visibleAreaChanged (const Rectangle<int>& newVisibleArea) override
            {
                if (onVisibleAreaChanged)
                    onVisibleAreaChanged (newVisibleArea);
            }

            void setOnVisibleAreaChanged (std::function<void (Rectangle<int>)> newOnVisibleAreaChanged)
            {
                onVisibleAreaChanged = std::move (newOnVisibleAreaChanged);
            }

        private:
            std::function<void (Rectangle<int>)> onVisibleAreaChanged;
        };

        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            scrollBarBg = 0x2010000,
            scrollBarThumb = 0x2010001,
            messageColourId = 0x2010002
        };

        enum SizeIds {
            fontSize = 0x3020000
        };

        enum class Order {
            ascending,
            descending
        };

        /**
         * Constructor
         * @param base
         * @param labelString Text to be displayed.
         * @param align How to align the text.
         */
        Viewer (Base* base,
            Json elementTemplate,
            FlexBox::AlignContent alignContent,
            std::array<int, 4> contentPadding,
            bool resizeAfterLayout,
            const std::array<float, 2> spacing,
            String emptyMessage = "")
            : Base (base),
              viewportContainer (getTimer()),
              contentContainer (getTimer()),
              elementTemplate (std::move (elementTemplate)),
              resizeAfterLayout (resizeAfterLayout),
              spacing (spacing),
              emptyMessage (std::move (emptyMessage))
        {
            contentContainer.setPadding (contentPadding);
            addAndMakeVisible (viewport);
            viewportContainer.addAndMakeVisible (contentContainer);
            viewport.setViewedComponent (&viewportContainer, false);
            viewport.setScrollOnDragMode (Viewport::ScrollOnDragMode::all);
            viewport.setScrollBarsShown (true, false, false, false);

            if (isColourSpecified (Viewer::scrollBarBg))
                viewport.getVerticalScrollBar().setColour (ScrollBar::backgroundColourId, findColour (Viewer::scrollBarBg));

            if (isColourSpecified (Viewer::scrollBarThumb))
                viewport.getVerticalScrollBar().setColour (ScrollBar::ColourIds::thumbColourId, findColour (Viewer::scrollBarThumb));

            flexBox.flexDirection = FlexBox::Direction::row;
            flexBox.flexWrap = FlexBox::Wrap::wrap;
            flexBox.alignContent = alignContent;
            flexBox.alignItems = FlexBox::AlignItems::center;
            flexBox.justifyContent = FlexBox::JustifyContent::flexStart;
        }

        void paint (Graphics& g) override
        {
            Base::paint (g);

            if (viewElements.empty() && !emptyMessage.isEmpty())
            {
                if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                {
                    auto b = getPaddedBounds().toFloat();
                    auto textBounds = Rectangle<float> (b.proportionOfWidth (emptyMessageSize[0]), b.proportionOfHeight (emptyMessageSize[1]));

                    g.setColour (findColour (messageColourId));
                    g.setFont (look->getFont (look->getProperty (*this, Viewer::fontSize, 18), 0.01f));
                    g.drawFittedText (emptyMessage, wcas::rect::center (textBounds, b).toNearestInt(), Justification::centred, 8);
                }
            }
        }

        void resized() override
        {
            Base::resized();
            viewport.setBounds (getPaddedBounds());
            performLayout();
        }

        void addChildAndTakeOwnerShip (Component* child) override
        {
            addViewElement (std::shared_ptr<Base> (dynamic_cast<Base*> (child)), false);
        }

        void addViewElement (std::shared_ptr<Base> newElement, bool clearList)
        {
            if (clearList)
            {
                contentContainer.removeAllChildren();
                viewElements.clear();
            }

            newElement->setDebugDraw (debugDraw);

            viewElements.push_back (newElement);
            contentContainer.addAndMakeVisible (newElement.get());

            performLayout();
        }

        void setViewElements (std::vector<std::shared_ptr<Base>> newElements, bool clearList)
        {
            if (clearList)
            {
                contentContainer.removeAllChildren();
                viewElements.clear();
            }

            viewElements.insert (std::end (viewElements), std::begin (newElements), std::end (newElements));
            for (auto& viewElement : newElements)
            {
                viewElement->setDebugDraw (debugDraw);
                contentContainer.addAndMakeVisible (viewElement.get());
            }

            performLayout();
        }

        void setViewElementsFromJson (const Json& jsonDataArray, std::shared_ptr<Adaptor> adaptor, bool clearList)
        {
            if (!jsonDataArray.is_null() && jsonDataArray.is_array())
            {
                Component::SafePointer<Viewer> safeViewer (this);
                Thread::launch ([=, jsonTemplate = elementTemplate]() {
                    std::vector<std::shared_ptr<Base>> newElements;
                    if (jsonTemplate.size() > 1)
                        for (auto& elementData : jsonDataArray)
                        {
                            MessageManagerLock mml (Thread::getCurrentThread());
                            auto newElement = adaptor->create (jsonTemplate, elementData);
                            newElements.push_back (newElement);
                        }

                    MessageManager::callAsync ([=]() mutable {
                        if (safeViewer)
                        {
                            auto viewer = safeViewer.getComponent();
                            viewer->setViewElements (newElements, clearList);
                        }
                    });
                });
            }
            else if (clearList)
            {
                contentContainer.removeAllChildren();
                viewElements.clear();
                repaint();
            }
        }

        void performLayout()
        {
            if (viewElements.empty())
                return;

            auto b = viewport.getLocalBounds();
            if (resizeAfterLayout)
                b = b.withTrimmedRight (viewport.getScrollBarThickness());

            viewportContainer.setBounds (b);
            contentContainer.setBounds (viewportContainer.getLocalBounds());

            flexBox.items.clear();
            for (auto& viewElement : viewElements)
            {
                if (!viewElement->isVisible())
                    continue;

                flexBox.items.add (FlexItem (viewElement->getWidth(), viewElement->getHeight(), *viewElement).withAlignSelf (FlexItem::AlignSelf::flexStart));
                flexBox.items.add (FlexItem (spacing[0], viewElement->getHeight() + spacing[1]));
            }

            flexBox.performLayout (contentContainer.getPaddedBounds());

            if (resizeAfterLayout)
            {
                int bottom = 0;
                for (const auto& ve : viewElements)
                    if (ve->isVisible() && ve->getBottom() > bottom)
                        bottom = ve->getBottom();

                auto flexBounds = b.withBottom (bottom + contentContainer.getPadding()[3]);
                viewportContainer.setBoundsWithoutSizingChildren (flexBounds);
                contentContainer.setBoundsWithoutSizingChildren (flexBounds);
            }

            viewport.setOnVisibleAreaChanged ([this] (const Rectangle<int> newVisibleArea) {
                for (auto* c : contentContainer.getChildren())
                    if (auto* b = dynamic_cast<Base*> (c))
                        b->visit ([&] (Base* child) {
                            if (child->shouldIgnoreAutoVisibility())
                                return false;

                            auto childBoundsRelativeToContainer = contentContainer.getLocalArea (child, child->getLocalBounds());
                            auto visibleInContainer = newVisibleArea.intersects (childBoundsRelativeToContainer);
                            child->setVisible (visibleInContainer);

                            return !visibleInContainer;
                        },
                            true);
            });
        }

        void setDebugDraw (bool newDebugDraw) override
        {
            Base::setDebugDraw (newDebugDraw);
            contentContainer.setDebugDraw (newDebugDraw);
        }

        void rankByProperties (const String& what, const std::vector<Identifier>& sortProperties, Order order)
        {
            auto sArr = StringArray::fromTokens (String (what), " ");
            std::function<bool (const var&, const String&)> contains = [] (const var& p, const String& s) {
                return p.isString() && p.toString().toLowerCase().contains (s.toLowerCase());
            };

            std::for_each (std::begin (viewElements), std::end (viewElements), [&] (std::shared_ptr<Base>& e) {
                auto& properties = e->getProperties();
                int rank = 0;
                for (const auto& identifier : sortProperties)
                {
                    auto p = properties[identifier];
                    for (const auto& s : sArr)
                        if (contains (p, s))
                            rank++;
                        else if (p.isArray())
                            for (const auto& ps : *p.getArray())
                                if (contains (ps, s))
                                    rank++;
                }

                properties.set (Identifier ("rank"), rank);
            });

            sortByProperty (Identifier ("rank"), order);
        }

        void sortByProperty (const Identifier& sortProperty, Order order)
        {
            std::sort (std::begin (viewElements), std::end (viewElements), [=] (std::shared_ptr<Base>& a, std::shared_ptr<Base>& b) {
                auto propertyA = a->getProperties()[sortProperty];
                auto propertyB = b->getProperties()[sortProperty];

                if (propertyA.isString())
                    propertyA = propertyA.toString().toLowerCase();

                if (propertyB.isString())
                    propertyB = propertyB.toString().toLowerCase();

                if (propertyA.isVoid() || propertyB.isVoid())
                    return order == Order::ascending ? false : true;
                else if (order == Order::ascending)
                    return propertyA < propertyB;
                else if (order == Order::descending)
                    return propertyA > propertyB;
                else
                    return order == Order::ascending ? false : true;
            });

            performLayout();
            viewport.visibleAreaChanged (viewport.getViewArea());
        }

        void linkUiState (ValueTree& state) override
        {
            Base::linkUiState (state);
            for (auto& element : viewElements)
                element->linkUiState (state);
        }

        std::vector<std::shared_ptr<Base>>& getViewElements()
        {
            return viewElements;
        }

        Json getTemplate()
        {
            return elementTemplate;
        }

        void setEmptyMessageSize (std::array<float, 2> newEmptyMessageSize)
        {
            emptyMessageSize = newEmptyMessageSize;
        }

        void scrollTo (Base* element)
        {
            viewport.setViewPosition (element->getBoundsInParent().getPosition());
        }

    protected:
        Component* find (const String& id) override
        {
            return contentContainer.find (id);
        }

    private:
        CleverViewport viewport;
        FlexBox flexBox;
        Container viewportContainer, contentContainer;
        Json elementTemplate;
        bool resizeAfterLayout;
        std::array<float, 2> spacing;
        std::vector<std::shared_ptr<Base>> viewElements;
        String emptyMessage;
        std::array<float, 2> emptyMessageSize { 0.8f, 0.8f };
    };
}
