/*
 *  Draggable.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Draggable
    {
    public:
        /**
         * Constructor
         * @param dragId
         * @param dragImage
         */
        explicit Draggable (int id = 0, Image dragImage = Image(), Colour colour = Colours::black) : id (id),
                                                                                                     value (0),
                                                                                                     image (std::move (dragImage)),
                                                                                                     colour (colour),
                                                                                                     enabled (true)
        {
        }

        /**
         * Start the dragging process of this draggable. Call this inside mouseDrag()
         * @param source The component to be dragged.
         * @param value An integer value that represents the state of the object.
         */
        void drag (Component* source, int value)
        {
            if (!isDragEnabled())
                return;

            if (auto* dragndropContainer = DragAndDropContainer::findParentDragContainerFor (source))
            {
                if (!dragndropContainer->isDragAndDropActive())
                {
                    Array<var> details { id, value };
                    dragndropContainer->startDragging (details, source, ScaledImage (image));
                }
            }
        }

        /**
         * Sets a new drag and drop images.
         * @param image Internally a deep copy of this image will be created.
         */
        void setDragImage (Image& image)
        {
            this->image = image.createCopy();
        }

        void enableDrag()
        {
            enabled = true;
        }

        void disableDrag()
        {
            enabled = false;
        }

        bool isDragEnabled()
        {
            return enabled;
        }

        void setDragColour (Colour colour)
        {
            this->colour = colour;
        }

        Colour getDragColour()
        {
            return colour;
        }

        int getId()
        {
            return id;
        }

    private:
        int id, value;
        Image image;
        Colour colour;
        bool enabled;
    };
}
