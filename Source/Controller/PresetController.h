/*
 *  PresetController.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "Nylon.h"
#include "../PresetAdaptor.h"

namespace wcas
{

    class PresetController : public TextEditor::Listener,
                             public wcas::UiStateObserver,
                             public Timer
    {
    public:
        struct Components
        {
            Component::SafePointer<wcas::Base> synth, browser;
            Component::SafePointer<wcas::Button> selector, close, reset, previous, next;
            Component::SafePointer<wcas::Textfield> search;
            Component::SafePointer<wcas::Viewer> viewer;
        };

        explicit PresetController (Components components, PresetManager& presetManager, ObservableTimer& uiTimer) : components (components),
                                                                                                                    presetManager (presetManager),
                                                                                                                    uiTimer (uiTimer),
                                                                                                                    presetAdaptor (std::make_shared<PresetAdaptor> (uiTimer, presetManager))
        {
            registerUiParameterId (presetSortById);
            registerUiParameterId (presetOriginId);

            auto selector = components.selector;
            auto synth = components.synth;
            auto browser = components.browser;
            auto close = components.close;
            auto search = components.search;
            auto reset = components.reset;
            auto previous = components.previous;
            auto next = components.next;

            if (selector && synth && browser && close)
            {
                selector->setOnClickFunction ([this, synth, browser] (const MouseEvent& event) mutable {
                    synth->setVisible (!synth->isVisible());
                    browser->setVisible (!browser->isVisible());
                    if (!this->initialSearch && browser->isVisible())
                        this->search (this->lastSearch);
                });

                close->setOnButtonClickFunction ([=]() mutable {
                    synth->setVisible (true);
                    browser->setVisible (false);
                });
            }

            if (search)
                search->getEditor().addListener (this);

            reset->setOnButtonClickFunction ([&]() {
                int size = 0;
                auto* charPreset = BinaryData::getNamedResource ("Default_preset", size);
                std::string strPreset (charPreset, size);
                this->presetManager.loadPreset (Preset (Json::parse (strPreset)));
            });

            previous->setOnButtonClickFunction ([&]() {
                this->presetManager.previousPreset();
            });

            next->setOnButtonClickFunction ([&]() {
                this->presetManager.nextPreset();
            });
        }

        void uiChoiceParameterChanged (const std::string& id, int index)
        {
            if (id == presetSortById)
            {
                auto oldSort = sortBy;
                switch (index)
                {
                    case 0:
                        sortBy = PresetAdaptor::SortBy::relevance;
                        break;
                    case 1:
                        sortBy = PresetAdaptor::SortBy::name;
                        break;
                    case 2:
                        sortBy = PresetAdaptor::SortBy::user;
                        break;
                    default:
                        break;
                }

                if (oldSort != sortBy)
                    sort();
            }
            else if (id == presetOriginId)
            {
                auto oldOrigin = origin;
                switch (index)
                {
                    case 0:
                        origin = PresetAdaptor::Origin::local;
                        break;
                    case 1:
                        origin = PresetAdaptor::Origin::favourites;
                        break;
                    default:
                        break;
                }

                if (oldOrigin != origin)
                    search (lastSearch);
            }
        }

        void linkUiState (ValueTree& state) override
        {
            UiStateObserver::linkUiState (state);
            presetAdaptor->linkUiState (state);
        }

        void textEditorTextChanged (TextEditor& editor) override
        {
            lastSearch = editor.getText().trim().toStdString();
            startTimer (100);
        }

        void timerCallback() override
        {
            stopTimer();
            search (lastSearch);
        }

        void search (const std::string& what)
        {
            initialSearch = true;
            lastSearch = what;

            if (origin == PresetAdaptor::Origin::favourites)
            {
                Json jsonLocalPresets;
                for (auto& p : presetManager.searchLocal (what, true))
                    jsonLocalPresets.push_back (p.toJson());
                addPresetsToViewer (jsonLocalPresets, true);
            }
            else
            {
                Json jsonLocalPresets;
                for (auto& p : presetManager.searchLocal (what, false))
                    jsonLocalPresets.push_back (p.toJson());
                addPresetsToViewer (jsonLocalPresets, true);
            }
        }

        void sort()
        {
            if (components.viewer)
                switch (sortBy)
                {
                    case PresetAdaptor::SortBy::relevance:
                        components.viewer->rankByProperties (lastSearch, { Identifier ("presetName"), Identifier ("username"), Identifier ("tags") }, Viewer::Order::descending);
                        break;
                    case PresetAdaptor::SortBy::name:
                        components.viewer->sortByProperty (Identifier ("presetName"), Viewer::Order::ascending);
                        break;
                    case PresetAdaptor::SortBy::user:
                        components.viewer->sortByProperty (Identifier ("username"), Viewer::Order::ascending);
                        break;
                }
        }

        void addPresetsToViewer (Json jsonPresets, bool clearList)
        {
            if (components.viewer)
            {
                components.viewer->setViewElementsFromJson (std::move (jsonPresets), presetAdaptor, clearList);
                sort();
            }
        }

    public:
        const std::string presetSortById = "/preset/sortby";
        const std::string presetOriginId = "/preset/origin";

    private:
        Components components;
        PresetManager& presetManager;
        ObservableTimer& uiTimer;
        std::string lastSearch;
        std::shared_ptr<PresetAdaptor> presetAdaptor;
        PresetAdaptor::Origin origin;
        PresetAdaptor::SortBy sortBy;
        bool initialSearch = false;
    };
}
