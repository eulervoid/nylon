/*
 *  PresetAdaptor.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include "Nylon.h"

namespace wcas
{

    class TagAdaptor : public wcas::Viewer::Adaptor
    {
    public:
        TagAdaptor (wcas::ObservableTimer& uiTimer)
            : Adaptor (uiTimer),
              componentBuilder (uiTimer)
        {
        }

        std::shared_ptr<wcas::Base> create (Json elementTemplate, const Json& elementData) override
        {
            std::shared_ptr<wcas::Base> component (componentBuilder.build (elementTemplate));
            if (auto* tag = dynamic_cast<wcas::Label*> (component.get()))
                tag->setText (elementData["name"].get<std::string>());

            return component;
        }

    private:
        wcas::ComponentBuilder componentBuilder;
    };

    class PresetAdaptor : public wcas::Viewer::Adaptor,
                          public wcas::UiStateObserver
    {
    public:
        enum class Origin {
            local,
            favourites
        };

        enum class SortBy {
            relevance,
            name,
            user
        };

        struct ComponentPointers
        {
            wcas::Base* container;
            wcas::Label *heading, *subheading;
            wcas::Viewer* tagViewer;
            wcas::Button *deleteButton, *favouriteButton;
            wcas::Button* diskIcon;
        };

        PresetAdaptor (wcas::ObservableTimer& uiTimer, wcas::PresetManager& presetManager) : Adaptor (uiTimer),
                                                                                             presetManager (presetManager),
                                                                                             componentBuilder (uiTimer),
                                                                                             tagAdaptor (std::make_shared<TagAdaptor> (uiTimer))
        {
            registerUiParameterId ("/general/info");
        }

        /**
         * Override of abstract function.
         * This should basically create a component from the elementTemplate and fill/inject it
         * with the data from elementData.
         * @param elementTemplate   The template you need to create a component from.
         * @param elementData       The data you want to display.
         * @return
         */
        std::shared_ptr<wcas::Base> create (Json elementTemplate, const Json& elementData) override
        {
            std::shared_ptr<wcas::Base> component (componentBuilder.build (elementTemplate));

            auto componentPointers = getComponentPointers (component);

            setHeading (componentPointers, elementData);
            setSubHeading (componentPointers, elementData);
            setTags (componentPointers, elementData);

            initContainer (componentPointers, elementData);
            initButtons (componentPointers, elementData);

            setSortProperties (component, elementData);

            return component;
        }

        ComponentPointers getComponentPointers (std::shared_ptr<wcas::Base>& component)
        {
            ComponentPointers cps {};

            cps.container = component->find<wcas::Base> ("presetContainer");
            cps.heading = component->find<wcas::Label> ("presetHeading");
            cps.subheading = component->find<wcas::Label> ("presetSubheading");
            cps.tagViewer = component->find<wcas::Viewer> ("tagViewer");
            cps.deleteButton = component->find<wcas::Button> ("deletePreset");
            cps.favouriteButton = component->find<wcas::Button> ("favouritePreset");
            cps.diskIcon = component->find<wcas::Button> ("diskIcon");

            return cps;
        }

        /**
         * Set the heading to it's data retreived from data.
         * @param component The component you want to display
         * @param data      The data you have at your hand.
         */
        void setHeading (ComponentPointers cps, const Json& data)
        {
            if (wcas::json::has (data, "name"))
            {
                std::string name = data["name"];
                if (cps.heading)
                    cps.heading->setText (String (name).toUpperCase().toStdString());
            }
        }

        /**
         * Set the subheading to it's data retreived from data.
         * @param component The component you want to display
         * @param data      The data you have at your hand.
         */
        void setSubHeading (ComponentPointers cps, const Json& data)
        {
            if (! cps.subheading)
                return;

            std::string username = "local";
            if (wcas::json::has (data, "user") && wcas::json::has (data["user"], "username"))
                username = data["user"]["username"].get<std::string>();

            if (username.empty() || username == "-")
                username = "local";

            cps.subheading->setText ("by " + username);
        }

        /**
         * Set the tags to it's data retreived from data.
         * This uses a second adaptor to fill a second viewer inside our template component.
         * @param component The component you want to display
         * @param data      The data you have at your hand.
         */
        void setTags (ComponentPointers cps, const Json& data)
        {
            if (wcas::json::has (data, "tags"))
                if (cps.tagViewer)
                    cps.tagViewer->setViewElementsFromJson (data["tags"], tagAdaptor, true);
        }

        /**
         * Initialize the functionality of the buttons in our component.
         * @param component The component you want to display
         * @param data      The data you have at your hand.
         */
        void initButtons (ComponentPointers cps, const Json& data)
        {
            const std::string presetId = data["_id"];
            auto* preset = presetManager.getPresetById (presetId);

            if (preset)
            {
                initDeleteButton (presetManager, cps, *preset);
                initFavouriteButton (presetManager, cps, *preset);
                show (cps.deleteButton);
                toggleOn (cps.diskIcon);
            }
            else
            {
                if (cps.favouriteButton)
                    cps.favouriteButton->deactivate();
                hide (cps.deleteButton);
                toggleOff (cps.diskIcon);
            }
        }

        /**
         * Initializes the functionality of the delete button using a lambda.
         * @param pm
         * @param container
         * @param deleteButton
         * @param preset
         */
        void initDeleteButton (PresetManager& pm, ComponentPointers cps, wcas::Preset preset)
        {
            if (!cps.deleteButton)
                return;

            cps.deleteButton->setOnButtonClickFunction ([=, &pm]() mutable {
                pm.uninstallPreset (preset);
                if (cps.container)
                    cps.container->setOnClickFunction (nullptr);
                overlayOn (cps.container);
                hide (cps.deleteButton);
                setParameterFromUi ("/general/info", "Deleted '" + String (preset.getName()) + "'.", true);
            });
        }

        /**
         * Initializes the functionality of the button using a lambda.
         * @param pm
         * @param cps
         * @param preset
         */
        void initFavouriteButton (PresetManager& pm, ComponentPointers cps, wcas::Preset preset)
        {
            if (! cps.favouriteButton)
                return;

            cps.favouriteButton->setToggleState (preset.isFavourite());
            cps.favouriteButton->setOnButtonClickFunction ([=, &pm]() mutable {
                const bool on = cps.favouriteButton->getToggleState();
                pm.setFavourite (preset.getPresetId(), on);
                if (on)
                    setParameterFromUi ("/general/info", "Added '" + String (preset.getName()) + "' to favourites.", true);
                else
                    setParameterFromUi ("/general/info", "Removed '" + String (preset.getName()) + "' from favourites.", true);
            });
        }

        /**
         * Initializes the functionality of the whole preset card using a lambda.
         * @param cps
         * @param data
         */
        void initContainer (ComponentPointers cps, const Json& data)
        {
            if (cps.container)
            {
                auto& pm = presetManager;
                auto preset = wcas::Preset (data);
                cps.container->addMouseListener (cps.container, true);
                cps.container->setOnClickFunction ([=, &pm] (const MouseEvent& event) {
                    if (!dynamic_cast<TextButton*> (event.originalComponent))
                        pm.loadPreset (preset);
                });
            }
        }

        /**
         * Stores data inside our components properties. You can read these later on.
         * We use this for sorting.
         * @param component
         * @param data
         */
        void setSortProperties (std::shared_ptr<wcas::Base>& component, const Json& data)
        {
            auto& properties = component->getProperties();
            Identifier presetNameId ("presetName");
            Identifier usernameId ("username");
            Identifier tagsId ("tags");

            if (wcas::json::has (data, "name"))
                properties.set (presetNameId, String (data["name"].get<std::string>()));

            std::string username = "local";
            if (wcas::json::has (data, "user") && wcas::json::has (data["user"], "username"))
                username = data["user"]["username"].get<std::string>();
            properties.set (usernameId, String (username));

            Array<var> tags;
            if (wcas::json::has (data, "tags"))
                for (auto& t : data["tags"])
                    if (wcas::json::has (t, "name"))
                        tags.add (String (t["name"].get<std::string>()));
            properties.set (tagsId, tags);
        }

        /**
         * Set the visibility of a component to true.
         * @param component
         */
        void show (wcas::Base* component)
        {
            if (!component)
                return;
            component->setDrawInactiveOverlay (false);
            component->setVisible (true);
        }

        /**
         * Set the visibility of a component to false.
         * @param component
         */
        void hide (wcas::Base* component)
        {
            if (component)
                component->setVisible (false);
        }

        /**
         * Enables a greyed out overlay on top of a component.
         * This only works if you have an overlay colour defined.
         * @param component
         */
        void overlayOn (wcas::Base* component)
        {
            if (component)
                component->setDrawInactiveOverlay (true);
        }

        void overlayOff (wcas::Base* component)
        {
            if (component)
                component->setDrawInactiveOverlay (false);
        }

        void toggleOff (wcas::Button* button)
        {
            if (button)
                button->setToggleState (false);
        }

        void toggleOn (wcas::Button* button)
        {
            if (button)
                button->setToggleState (true);
        }

    private:
        PresetManager& presetManager;
        ComponentBuilder componentBuilder;
        std::shared_ptr<TagAdaptor> tagAdaptor;
    };
}
