/*
 *  Layout.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Layout : public Base,
                   public DragAndDropContainer
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            modulator1LightId = 0x2D00000,
            modulator1DarkId = 0x2D00001,
            modulator2LightId = 0x2D00002,
            modulator2DarkId = 0x2D00003,
            modulator3LightId = 0x2D00004,
            modulator3DarkId = 0x2D00005,
            modulator4LightId = 0x2D00006,
            modulator4DarkId = 0x2D00007,
            modulator5LightId = 0x2D00008,
            modulator5DarkId = 0x2D00009,
            modulator6LightId = 0x2D0000A,
            modulator6DarkId = 0x2D0000B,
            mpeLightId = 0x2D0000C,
            mpeDarkId = 0x2D0000D,
        };

        /**
         *  Constructor.
         *  Layout is a DragnDropContainer. We need this class to enable global drag and drop.
         *  It also owns the groups.
         * @param base
         */
        Layout (Base* base)
            : Base (base),
              dragColour (Colours::black),
              drawModulatorLine (true)
        {
            addMouseListener (this, true);
            setMouseClickGrabsKeyboardFocus (true);
            registerUiParameterId (wcas::renderDetailId);
        }

        void addChildAndTakeOwnerShip (Component* child) override
        {
            Base::addChildAndTakeOwnerShip (child);
            if (auto* base = dynamic_cast<Base*> (child))
                base->setDebugDraw (debugDraw);
        }

        /**
         * Set a list of groups.
         * @param groups
         */
        void setGroups (std::vector<std::shared_ptr<Group>> groups)
        {
            this->groups = std::move (groups);
        }

        void linkUiState (ValueTree& state) override
        {
            for (auto& group : groups)
                group->linkUiState (state);

            Base::linkUiState (state);
        }

        void uiChoiceParameterChanged (const String& uiParameterId, int index) override
        {
            if (uiParameterId == wcas::renderDetailId)
                drawModulatorLine = index > 0 ? true : false;
        }

        /**
         * In the layout component, parameters are usually connected
         * to groups to manage group behauviour.
         * @param parameters
         */
        void linkParameters (std::vector<FaustPluginParameter*> parameters) override
        {
            // link all groups to parameters
            for (const auto& group : groups)
                group->linkParameters (parameters);

            // link normal, non-group parameters.
            Base::linkParameters (parameters);
        }

        /**
         * Draw simple drag and drop behaviour.
         * TODO: At some point this may need a multi-touch update.
         * @param g
         */
        void paintOverChildren (Graphics& g) override
        {
            Base::paintOverChildren (g);

            if (drawModulatorLine && isDragAndDropActive())
            {
                g.setColour (dragColour);
                std::array<float, 2> dashLengths { 5, 5 };
                g.drawDashedLine ({ end, start }, dashLengths.data(), dashLengths.size(), 1.5f);
            }
        }

        void mouseDown (const MouseEvent& event) override
        {
        }

        void mouseUp (const MouseEvent& event) override
        {
        }

        /**
         * Save new end coordinates when dragging and dropping.
         * @param event
         */
        void mouseDrag (const MouseEvent& event) override
        {
            if (isDragAndDropActive())
            {
                end = getMouseXYRelative().toFloat();
                repaint();
            }
        }

        /**
         * Initialize mpe icons.
         * @param mpeIconFiles
         */
        void setMpeIcons (std::vector<String> mpeIconFiles)
        {
            for (auto& iconFile : mpeIconFiles)
            {
                auto path = wcas::getPath (iconFile);
                if (!path.isEmpty())
                    mpeIcons.push_back (path);
            }

            jassert (mpeIconFiles.size() == mpeIcons.size());
        }

        /**
         * Initialize modulation colours.
         * @param colours
         */
        void setModulationColours (std::unordered_map<int, Colour>& colours)
        {
            for (auto c : colours)
                setColour (c.first, c.second);
        }

        std::vector<Path> getMpeIcons() override
        {
            return mpeIcons;
        }

    protected:
        /**
         * Start dragging and dropping.
         * @param details
         */
        void dragOperationStarted (const DragAndDropTarget::SourceDetails& details) override
        {
            if (auto* draggable = dynamic_cast<Draggable*> (details.sourceComponent.get()))
            {
                dragColour = draggable->getDragColour();
                start = getLocalPoint (details.sourceComponent, details.sourceComponent->getLocalBounds().getCentre().toFloat());

                // start slot drawing.
                auto sd = details.description.getArray();
                if (sd->size() == 2)
                {
                    int id = sd->getUnchecked (0);
                    startDrag (id);
                }
            }
        }

        /**
         * Drag and drop ended.
         * @param details
         */
        void dragOperationEnded (const DragAndDropTarget::SourceDetails& details) override
        {
            endDrag();
            repaint();
        }

        Layout* getLayout() override
        {
            return this;
        }

    private:
        std::vector<std::shared_ptr<Group>> groups;
        juce::Point<float> start, end;
        Colour dragColour;
        std::vector<Path> mpeIcons;
        bool drawModulatorLine;
    };
}
