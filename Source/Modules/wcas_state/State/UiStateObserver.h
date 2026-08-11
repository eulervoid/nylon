/*
 *  UiStateObserver.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class UiStateObserver : private ValueTree::Listener
    {
    public:
        /**
         * Link this state obsesrver against the ui state.
         * @param state
         */
        virtual void linkUiState (ValueTree& state)
        {
            for (auto& uiParameter : uiParameterMap)
            {
                auto parameterTree = getPath (state, uiParameter.first);
                if (parameterTree.isValid())
                {
                    uiParameter.second = parameterTree;
                    uiParameter.second.addListener (this);
                }
            }

            sendProperyChangeMessage();
        }

        /**
         * Callback for when the ui state changed. Override this to be able to respond to changes.
         * @param uiParameterId
         * @param valueNormalized
         * @param valueDenormalized
         * @param formatted
         */
        virtual void uiNumberParameterChanged (const String& uiParameterId, const var& valueNormalized, const var& valueDenormalized, const String& formatted)
        {
            // override to get informed about changes.
        }

        /**
         * Callback for when the ui state changed. Override this to be able to respond to changes.
         * @param uiParameterId
         * @param index
         */
        virtual void uiChoiceParameterChanged (const String& uiParameterId, int index)
        {
            // override to get informed about changes.
        }

        /**
         * Callback for when the ui state changed. Override this to be able to respond to changes.
         * @param uiParameterId
         * @param index
         */
        virtual void uiTextParameterChanged (const String& uiParameterId, const String& text)
        {
            // override to get informed about changes.
        }

        /**
         * Sets the ui parameter after an interaction of the user with a ui element.
         * @param uiParameterId
         * @param newValue
         */
        void setParameterFromUi (const String& uiParameterId, const var& newValue, bool forceUpdate = false)
        {
            if (idIsValid (uiParameterId))
            {
                auto& parameter = uiParameterMap[uiParameterId];
                if (parameter.isValid())
                {
                    switch (getType (parameter))
                    {
                        // choice and text values don't need conversion in our case.
                        case UiStateManager::Type::CHOICE:
                            if (forceUpdate)
                                parameter.setProperty (UiStateManager::value, 0, nullptr);
                            parameter.setProperty (UiStateManager::value, newValue, nullptr);
                            break;
                        case UiStateManager::Type::TEXT:
                            if (forceUpdate)
                                parameter.setProperty (UiStateManager::value, "", nullptr); // reset the value, so the tree doesn't ignore same text messages.
                            parameter.setProperty (UiStateManager::value, newValue, nullptr);
                            break;

                        // float values should only be send as normalized values. Need to convert them to min/max
                        case UiStateManager::Type::INTEGER:
                        case UiStateManager::Type::FLOAT0:
                        case UiStateManager::Type::FLOAT2:
                            if (forceUpdate)
                                parameter.setProperty (UiStateManager::value, from0to1 (parameter, 0), nullptr);
                            parameter.setProperty (UiStateManager::value, from0to1 (parameter, newValue), nullptr);
                            break;
                    }
                }
            }
        }

        /**
         * Sets the ui parameter after an interaction of the user with a ui element.
         * @param uiParameterId
         * @param newValue
         */
        void setDenormalizedParameterFromUi (const String& uiParameterId, const var& newValue)
        {
            if (idIsValid (uiParameterId))
            {
                auto& parameter = uiParameterMap[uiParameterId];
                if (parameter.isValid())
                {
                    switch (getType (parameter))
                    {
                        // text needs no checking
                        case UiStateManager::Type::CHOICE:
                        case UiStateManager::Type::TEXT:
                            parameter.setProperty (UiStateManager::value, newValue, nullptr);
                            break;

                        // Bounds checking!
                        case UiStateManager::Type::INTEGER:
                        case UiStateManager::Type::FLOAT0:
                        case UiStateManager::Type::FLOAT2:

                            auto min = parameter.getProperty (UiStateManager::min);
                            auto max = parameter.getProperty (UiStateManager::max);

                            var checked = newValue;
                            if (checked < min)
                                checked = min;

                            if (checked > max)
                                checked = max;

                            parameter.setProperty (UiStateManager::value, checked, nullptr);
                            break;
                    }
                }
            }
        }

        /**
         * Comfort function for when you are sure, this observer only contains one single parameter
         * @return
         */
        String getSingleUiParameter()
        {
            if (uiParameterMap.empty() || uiParameterMap.size() > 1)
                return "";
            else
                return uiParameterMap.begin()->first;
        }

        bool parameterIsRegistered (const String& parameterId)
        {
            return uiParameterMap.count (parameterId) > 0 && uiParameterMap[parameterId].isValid();
        }

        void sendProperyChangeMessage()
        {
            for (auto& parameter : uiParameterMap)
                if (parameter.second.isValid())
                    parameter.second.sendPropertyChangeMessage (UiStateManager::value);
        }

        UiStateManager::Type getType (const String& id)
        {
            if (uiParameterMap.count (id))
                return static_cast<UiStateManager::Type> (static_cast<int> (uiParameterMap.at (id).getProperty (UiStateManager::type)));
            else
                return UiStateManager::Type::FLOAT2;
        }

    protected:
        /**
         * Register a new parameter id.
         * @param uiParameterId
         */
        void registerUiParameterId (const String& uiParameterId)
        {
            uiParameterMap[uiParameterId] = ValueTree();
        }

        std::map<String, ValueTree> getParameterMap()
        {
            return uiParameterMap;
        }

        var getValueOf (const String& uiParameterId)
        {
            if (uiParameterMap.count (uiParameterId))
                return uiParameterMap.at (uiParameterId).getProperty (UiStateManager::value);
            return var();
        }

        var from0To1 (const String& uiParameterId, float normalized)
        {
            if (uiParameterMap.count (uiParameterId))
            {
                auto parameter = uiParameterMap.at (uiParameterId);
                return from0to1 (parameter, normalized);
            }

            return 0;
        }

        var to0To1 (const String& uiParameterId, float denormalized)
        {
            if (uiParameterMap.count (uiParameterId))
            {
                auto parameter = uiParameterMap.at (uiParameterId);
                return to0to1 (parameter, denormalized);
            }

            return 0;
        }

        var getNormalizedValueOf (const String& uiParameterId)
        {
            if (uiParameterMap.count (uiParameterId))
            {
                auto parameter = uiParameterMap.at (uiParameterId);
                const auto& value = parameter.getProperty (UiStateManager::value);
                if (getType (uiParameterId) == UiStateManager::Type::TEXT)
                    return value;
                else
                    return to0to1 (parameter, value);
            }

            return 0;
        }

    private:
        /**
         * Returns a value tree described by the supplied path.
         * @param state The root node.
         * @param path The path of nodes to search for. The path is / seperated in the form: /node1/node2/node3
         * @return
         */
        ValueTree getPath (const ValueTree& state, const String& path)
        {
            auto pathNodeIds = StringArray::fromTokens (String (path), "/", "");
            pathNodeIds.remove (0);

            auto current = state;
            for (const auto& nodeId : pathNodeIds)
                current = current.getChildWithName (Identifier (nodeId));

            if (current == state)
                return ValueTree();
            else
                return current;
        }

        /**
         * Valuetree callback that informs about chnages in the ui state.
         * @param tree
         * @param property
         */
        void valueTreePropertyChanged (ValueTree& tree, const Identifier& property) override
        {
            for (const auto& uiParameter : uiParameterMap)

                if (idIsValid (uiParameter.first) && tree.isValid() && tree == uiParameter.second)
                {
                    auto type = getType (tree);
                    auto valueDenormalized = tree.getProperty (UiStateManager::value);
                    auto valueNormalized = (type == UiStateManager::TEXT) ? valueDenormalized : var (to0to1 (tree, valueDenormalized));
                    String formatted;
                    std::stringstream stream;

                    switch (type)
                    {
                        case UiStateManager::Type::INTEGER:
                        case UiStateManager::Type::FLOAT0:
                            stream << std::fixed << std::setprecision (0) << static_cast<float> (valueDenormalized);
                            formatted = stream.str();
                            uiNumberParameterChanged (uiParameter.first, valueNormalized, valueDenormalized, formatted);
                            break;
                        case UiStateManager::Type::FLOAT2:
                            stream << std::fixed << std::setprecision (2) << static_cast<float> (valueDenormalized);
                            formatted = stream.str();
                            uiNumberParameterChanged (uiParameter.first, valueNormalized, valueDenormalized, formatted);
                            break;
                        case UiStateManager::Type::CHOICE:
                            uiChoiceParameterChanged (uiParameter.first, valueDenormalized);
                        case UiStateManager::Type::TEXT:
                            uiTextParameterChanged (uiParameter.first, valueDenormalized);
                            break;
                    }
                }
        }

        /**
         * Helper function that converts a value from normalized range to [min,max]
         * @param parameter
         * @param normalizedValue
         * @return
         */
        float from0to1 (ValueTree& parameter, const var& normalizedValue)
        {
            float min = parameter.getProperty (UiStateManager::min);
            float max = parameter.getProperty (UiStateManager::max);
            return jmap ((float) normalizedValue, 0.0f, 1.0f, min, max);
        }

        /**
         * Helper function that converts a value from [min,max] range to normalized range.
         * @param parameter
         * @param normalizedValue
         * @return
         */
        float to0to1 (ValueTree& parameter, const var& denormalizedValue)
        {
            float min = parameter.getProperty (UiStateManager::min);
            float max = parameter.getProperty (UiStateManager::max);
            return jmap ((float) denormalizedValue, min, max, 0.0f, 1.0f);
        }

        /**
         * Checks the validity of an id.
         * Meaning: It's not empty and this observer has actually registered an id same as this.
         * @param id
         * @return
         */
        bool idIsValid (const String& id)
        {
            return !id.isEmpty() && uiParameterMap.count (id) > 0;
        }

        /**
         * Extract the type of a value tree.
         * @param of
         * @return
         */
        UiStateManager::Type getType (ValueTree& of)
        {
            return static_cast<UiStateManager::Type> (static_cast<int> (of.getProperty (UiStateManager::type)));
        }

        /**
         * Valuetree callback that are not used but have to implemented.
         * @param parent
         * @param added
         */
        void valueTreeChildAdded (ValueTree& parent, ValueTree& added) override {}
        void valueTreeChildRemoved (ValueTree& parent, ValueTree& child, int index) override {}
        void valueTreeChildOrderChanged (ValueTree& parentTree, int oldIndex, int newIndex) override {}
        void valueTreeParentChanged (ValueTree& tree) override {}

    private:
        std::map<String, ValueTree> uiParameterMap;
    };
}
