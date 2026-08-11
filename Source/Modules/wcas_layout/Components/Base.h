/*
 *  Base.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Layout;

    class Base : public Component,
                 public UiStateObserver,
                 public AudioStateObserver,
                 protected DynamicSizer
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            backgroundColourId = 0x2000000,
            outlineColourId = 0x2000001,
            backgroundHighlightedColourId = 0x2000002,
            overlayColourId = 0x2000003
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            border = 0x3000000,
            cornerRadius = 0x3000001
        };

        /**
         * Basic constructor
         * The mouse listener is added explicitly to receive events from nested components.
         * @param id ID for this component. Extracted from json layout file. Use find() to get a component with the specified id.
         * @param jsonWidth Relative or absolute width defined in json layout file. Used for resizing. Usually not a users concern.
         * @param jsonHeight Relative or absolute height defined in json layout file. Used for resizing. Usually not a users concern.
         * @param padding Inset of the content of this component.
         * @param anchor Defines where this class will be positioned in relation to it's parent
         */
        Base (ObservableTimer& uiTimer,
            const String& id,
            const String& parameterGroup,
            float jsonWidth,
            float jsonHeight,
            const std::array<int, 4>& padding,
            const RectanglePlacement& anchor,
            bool clickable,
            const String& tooltip)
            : AudioStateObserver (uiTimer),
              jsonWidth (jsonWidth),
              jsonHeight (jsonHeight),
              padding (padding),
              anchor (anchor),
              activeInGroup (false),
              clickable (clickable),
              tooltip (tooltip),
              debugDraw (false),
              drawInactiveOverlay (false),
              onClick (nullptr)
        {
            setFocusContainerType (FocusContainerType::keyboardFocusContainer);
            setParameterGroup (parameterGroup);
            setComponentID (id);
            setInterceptsMouseClicks (clickable, true);

            if (!tooltip.isEmpty())
            {
                registerUiParameterId ("/tooltip/header");
                registerUiParameterId ("/tooltip/content");
            }
        }

        /**
         * Copy constructor.
         * The copy constructor uses some methods of juces component to copy things like user defined properties or juce colours.
         * The mouse listener is added explicitly to receive events from nested components.
         * @param base The class to copy.
         */
        explicit Base (Base* base)
            : Base (base->getTimer(),
                  base->getComponentID(),
                  base->getParameterGroup(),
                  base->getJsonWidth(),
                  base->getJsonHeight(),
                  base->getPadding(),
                  base->getAnchor(),
                  base->isClickable(),
                  base->getTooltip())
        {
            activeInGroup = base->isActiveInGroup();
            setExplicitFocusOrder (base->getExplicitFocusOrder());
            setTooltip (base->getTooltip());
            setVisible (base->isVisible());
            setAlpha (base->getAlpha());
            getProperties() = base->getProperties();
            base->copyAllExplicitColoursTo (*this);
            setInterceptsMouseClicks (clickable, true);
            setIgnoreAutoVisibility (base->shouldIgnoreAutoVisibility());
        }

        /**
         * Adds a child to this component and takes ownership of the component.
         * Be careful with this method and make sure nobody already owns it.
         * @param child This has to be a raw pointer without any owner!
         */
        virtual void addChildAndTakeOwnerShip (Component* child)
        {
            ownedChildren.push_back (std::unique_ptr<Component> (child));
            addChildComponent (child);
        }

        /**
         * Removes all owned children.
         * Be careful when calling this.
         * There might be references to existing components that might dangle afterwards.
         */
        void removeAllOwnedChildren()
        {
            for (auto& child : ownedChildren)
            {
                removeChildComponent (child.get());
                child.reset (nullptr);
            }
        }

        /**
         * Draw the component with its assigned look and feel class.
         * @param g
         */
        void paint (Graphics& g) override
        {
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawBase (g, *this);
        }

        /**
         * Mainly just used for debug purposes.
         * @param g
         */
        void paintOverChildren (Graphics& g) override
        {
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawBaseOverChildren (g, *this);

            if (drawInactiveOverlay && isColourSpecified (wcas::Base::overlayColourId))
            {
                g.setColour (findColour (wcas::Base::overlayColourId).withAlpha (.5f));
                g.fillAll();
            }

            if (debugDraw)
            {
                Colour c = Colours::pink;
                g.setColour (c.withAlpha (.5f));
                g.drawRect (getLocalBounds(), 1);
                g.setColour (c.withAlpha (.25f));
                g.drawRect (getPaddedBounds(), 1);
            }
        }

        /**
         * Resize and reposition components in this components bounds minus the padding.
         */
        void resized() override
        {
            for (auto* component : getChildren())
            {
                if (auto* child = dynamic_cast<Base*> (component))
                {
                    auto p = getPaddedBounds();
                    auto newSize = DynamicSizer::size (child->getJsonWidth(), child->getJsonHeight(), p);
                    child->setSize (newSize[0], newSize[1]);
                    position (child, p);
                }
            }
        }

        void mouseDown (const MouseEvent& event) override
        {
            if (isClickable() && !clickStateIsDown)
            {
                repaint();
                clickStateIsDown = true;
            }
        }

        void mouseEnter (const MouseEvent& event) override
        {
            displayTooltip();
        }

        void mouseUp (const MouseEvent& event) override
        {
            if (!getWantsKeyboardFocus())
                Component::unfocusAllComponents();

            if (isClickable())
            {
                if (onClick)
                    onClick (event);
                repaint();
                clickStateIsDown = false;
            }
        }

        /**
         * Template method to finding components by id.
         * The ids refers to the IDs in the json layout file.
         * A complete list has yet to be created.
         * @tparam T The type of the component specified by id.
         * @param id The id of the component, set in the json layout file.
         * @return Returns a casted pointer to the component.
         */
        template <typename T>
        T* find (const String& id)
        {
            auto* found = find (id);
            if (auto* casted = dynamic_cast<T*> (found))
                return casted;

            // If you hit this, you need to check if you are casting to the wrong type
            // or if your layout actually contains a component with the given ID.
            DBG (id);
            jassertfalse;
            return nullptr;
        }

        /**
         * Like find but for a list of objects rather than just one.
         * @tparam T
         * @param ids
         * @return A vector of pointers to components.
         */
        template <typename T>
        std::vector<T*> findAll (std::vector<String>& ids)
        {
            std::vector<Component*> elements;
            elements.resize (ids.size(), nullptr);
            findAll (ids, elements);

            std::vector<T*> castedElements;
            for (auto* element : elements)
                if (auto* casted = dynamic_cast<T*> (element))
                    castedElements.push_back (casted);
                else
                    // If you hit this, you need to check if you are casting to the wrong type
                    // or if your layout actually contains a component with the given ID.
                    jassertfalse;

            return castedElements;
        }

        /**
         * Recursive method to find a component with a specific ID.
         * @param id    The components id defined in the json layout file.
         * @return      Hopefully at some point the component you wish to find.
         */
        virtual Component* find (const String& id)
        {
            if (auto* found = findChildWithID (StringRef (id)))
                return found;

            for (auto* child : getChildren())
                if (auto c = dynamic_cast<Base*> (child))
                    if (auto* result = c->find (id))
                        return result;

            return nullptr;
        }

        /**
         * Like find, but searches for list of elements which will be written to a vector.
         * @param ids
         * @param elements
         */
        void findAll (std::vector<String>& ids, std::vector<Component*>& elements)
        {
            for (const auto& id : ids)
                if (auto* found = findChildWithID (StringRef (id)))
                {
                    auto idx = distance (ids.begin(), std::find (ids.begin(), ids.end(), id));
                    if (idx >= 0 && idx < elements.size())
                        elements[idx] = found;
                }

            for (auto* child : getChildren())
                if (auto c = dynamic_cast<Base*> (child))
                    c->findAll (ids, elements);
        }

        /**
         * Recursive getter.
         * @return
         */
        virtual Layout* getLayout()
        {
            if (auto* parent = dynamic_cast<Base*> (getParentComponent()))
                return parent->getLayout();
            else
            {
                DBG ("Could not find a top level layout component.");
                return nullptr;
            }
        }

        /**
         * Recursive getter.
         * @return
         */
        virtual std::vector<Path> getMpeIcons()
        {
            if (auto* parent = dynamic_cast<Base*> (getParentComponent()))
                return parent->getMpeIcons();
            else
            {
                DBG ("Could not find a top level layout component.");
                return {};
            }
        }

        /**
         * @return Json defined width. Can be relative or absolute.
         */
        float getJsonWidth() const
        {
            return jsonWidth;
        }

        /**
         * @return Json defined height. Can be relative or absolute.
         */
        float getJsonHeight() const
        {
            return jsonHeight;
        }

        /**
         * @return The padding in the form [left, right, top, bottom]
         */
        const std::array<int, 4>& getPadding() const
        {
            return padding;
        }

        void setPadding (const std::array<int, 4>& padding)
        {
            this->padding = padding;
        }

        /**
         * @return RectanglePlacement used to position this component.
         */
        RectanglePlacement getAnchor() const
        {
            return anchor;
        }

        /**
         * Defines the status of this component inside its group.
         * @param activeInGroup Either active or not active.
         */
        virtual void setActiveInGroup (bool activeInGroup)
        {
            if (this->activeInGroup != activeInGroup)
            {
                this->activeInGroup = activeInGroup;
                repaint();
            }
        }

        /**
         * Simple getter.
         * @return Active or not active.
         */
        bool isActiveInGroup()
        {
            return activeInGroup;
        }

        /**
         * @return The bounds of this component reduced by it's padding.
         */
        juce::Rectangle<int> getPaddedBounds()
        {
            juce::Rectangle<int> paddedBounds (getLocalBounds());

            paddedBounds.removeFromLeft (roundToIntAccurate (padding[0]));
            paddedBounds.removeFromRight (roundToIntAccurate (padding[1]));
            paddedBounds.removeFromTop (roundToIntAccurate (padding[2]));
            paddedBounds.removeFromBottom (roundToIntAccurate (padding[3]));

            return paddedBounds;
        }

        void linkUiState (ValueTree& state) override
        {
            UiStateObserver::linkUiState (state);
            for (auto* child : getChildren())
                if (auto* c = dynamic_cast<Base*> (child))
                    c->linkUiState (state);
        }

        /**
         * Link a list of parameters to ui parameters with the same path.
         * The path is a combination of parameterGroup and parameterId.
         * @param parameters
         */
        void linkParameters (std::vector<FaustPluginParameter*> parameters) override
        {
            AudioStateObserver::linkParameters (parameters);
            for (auto* child : getChildren())
                if (auto* c = dynamic_cast<Base*> (child))
                    c->linkParameters (parameters);
        }

        bool drawsInactiveOverlay()
        {
            return drawInactiveOverlay;
        }

        void setDrawInactiveOverlay (bool shouldDraw)
        {
            drawInactiveOverlay = shouldDraw;
            repaint();
        }

        /**
         * Enables drawing inactive overlay mode.
         * @param debugDraw
         */
        void toggleDrawInactiveOverlay()
        {
            drawInactiveOverlay = !drawInactiveOverlay;
            repaint();
        }

        /**
         * Enables a debug drawing mode.
         * @param debugDraw
         */
        virtual void setDebugDraw (bool newDebugDraw)
        {
            debugDraw = newDebugDraw;

            for (auto* child : getChildren())
                if (auto c = dynamic_cast<Base*> (child))
                    c->setDebugDraw (debugDraw);
        }

        /**
         * Set an onCLick lambda.
         * @param onClick
         */
        virtual void setOnClickFunction (std::function<void (const MouseEvent& event)> onClick)
        {
            this->onClick = std::move (onClick);
        }

        bool isClickable()
        {
            return clickable;
        }

        void setClickable (bool newClickable)
        {
            clickable = newClickable;
            setInterceptsMouseClicks (clickable, false);
        }

        virtual void startDrag (int id)
        {
            for (auto* child : getChildren())
                if (auto c = dynamic_cast<Base*> (child))
                    c->startDrag (id);
        }

        virtual void endDrag()
        {
            for (auto* child : getChildren())
                if (auto c = dynamic_cast<Base*> (child))
                    c->endDrag();
        }

        void setTooltip (const String& tooltip)
        {
            this->tooltip = tooltip;
        }

        String getTooltip()
        {
            return tooltip;
        }

        void visit (std::function<bool (Base* component)> visitor, bool abortOnResult)
        {
            if (visitor (this) && abortOnResult)
                return;

            for (auto* child : getChildren())
                if (auto* c = dynamic_cast<Base*> (child))
                    c->visit (visitor, abortOnResult);
        }

        virtual void setOnFocusGained (const std::function<void (Base*)>& func)
        {
            jassert (onFocusGained == nullptr);
            onFocusGained = func;
        }

        void setOnFocusLost (const std::function<void (Base*)>& func)
        {
            jassert (onFocusLost == nullptr);
            onFocusLost = func;
        }

        void focusGained (FocusChangeType cause) override
        {
            if (onFocusGained)
                onFocusGained (this);
        }

        void focusLost (FocusChangeType cause) override
        {
            if (onFocusLost)
                onFocusLost (this);
        }

        void setJsonSize (float newJsonWidth, float newJsonHeight)
        {
            jsonWidth = newJsonWidth;
            jsonHeight = newJsonHeight;
            repaint();
        }

        void setIgnoreAutoVisibility (bool shouldIgnoreAutoVisibility)
        {
            ignoreAutoVisibility = shouldIgnoreAutoVisibility;
        }

        bool shouldIgnoreAutoVisibility()
        {
            return ignoreAutoVisibility;
        }

    protected:
        /**
         * Positions a child of this component based on its anchor in relation to some bounds.
         * @param child The child to set the position of.
         * @param in The bounds to use as a reference.
         */
        virtual void position (Base* child, const juce::Rectangle<int>& in)
        {
            child->setBounds (child->getAnchor().appliedTo (child->getBounds(), in));
        }

        void displayTooltip()
        {
            if (tooltip.isEmpty())
            {
                if (auto* parent = dynamic_cast<Base*> (getParentComponent()))
                    parent->displayTooltip();
            }
            else
                setParameterFromUi ("/tooltip/content", String (tooltip));
        }

    private:
        std::vector<std::unique_ptr<Component>> ownedChildren;
        float jsonWidth, jsonHeight;
        std::array<int, 4> padding;
        RectanglePlacement anchor;
        bool activeInGroup, clickable;
        String tooltip;

    protected:
        bool debugDraw;
        bool drawInactiveOverlay;
        bool clickStateIsDown { false };
        bool ignoreAutoVisibility { false };
        std::function<void (const MouseEvent& event)> onClick;
        std::function<void (Base*)> onFocusGained;
        std::function<void (Base*)> onFocusLost;
    };
}
