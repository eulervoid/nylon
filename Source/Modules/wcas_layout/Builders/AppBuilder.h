/*
 *  AppBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    using Json = nlohmann::json;

    class AppBuilder : public AbstractBuilder
    {
    public:
        /**
         * Constructor
         * @param jsonApp The complete layout file.
         */
        AppBuilder (ObservableTimer& uiTimer, Json jsonApp)
            : AbstractBuilder (uiTimer),
              jsonApp (std::move (jsonApp)),
              layout (nullptr),
              componentBuilder (uiTimer)
        {
            // add global data readers
            addGlobalReader ("modulation", std::make_shared<ModulationReader>());

            // read parts of layout file
            expandJson();
            readGlobals();
        }

        /**
         * Builds the layout if needed.
         * @return The root component, which contains the whole layout.
         */
        Layout* getLayout()
        {
            auto jsonLayout = jsonApp["layout"];
            if (jsonLayout.is_null() || !jsonLayout.is_object())
            {
                DBG ("Unable to find layout property in main object.");
                return nullptr;
            }

            if (layout == nullptr)
            {
                if (auto appLayout = dynamic_cast<Layout*> (build (jsonLayout)))
                {
                    // connect group elements with each other
                    GroupCollector (uiTimer, jsonApp).connectGroupsIn (appLayout);

                    // connect data exchange between objects
                    Connector (jsonApp).connectObjectsIn (appLayout);

                    // store global values in layout
                    if (auto* modulationDataReader = dynamic_cast<ModulationReader*> (globalDataReaders["modulation"].get()))
                    {
                        appLayout->setModulationColours (modulationDataReader->getColours());
                        appLayout->setMpeIcons (modulationDataReader->getMpeIcons());
                    }

                    layout = appLayout;
                }
            }

            return layout;
        }

        ComponentBuilder& getComponentBuilder()
        {
            return componentBuilder;
        }

    private:
        void expandJson()
        {
            jsonExpander.expand (this->jsonApp);
        }

        void readGlobals()
        {
            auto jsonGlobals = jsonApp["globals"];
            if (jsonGlobals.is_null() || !jsonGlobals.is_object())
            {
                DBG ("Unable to find globals property in main object.");
                return;
            }

            for (auto&& gdr : globalDataReaders)
            {
                auto& propertyName = gdr.first;
                auto& propertyData = jsonGlobals[propertyName.toStdString()];

                if (propertyData.is_null())
                {
                    DBG ("Could not find global property: " + propertyName);
                    continue;
                }

                gdr.second->read (propertyData);
            }
        }

        /**
         * Traverse the tree and build the components.
         * The whole json layout is traversed recursively.
         * Each object type will be build to a component and added to its parent.
         * @param json The current object tree
         * @return The build component.
         */
        Base* build (Json& json) override
        {
            return componentBuilder.build (json);
        }

        /**
         * Add a builder for a specific type to the list.
         * @param type
         * @param builder
         */
        void addGlobalReader (const String& type, std::shared_ptr<AbstractGlobalDataReader> reader)
        {
            globalDataReaders.emplace (type, reader);
        }

    private:
        JsonExpander jsonExpander;
        Json jsonApp;
        Layout* layout;
        ComponentBuilder componentBuilder;
        std::map<String, std::shared_ptr<AbstractGlobalDataReader>> globalDataReaders;
    };
}
