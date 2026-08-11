/*
 *  Connector.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Connector
    {
    public:
        enum class Type {
            none,
            sharePath,
            toggleVisibility,
            overlay
        };

        /**
         * Constructor.
         * @param jsonApp
         * @param layout
         */
        explicit Connector (Json jsonApp) : jsonConnections()
        {
            auto& jsonConnections = jsonApp["connections"];
            if (!jsonConnections.is_null() && jsonConnections.is_array())
                this->jsonConnections = jsonConnections;
            else
                DBG ("Unable to find dataConnections. property in main object.");
        };

        /**
         * Create data connections by searching for all neccessary components in layout.
         * @param layout
         */
        void connectObjectsIn (Layout* layout)
        {
            connectData (jsonConnections, layout);
        }

    private:
        /**
         * Reads the data connections and connects the components.
         * @param jsonDataConnections
         * @param layout
         */
        void connectData (Json& jsonConnections, Base* layout)
        {
            for (auto& jsonConnection : jsonConnections)
            {
                switch (getType (jsonConnection))
                {
                    case Type::sharePath:
                        sharePath (jsonConnection, layout);
                        break;
                    case Type::toggleVisibility:
                        toggleVisibility (jsonConnection, layout);
                        break;
                    case Type::overlay:
                        overlay (jsonConnection, layout);
                        break;
                    default:
                        break;
                }
            }
        }

        void sharePath (Json& jsonConnection, Base* layout)
        {
            auto port = wcas::json::getString (jsonConnection, "port", "");
            auto* pathProvider = layout->find<SharedObjectSource<Path>> (jsonConnection["provider"].get<std::string>());
            auto* pathReceiver = layout->find<SharedObjectSource<Path>::Listener> (jsonConnection["receiver"].get<std::string>());
            if (pathProvider && pathReceiver)
                pathProvider->addListener (pathReceiver, port);
        }

        void toggleVisibility (Json& jsonConnection, Base* layout)
        {
            auto* button = layout->find<wcas::Button> (jsonConnection["provider"].get<std::string>());
            auto* component = layout->find<Base> (jsonConnection["receiver"].get<std::string>());
            if (button && component)
                button->setOnButtonClickFunction ([component]() {
                    component->setVisible (!component->isVisible());
                });
        }

        void overlay (Json& jsonConnection, Base* layout)
        {
            std::string provider = jsonConnection["provider"];
            std::string receiver = jsonConnection["receiver"];
            auto* component = layout->find<wcas::Base> (receiver);

            if (provider.at (0) == '/')
            {
                if (component)
                {
                    component->registerParameter (provider);
                    component->addParameterFunction (provider, [=] (FaustPluginParameter* p) {
                        component->setDrawInactiveOverlay (p->getValueNormalized() == 0);
                    });
                }
            }
            else
            {
                auto* button = layout->find<wcas::Button> (provider);
                if (button && component)
                    button->setOnButtonClickFunction ([button, component]() {
                        component->setDrawInactiveOverlay (!button->getToggleState());
                    });
            }
        }

        /**
         * Transform a string data connection type to an enum.
         * @param jsonConnection
         * @return
         */
        Type getType (Json& jsonConnection)
        {
            auto jsonConnectionType = jsonConnection["type"];
            if (jsonConnectionType.is_null())
                return Type::none;

            Type shareType;
            if (jsonConnectionType == "sharePath")
                shareType = Type::sharePath;
            else if (jsonConnectionType == "toggleVisibility")
                shareType = Type::toggleVisibility;
            else if (jsonConnectionType == "overlay")
                shareType = Type::overlay;
            else
                shareType = Type::none;

            return shareType;
        }

    private:
        Json jsonConnections;
    };
}
