/*
 *  BezierView.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class BezierView : public Base,
                       public SharedObjectSource<Path>,
                       private Node::Listener
    {
    public:
        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            inbetweenThickness = 0x3D00000,
            morphThickness = 0x3D00001
        };

        /**
         * ColourIds for this component.
         * Use these with Component::findColour and Component::setColour
         */
        enum ColourIds {
            pathColourId = 0x2B00000,
        };

        enum ViewMode {
            leftView = 0,
            morphView,
            rightView
        };

        enum Copy {
            leftToRight,
            rightToLeft
        };

        enum Reset {
            leftForm,
            rightForm
        };

        /**
         * Constructor.
         * @param base
         */
        explicit BezierView (Base* base)
            : Base (base),
              left (base->getTimer(), getParameterGroup() + "/left"),
              right (base->getTimer(), getParameterGroup() + "/right"),
              viewMode (leftView),
              morph (0),
              modulatedMorph (0),
              drawModulation (false),
              renderDetail (RenderDetail::high)
        {
            // first, copy sizes and colours over to bezier forms
            auto pathColourId = BezierView::ColourIds::pathColourId;
            if (isColourSpecified (pathColourId))
            {
                auto colour = findColour (pathColourId);
                left.setColour (BezierForm::ColourIds::pathColourId, colour);
                right.setColour (BezierForm::ColourIds::pathColourId, colour);
            }

            auto handleColourId = BezierForm::ColourIds::handleColourId;
            if (isColourSpecified (handleColourId))
            {
                auto colour = findColour (handleColourId);
                left.setColour (handleColourId, colour);
                right.setColour (handleColourId, colour);
            }

            // store sizes in juce components properties.
            auto formThicknessId = BezierForm::SizeIds::formThickness;
            auto handleThicknessId = BezierForm::SizeIds::handleThickness;
            float formThickness = getProperties().getWithDefault (String (formThicknessId), 1);
            float handleThickness = getProperties().getWithDefault (String (handleThicknessId), 1);
            left.getProperties().set (String (formThicknessId), formThickness);
            left.getProperties().set (String (handleThicknessId), handleThickness);
            right.getProperties().set (String (formThicknessId), formThickness);
            right.getProperties().set (String (handleThicknessId), handleThickness);

            setWantsKeyboardFocus (true);

            left.setActive (true);
            right.setActive (false);

            left.addMouseListener (this, false);
            right.addMouseListener (this, false);

            addAndMakeVisible (right);
            addAndMakeVisible (left);

            registerParameter (morphId);
            registerUiParameterId (getParameterGroup() + viewModeId);
            registerUiParameterId (wcas::renderDetailId);

            for (auto& node : left.getNodes())
                node->addListener (this);

            for (auto& node : right.getNodes())
                node->addListener (this);

            reset (leftForm);
            reset (rightForm);
        }

        /**
         * Simple paint overload.
         * @param g
         */
        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawBezierView (g, *this);
        }

        /**
         * Simple resized overload.
         * @param g
         */
        void resized() override
        {
            Base::resized();
            left.setBounds (getPaddedBounds());
            right.setBounds (getPaddedBounds());

            resetTransforms();
            repaint();
        }

        void copy (Copy copyMode)
        {
            auto leftNodes = left.getNodes();
            auto rightNodes = right.getNodes();

            for (auto& ln : leftNodes)
                ln->beginChangeGesture();

            for (auto& rn : rightNodes)
                rn->beginChangeGesture();

            switch (copyMode)
            {
                case leftToRight:
                    right.copyFrom (left);
                    break;
                case rightToLeft:
                    left.copyFrom (right);
                    break;
            }

            for (auto& ln : leftNodes)
                ln->endChangeGesture();

            for (auto& rn : rightNodes)
                rn->endChangeGesture();
        }

        void reset (Reset resetMode)
        {
            switch (resetMode)
            {
                case leftForm:
                {
                    auto leftNodes = left.getNodes();

                    for (auto& ln : leftNodes)
                        ln->beginChangeGesture();

                    left.makeCircle();

                    for (auto& ln : leftNodes)
                        ln->endChangeGesture();
                    break;
                }
                case rightForm:
                {
                    auto rightNodes = right.getNodes();

                    for (auto& rn : rightNodes)
                        rn->beginChangeGesture();

                    right.makeCircle();

                    for (auto& rn : rightNodes)
                        rn->endChangeGesture();
                    break;
                }
            }
        }

        /**
         * Mouse down override
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            if (event.eventComponent == &left)
            {
                if (viewMode != ViewMode::leftView)
                    viewModeChanged (ViewMode::leftView);
                else
                    resetTransforms();
            }
            else if (event.eventComponent == &right)
            {
                if (viewMode != ViewMode::rightView)
                    viewModeChanged (ViewMode::rightView);
                else
                    resetTransforms();
            }
            else
            {
                left.deselectAllNodes();
                right.deselectAllNodes();
                resetTransforms();
            }
        }

        /**
         * Override
         * Here we check shift key presses to show all points.
         * @param modifiers
         */
        void modifierKeysChanged (const ModifierKeys& modifiers) override
        {
            Component::modifierKeysChanged (modifiers);

            if (viewMode == ViewMode::leftView)
                left.setTemporarySelected (modifiers.isShiftDown());
            else if (viewMode == ViewMode::rightView)
                right.setTemporarySelected (modifiers.isShiftDown());

            resetTransforms();
        }

        /**
         * Audio parameters have changed. Update.
         */
        void parameterUpdated() override
        {
            if (auto* p = getParameter (morphId))
            {
                morph = p->getValueNormalized();
                drawModulation = p->hasModulation();
                modulatedMorph = p->getValueModulated();
            }

            repaint();
        }

        /**
         * UI choice Parameters have changed. Update.
         * @param uiParameterId
         * @param index
         */
        void uiChoiceParameterChanged (const String& uiParameterId, int index) override
        {
            if (uiParameterId == getParameterGroup() + viewModeId)
                viewModeChanged (static_cast<ViewMode> (index));
            else if (uiParameterId == renderDetailId)
                changeRenderDetail (static_cast<RenderDetail> (index));
        }

        /**
         * Recalculates the view transformation for both bezier form.
         */
        void resetTransforms()
        {
            auto viewBounds = getPaddedBounds().toFloat().reduced (5);
            auto combinedVirtualBounds = left.getVirtualBounds (true).getUnion (right.getVirtualBounds (true));

            Path p;
            p.addRectangle (combinedVirtualBounds);
            auto transform = p.getTransformToScaleToFit (viewBounds, true);

            left.resetTransform (transform);
            right.resetTransform (transform);

            repaint();
        }

        /**
         * Tries to link a list of parameters.
         * @param parameters
         */
        void linkParameters (std::vector<FaustPluginParameter*> parameters) override
        {
            Base::linkParameters (parameters);
            left.linkParameters (parameters);
            right.linkParameters (parameters);
            resetTransforms();
        }

        /**
         * Adds a data sharing listener.
         * @param listener
         * @param id
         */
        void addListener (SharedObjectSource<Path>::Listener* listener, const String& id) override
        {
            if (id == "left")
                left.addListener (listener, id);
            else if (id == "right")
                right.addListener (listener, id);
        }

        bool shouldDrawModulation()
        {
            return drawModulation && (renderDetail == RenderDetail::high);
        }

        float getMorph()
        {
            return morph;
        }

        float getModulatedMorph()
        {
            return modulatedMorph;
        }

        ViewMode getViewMode()
        {
            return viewMode;
        }

        BezierForm& getLeft()
        {
            return left;
        }

        BezierForm& getRight()
        {
            return right;
        }

        RenderDetail getRenderDetail()
        {
            return renderDetail;
        }

    private:
        /**
         * BezierNode::Listener override
         * @param node
         */
        void viewPositionUpdated (Node* node) override
        {
            resetTransforms();
        }

        /**
         * BezierNode::Listener override
         * @param node
         */
        void virtualPositionUpdated (Node* node) override
        {
            resetTransforms();
        }

        /**
         * BezierNode::Listener override
         * @param node
         */
        void knotPressed (Node* node) override
        {
            resetTransforms();
        }

        /**
         * Change what part of this view is shown.
         * @param viewMode
         */
        void viewModeChanged (ViewMode viewMode)
        {
            if (this->viewMode == viewMode)
                return;

            this->viewMode = viewMode;

            switch (viewMode)
            {
                case leftView:
                    right.setActive (false);
                    left.setActive (true);
                    left.toFront (true);
                    break;
                case morphView:
                    left.setActive (false);
                    right.setActive (false);
                    break;
                case rightView:
                    left.setActive (false);
                    right.setActive (true);
                    right.toFront (true);
                    break;
            }

            // update parameter
            if (auto* p = getParameter (viewModeId))
                p->setValueDenormalized (static_cast<float> (viewMode));

            setParameterFromUi (getParameterGroup() + viewModeId, viewMode);

            resetTransforms();
        };

        void changeRenderDetail (RenderDetail renderDetail)
        {
            this->renderDetail = renderDetail;
            repaint();
        }

    public:
        const String morphId = "/morph";
        const String viewModeId = "/viewmode";

    private:
        BezierForm left, right;
        ViewMode viewMode;
        float morph, modulatedMorph;
        bool drawModulation;
        RenderDetail renderDetail;
    };
}
