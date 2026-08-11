/*
 *  UiStateManager.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    enum class RenderDetail { low,
        high };
    enum class AudioQuality { eco,
        high };
    enum class Voices { mono,
        poly };

    class UiStateManager
    {
    public:
        enum Type {
            INTEGER,
            FLOAT0,
            FLOAT2,
            TEXT,
            CHOICE
        };

        UiStateManager (File saveLocation)
            : state ("UISTATE")
        {
        }

        /**
         *
         * @tparam T            Should be a number type, e.g. float or int.
         * @param type          Type enum as integer.
         * @param path          Path in the form of /path/to/use
         * @param defaultValue  Default
         * @param min           Min
         * @param max           Max
         */
        template <typename T>
        void createNumberParameter (int type, const String& path, T defaultValue, T min, T max)
        {
            auto parameter = createOrGetPath (path);

            // only create new value, if it didn't exist before.
            if (!parameter.hasProperty (UiStateManager::value))
                parameter.setProperty (UiStateManager::value, defaultValue, nullptr);

            parameter.setProperty (UiStateManager::type, type, nullptr);
            parameter.setProperty (UiStateManager::min, min, nullptr);
            parameter.setProperty (UiStateManager::max, max, nullptr);
        }

        /**
         * Create a stepped int parameter.
         * @param path          Path in the form of /path/to/use
         * @param defaultValue  Default
         * @param min           Min
         * @param max           Max
         */
        void createChoiceParameter (const String& path, int defaultValue, int min, int max)
        {
            auto parameter = createOrGetPath (path);
            parameter.setProperty (UiStateManager::type, static_cast<int> (Type::CHOICE), nullptr);
            parameter.setProperty (UiStateManager::value, defaultValue, nullptr);
            parameter.setProperty (UiStateManager::min, min, nullptr);
            parameter.setProperty (UiStateManager::max, max, nullptr);
        }

        /**
         * Create a string parameter.
         * @param path          Path in the form of /path/to/use
         * @param defaultValue  Default
         */
        void createStringParameter (const String& path, const String& defaultValue)
        {
            auto parameter = createOrGetPath (path);
            parameter.setProperty (UiStateManager::type, static_cast<int> (Type::TEXT), nullptr);
            parameter.setProperty (UiStateManager::value, String (defaultValue), nullptr);
        }

        /**
         * Tells you if there are any children in this ui state.
         * @return true if there are parameters false if not.
         */
        bool isInitialized()
        {
            return state.getNumChildren() > 0;
        }

        ValueTree& getState()
        {
            return state;
        }

        /**
         * Restore the ui state from a previously serialized state.
         * @param stateSer The serialized state.
         */
        void restoreState (const String& stateSer)
        {
            if (auto&& xmlState = std::unique_ptr<XmlElement> (XmlDocument::parse (String (stateSer))))
            {
                auto newState = ValueTree::fromXml (*xmlState);
                restore (newState, "");
            }
        }

    private:
        /**
         * Create value tree nodes that correspond to the supplied path of the form:
         * /node1/node2/node3
         * @param path
         * @return The last node of the path.
         */
        ValueTree createOrGetPath (const String& path)
        {
            auto pathNodeIds = StringArray::fromTokens (String (path), "/", "");

            ValueTree current = state;
            for (const auto& nodeId : pathNodeIds)
                if (nodeId != "")
                    current = current.getOrCreateChildWithName (Identifier (nodeId), nullptr);

            return current;
        }

        void restore (ValueTree& state, String path)
        {
            for (auto node : state)
            {
                auto currentPath = path + "/" + node.getType().toString();

                if (node.hasProperty (UiStateManager::value))
                    copyValue (node, createOrGetPath (currentPath));
                else
                    restore (node, currentPath);
            }
        }

        void copyValue (const ValueTree& from, ValueTree to)
        {
            if (from.getType() != to.getType())
                return;

            for (const auto& id : { UiStateManager::type, UiStateManager::value, UiStateManager::min, UiStateManager::max, UiStateManager::step })
                if (from.hasProperty (id))
                    to.setProperty (id, from.getProperty (id, 0), nullptr);
        }

    public:
        static const Identifier type, value, min, max, step;

    private:
        ValueTree state;
    };
}
