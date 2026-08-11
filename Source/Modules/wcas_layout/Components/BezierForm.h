/*
 *  BezierForm.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    /**
    * The class represents the unity of three bezier points. One knot and two handles.
    */
    class Node : private ComponentListener,
                 private MouseListener,
                 public AudioStateObserver
    {
    public:
        class Listener
        {
        public:
            virtual ~Listener() = default;
            virtual void virtualPositionUpdated (Node* node) {};
            virtual void viewPositionUpdated (Node* node) {};
            virtual void knotPressed (Node* node) {};
            virtual void nodeMoved (Node* node) {};
            virtual void nodeClicked (Node* node) {};
        };

        /**
         * Constructor.
         * @param parent
         * @param knotPosition
         * @param offsetLeft
         * @param offsetRight
         */
        Node (ObservableTimer& uiTimer, const String& parameterId, Component& parent)
            : AudioStateObserver (uiTimer),
              parent (parent),
              linked (true),
              active (false),
              selected (false),
              temporarySelected (false),
              loopBlock (false),
              dragging (false)
        {
            knotxId = parameterId + "/knot/x";
            knotyId = parameterId + "/knot/y";
            leftxId = parameterId + "/left/x";
            leftyId = parameterId + "/left/y";
            rightxId = parameterId + "/right/x";
            rightyId = parameterId + "/right/y";

            registerParameter (knotxId);
            registerParameter (knotyId);
            registerParameter (leftxId);
            registerParameter (leftyId);
            registerParameter (rightxId);
            registerParameter (rightyId);

            handleList.reserve (3);
            handleList.push_back (&knot);
            handleList.push_back (&left);
            handleList.push_back (&right);

            for (auto* handle : handleList)
            {
                handle->addMouseListener (this, false);
                handle->addComponentListener (this);
                parent.addAndMakeVisible (handle);
            }

            setSelected (selected);
            setActive (active);
        }

        /**
         * Reset the transformation matrix.
         * This will also recalculate the view points on the basis of the virtual points.
         * @param transform
         */
        void resetTransform (const AffineTransform& transform)
        {
            this->transform = transform;
            resetHandlesFromVirtualPositions();
        }

        /**
         * This function is used by the bezier forms hittest override.
         * It checks if the point to test is inside a certain radius
         * of any of the handles of this node
         * @param toTest
         * @param maxDistance
         * @return
         */
        bool hitTest (const juce::Point<float>& toTest, float maxDistance)
        {
            if (toTest.getDistanceFrom (getViewLeftPos()) < maxDistance)
                return true;
            else
                return toTest.getDistanceFrom (getViewRightPos()) < maxDistance;
        }

        /**
         * Adds a Node::Listener.
         * @param listener
         */
        void addListener (Listener* listener)
        {
            listeners.push_back (listener);
        }

        juce::Point<float> getVirtualKnotPos()
        {
            if (std::isnan (knotPos.getX()) || std::isnan (knotPos.getY()))
                return { 0, 0 };
            else
                return knotPos;
        }

        juce::Point<float> getVirtualLeftPos()
        {
            if (std::isnan (leftPos.getX()) || std::isnan (leftPos.getY()))
                return { 0, 0 };
            else
                return leftPos;
        }

        juce::Point<float> getVirtualRightPos()
        {
            if (std::isnan (rightPos.getX()) || std::isnan (rightPos.getY()))
                return { 0, 0 };
            else
                return rightPos;
        }

        juce::Point<float> getViewKnotPos()
        {
            return getVirtualKnotPos().transformedBy (transform);
        }

        juce::Point<float> getViewLeftPos()
        {
            return getVirtualLeftPos().transformedBy (transform);
        }

        juce::Point<float> getViewRightPos()
        {
            return getVirtualRightPos().transformedBy (transform);
        }

        /**
         * Signalling whether this node is part of and active bezier form.
         * Active means the user is currently editing this form.
         * @param active
         */
        void setActive (bool active)
        {
            this->active = active;
            if (active)
                knot.setVisible (true);
            else
            {
                for (auto* handle : handleList)
                    handle->setVisible (false);
                setSelected (false);
            }
        }

        bool isActive()
        {
            return active;
        }

        /**
         * Signalling whether this node is selected or not.
         * @param selected If true, all handles will be visible.
         */
        void setSelected (bool selected)
        {
            this->selected = selected;
            setHandleVisibility();
        }

        bool isSelected()
        {
            return isActive() && (selected || temporarySelected);
        }

        /**
         * Used for temporarly selecting all nodes.
         * @param temporarySelected
         */
        void setTemporarySelected (bool temporarySelected)
        {
            this->temporarySelected = temporarySelected;
            setHandleVisibility();
        }

        void parameterUpdated() override
        {
            disableHandleListeners();

            if (auto* p = getParameter (knotxId))
                knotPos.setX (p->getValueDenormalized());

            if (auto* p = getParameter (knotyId))
                knotPos.setY (p->getValueDenormalized());

            if (auto* p = getParameter (leftxId))
                leftPos.setX (p->getValueDenormalized());

            if (auto* p = getParameter (leftyId))
                leftPos.setY (p->getValueDenormalized());

            if (auto* p = getParameter (rightxId))
                rightPos.setX (p->getValueDenormalized());

            if (auto* p = getParameter (rightyId))
                rightPos.setY (p->getValueDenormalized());

            leftOffset.setEnd (leftPos - knotPos);
            rightOffset.setEnd (rightPos - knotPos);

            repositionHandles();

            if (!isMouseButtonDown())
                signalVirtualPositionUpdated();

            enableHandleListeners();
        }

        void setVirtualPositions (const juce::Point<float>& leftPos, const juce::Point<float>& knotPos, const juce::Point<float>& rightPos)
        {
            this->leftPos = leftPos;
            this->knotPos = knotPos;
            this->rightPos = rightPos;

            leftOffset.setEnd (leftPos - knotPos);
            rightOffset.setEnd (rightPos - knotPos);

            resetHandlesFromVirtualPositions();
        }

        /**
         * Updates all parameters to the current values.
         * This may look like only the knot is going to be updated.
         * But an update to the knob automatically triggers an update to the left and right handle.
         */
        void updateAllParameters()
        {
            updateParameter (knotxId, knotPos.getX());
            updateParameter (knotyId, knotPos.getY());
            updateParameter (leftxId, leftPos.getX());
            updateParameter (leftyId, leftPos.getY());
            updateParameter (rightxId, rightPos.getX());
            updateParameter (rightyId, rightPos.getY());
        }

        void beginChangeGesture()
        {
            beginChangeGestureFor (knotxId);
            beginChangeGestureFor (knotyId);
            beginChangeGestureFor (leftxId);
            beginChangeGestureFor (leftyId);
            beginChangeGestureFor (rightxId);
            beginChangeGestureFor (rightyId);
        }

        void endChangeGesture()
        {
            endChangeGestureFor (knotxId);
            endChangeGestureFor (knotyId);
            endChangeGestureFor (leftxId);
            endChangeGestureFor (leftyId);
            endChangeGestureFor (rightxId);
            endChangeGestureFor (rightyId);
        }

    private:
        /**
         * ComponentListener override
         * This is where the magic happens, when user interaction is involved.
         * Most of this is repositioning the handles around the knot.
         * @param component
         * @param wasMoved
         * @param wasResized
         */
        void componentMovedOrResized (Component& component, bool wasMoved, bool wasResized) override
        {
            disableHandleListeners();

            if (&component == &knot)
            {
                knotPos = viewToVirtual (knot.getCentre().toFloat());
                leftPos = knotPos + leftOffset.getEnd();
                rightPos = knotPos + rightOffset.getEnd();
                updateParameter (knotxId, knotPos.getX());
                updateParameter (knotyId, knotPos.getY());
                updateParameter (leftxId, leftPos.getX());
                updateParameter (leftyId, leftPos.getY());
                updateParameter (rightxId, rightPos.getX());
                updateParameter (rightyId, rightPos.getY());
            }
            else if (&component == &left)
            {
                leftPos = viewToVirtual (left.getCentre().toFloat());
                leftOffset.setEnd (leftPos - knotPos);
                rightOffset.setEnd (leftOffset.getPointAlongLine (-rightOffset.getLength()));
                rightPos = knotPos + rightOffset.getEnd();
                updateParameter (leftxId, leftPos.getX());
                updateParameter (leftyId, leftPos.getY());
                updateParameter (rightxId, rightPos.getX());
                updateParameter (rightyId, rightPos.getY());
            }
            else if (&component == &right)
            {
                rightPos = viewToVirtual (right.getCentre().toFloat());
                rightOffset.setEnd (rightPos - knotPos);
                leftOffset.setEnd (rightOffset.getPointAlongLine (-leftOffset.getLength()));
                leftPos = knotPos + leftOffset.getEnd();
                updateParameter (leftxId, leftPos.getX());
                updateParameter (leftyId, leftPos.getY());
                updateParameter (rightxId, rightPos.getX());
                updateParameter (rightyId, rightPos.getY());
            }

            enableHandleListeners();

            parent.repaint();
        }

        /**
         * Moves the handles to their correct positions in view space.
         */
        void repositionHandles()
        {
            knot.setCentrePosition (accuratePointConversion (virtualToView (knotPos)));
            left.setCentrePosition (accuratePointConversion (virtualToView (leftPos)));
            right.setCentrePosition (accuratePointConversion (virtualToView (rightPos)));
        }

        juce::Point<int> accuratePointConversion (const juce::Point<float>& p)
        {
            return { roundToIntAccurate (p.x), roundToIntAccurate (p.y) };
        }

        /**
         * Set the new audio parameter value.
         * @param id
         * @param value
         */
        void updateParameter (const String& id, float value)
        {
            if (auto* p = getParameter (id))
                p->setValueDenormalized (value);
        }

        /**
         * Reposition the view points/handles.
         */
        void resetHandlesFromVirtualPositions()
        {
            disableHandleListeners();

            knot.setCentrePosition (virtualToView (knotPos).roundToInt());
            left.setCentrePosition (virtualToView (leftPos).roundToInt());
            right.setCentrePosition (virtualToView (rightPos).roundToInt());

            enableHandleListeners();
        }

        /**
         * Transforms a point from view space to virtual space.
         * @param viewPoint
         * @return
         */
        juce::Point<float> viewToVirtual (const juce::Point<float>& viewPoint)
        {
            return viewPoint.transformedBy (transform.inverted());
        }

        /**
         * Transforms a point from virtual space to view space.
         * @param virtualPoint
         * @return
         */
        juce::Point<float> virtualToView (const juce::Point<float>& virtualPoint)
        {
            return virtualPoint.transformedBy (transform);
        }

        /**
         * Mouse down override
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            if (event.eventComponent == &knot)
                for (auto* l : listeners)
                    l->knotPressed (this);

            dragger.startDraggingComponent (event.eventComponent, event);
        }

        /**
        * Mouse drag override
        * @param event
        */
        void mouseDrag (const MouseEvent& event) override
        {
            if (event.mouseWasClicked())
                return;

            if (!dragging)
            {
                dragging = true;
                beginChangeGesture();
            }

            dragger.dragComponent (event.eventComponent, event, nullptr);
            signalnodeMoved();
        }

        /**
        * Mouse up override
        * @param event
        */
        void mouseUp (const MouseEvent& event) override
        {
            if (event.mouseWasClicked())
            {
                signalNodeClicked();
            }
            else
            {
                signalViewPositionUpdated();
                if (dragging)
                    endChangeGesture();
            }

            dragging = false;
            parent.repaint();
        }

        /**
         * Resets the visibility of the left/right handle based of this nodes selected-settings.
         */
        void setHandleVisibility()
        {
            left.setVisible (selected || temporarySelected);
            right.setVisible (selected || temporarySelected);
            parent.repaint();
        }

        bool isMouseButtonDown()
        {
            return knot.isMouseButtonDown() || left.isMouseButtonDown() || right.isMouseButtonDown();
        }

        void disableHandleListeners()
        {
            for (auto* handle : handleList)
                handle->removeComponentListener (this);
        }

        void enableHandleListeners()
        {
            for (auto* handle : handleList)
                handle->addComponentListener (this);
        }

        void signalnodeMoved()
        {
            for (auto* l : listeners)
                l->nodeMoved (this);
        }

        void signalViewPositionUpdated()
        {
            for (auto* l : listeners)
                l->viewPositionUpdated (this);
        }

        void signalNodeClicked()
        {
            for (auto* l : listeners)
                l->nodeClicked (this);
        }

        void signalVirtualPositionUpdated()
        {
            for (auto* l : listeners)
                l->virtualPositionUpdated (this);
        }

    public:
        String knotxId, knotyId, leftxId, leftyId, rightxId, rightyId;

    private:
        Component& parent;
        Handle knot, left, right;
        std::vector<Handle*> handleList;
        juce::Point<float> knotPos, leftPos, rightPos;
        Line<float> leftOffset, rightOffset; // these are line because with them it's easier to handle linked movement.
        AffineTransform transform;
        std::vector<Listener*> listeners;
        ComponentDragger dragger;
        bool linked, active, selected, temporarySelected;
        bool loopBlock;
        bool dragging;
    };

    // ----------------------------------------------------------------------------------------------------------------

    /**
     * This class represents a bezier form with all it's nodes.
     */
    class BezierForm : public Component,
                       public SharedObjectSource<Path>,
                       private Node::Listener
    {
    public:
        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            formThickness = 0x3C00000,
            handleThickness = 0x3C00001
        };

        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            pathColourId = 0x2A00000,
            handleColourId = 0x2A00001,
        };

        /**
         * Constructor.
         */
        explicit BezierForm (ObservableTimer& uiTimer, String parameterId)
            : parameterId (std::move (parameterId)),
              nodes(),
              active (false),
              uiTimer (uiTimer)
        {
            initializeNodes();
            makeCircle();
        }

        /**
         * Simple paint overload.
         * @param g
         */
        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawBezierForm (g, *this);
        }

        /**
         * Applies a new transformation to all handle positions.
         * The transformation is used to convert virtual points to component coordinates and vice versa.
         * @param transform
         */
        void resetTransform (const AffineTransform& transform)
        {
            this->transform = transform;
            for (auto& node : nodes)
                node->resetTransform (transform);
        }

        /**
         * Creates a bezier path in view/component size.
         * @return
         */
        Path createViewPath()
        {
            auto pathPoints = getAllViewPoints();

            viewPath.clear();
            viewPath.startNewSubPath (pathPoints[1]);

            for (int idx = 2; idx < pathPoints.size() - 3; idx += 3)
                viewPath.cubicTo (pathPoints[idx], pathPoints[idx + 1], pathPoints[idx + 2]);

            viewPath.cubicTo (pathPoints[pathPoints.size() - 1], pathPoints[0], pathPoints[1]);
            return viewPath;
        }

        /**
         * Creates a bezier path in virtual size.
         * @return
         */
        Path createVirtualPath()
        {
            auto pathPoints = getAllVirtualPoints (false);

            Path virtualPath;
            virtualPath.clear();
            virtualPath.startNewSubPath (pathPoints[1]);

            for (int idx = 2; idx < pathPoints.size() - 3; idx += 3)
                virtualPath.cubicTo (pathPoints[idx], pathPoints[idx + 1], pathPoints[idx + 2]);

            virtualPath.cubicTo (pathPoints[pathPoints.size() - 1], pathPoints[0], pathPoints[1]);
            return virtualPath;
        }

        /**
         * Try to link a parameter to a node.
         * @param p
         * @return
         */
        void linkParameters (std::vector<FaustPluginParameter*> parameters)
        {
            for (auto& node : nodes)
                node->linkParameters (parameters);
        }

        /**
         * Mouse down override.
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            if (event.eventComponent == this)
                deselectAllNodes();
        }

        /**
         * Allows you to temporarly make all nodes with their handles visible.
         * @param temporarySelected
         */
        void setTemporarySelected (bool temporarySelected)
        {
            if (!isActive())
                return;

            for (auto& node : nodes)
                node->setTemporarySelected (temporarySelected);
        }

        /**
         * Deselect all nodes.
         */
        void deselectAllNodes()
        {
            for (auto& node : nodes)
                node->setSelected (false);
        }

        /**
         * Component override.
         * Allow the path to define the hit area.
         * The hit area is used in mouse clicks.
         * @param x
         * @param y
         * @return
         */
        bool hitTest (int x, int y) override
        {
            juce::Point<float> toTest (x, y);
            juce::Point<float> nearestOnPath;
            viewPath.getNearestPoint (toTest, nearestOnPath);

            if (toTest.getDistanceFrom (nearestOnPath) < 20)
                return true;
            else
            {
                for (auto& node : nodes)
                    if (node->hitTest (toTest, 20))
                        return true;
                return false;
            }
        }

        /**
         * Return the bounding box of the virtual point that make up the bezier path.
         * @param includeDrawnPath  Sometime the drawn path has a bigger bounding box then the point on their own.
         *                          If the flag is set, the resulting bounding box will include this.
         * @return
         */
        juce::Rectangle<float> getVirtualBounds (bool includeDrawnPath)
        {
            auto points = getAllVirtualPoints (true);
            auto bounds = juce::Rectangle<float>::findAreaContainingPoints (points.data(), static_cast<int> (points.size()));

            if (includeDrawnPath)
            {
                auto virtualPath = createVirtualPath();
                std::vector<juce::Point<float>> pathPoints;
                PathFlatteningIterator flattener (virtualPath);

                while (flattener.next())
                    pathPoints.push_back ({ flattener.x1, flattener.y1 });

                auto virtualPathBounds = juce::Rectangle<float>::findAreaContainingPoints (pathPoints.data(), static_cast<int> (pathPoints.size()));
                bounds = bounds.getUnion (virtualPathBounds);
            }

            return bounds;
        }

        /**
         * Get all virtual points.
         * @param handlesOnlyWhenSelected   If this flag is set, handles will only be included if they are in selected-mode
         *                                  (meaning they can be seen on screen)
         * @return
         */
        std::vector<juce::Point<float>> getAllVirtualPoints (bool handlesOnlyWhenSelected)
        {
            std::vector<juce::Point<float>> points;
            points.reserve (nodes.size() * 3);

            for (auto& node : nodes)
            {
                if (!handlesOnlyWhenSelected || node->isSelected())
                    points.push_back (node->getVirtualLeftPos());

                points.push_back (node->getVirtualKnotPos());

                if (!handlesOnlyWhenSelected || node->isSelected())
                    points.push_back (node->getVirtualRightPos());
            }

            return points;
        }

        /**
         * Get all view points.
         * @return
         */
        std::vector<juce::Point<float>> getAllViewPoints()
        {
            std::vector<juce::Point<float>> points;
            points.reserve (nodes.size() * 3);

            for (auto& node : nodes)
            {
                points.push_back (node->getViewLeftPos());
                points.push_back (node->getViewKnotPos());
                points.push_back (node->getViewRightPos());
            }

            return points;
        }

        void makeCircle()
        {
            std::vector<float> cds { -.55f, 1, 0, 1, .55f, 1, 1, .55f, 1, 0, 1, -.55f, .55f, -1, 0, -1, -.55f, -1, -1, -.55f, -1, 0, -1, .55f };

            for (int i = 0; i < nodes.size(); i++)
            {
                nodes[i]->setVirtualPositions ({ cds[i * 6], cds[i * 6 + 1] }, { cds[i * 6 + 2], cds[i * 6 + 3] }, { cds[i * 6 + 4], cds[i * 6 + 5] });
                nodes[i]->updateAllParameters();
            }

            emitSharedObject (std::make_shared<Path> (createVirtualPath()));
            repaint();
        }

        void copyFrom (BezierForm& otherForm)
        {
            auto& myNodes = getNodes();
            auto& otherNodes = otherForm.getNodes();
            if (myNodes.size() == otherNodes.size())
            {
                for (int i = 0; i < myNodes.size(); i++)
                {
                    auto& my = myNodes[i];
                    auto& other = otherNodes[i];
                    my->setVirtualPositions (other->getVirtualLeftPos(), other->getVirtualKnotPos(), other->getVirtualRightPos());
                    my->updateAllParameters();
                }
            }

            emitSharedObject (std::make_shared<Path> (createVirtualPath()));
            repaint();
        }

        std::vector<std::shared_ptr<Node>>& getNodes()
        {
            return nodes;
        }

        void setActive (bool active)
        {
            this->active = active;
            for (auto& node : nodes)
                node->setActive (active);
        }

        bool isActive()
        {
            return active;
        }

    private:
        /**
         * Node Listener method.
         * @param node
         */
        void nodeMoved (Node* node) override
        {
            emitSharedObject (std::make_shared<Path> (createVirtualPath()));
        }

        /**
         * Node Listener method.
         * @param node
         */
        void knotPressed (Node* node) override
        {
            for (auto& n : nodes)
                n->setSelected (n.get() == node);
        }

        /**
         * Node Listener method.
         * @param node
         */
        void virtualPositionUpdated (Node* node) override
        {
            emitSharedObject (std::make_shared<Path> (createVirtualPath()));
        }

        /**
         * Creates this forms nodess and adds listeners to them.
         */
        void initializeNodes()
        {
            for (int i = 0; i < 4; i++)
                nodes.push_back (std::make_shared<Node> (uiTimer, this->parameterId + "/nodes/" + std::to_string (i), *this));

            for (auto& node : nodes)
                node->addListener (this);
        }

    private:
        const String parameterId;
        std::vector<std::shared_ptr<Node>> nodes;
        AffineTransform transform;
        Path viewPath;
        bool active;
        ObservableTimer& uiTimer;
    };

}
