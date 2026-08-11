/*
 *  LayoutReader.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class LayoutReader : public Timer
    {
    public:
        class Listener
        {
        public:
            virtual ~Listener() = default;
            virtual void layoutChanged (Json newLayout) = 0;
        };

        explicit LayoutReader (File layoutFileToWatch = {}, bool enableDevReload = false) : layoutFile (std::move (layoutFileToWatch)),
                                                                                            devMode (enableDevReload && layoutFile.existsAsFile())
        {
        }

        void setBinaryLayout (Json jsonLayout)
        {
            this->binaryLayout = jsonLayout;
        }

        void notifyListeners()
        {
            if (jsonLayout.is_null())
                return;

            for (auto* l : listeners)
                l->layoutChanged (jsonLayout);
        }

        void addListener (Listener* l)
        {
            listeners.push_back (l);
        }

        void timerCallback() override
        {
            parseLayout();
        }

        void parseLayout()
        {
            if (devMode)
                stopTimer();

            try
            {
                Json newLayout;
                if (devMode)
                    newLayout = Json::parse (layoutFile.loadFileAsString().toStdString());
                else
                    newLayout = binaryLayout;

                if (jsonLayout.is_null() || !Json::diff (jsonLayout, newLayout).empty())
                {
                    DBG ("Layout changed. Reloading...");
                    jsonLayout = std::move (newLayout);
                    notifyListeners();
                }
            } catch (std::exception const& ex)
            {
                DBG ("Error reading layout file. Message: " + String (ex.what()));
            }

            if (devMode)
                startTimer (300);
        }

    private:
        File layoutFile;
        Json binaryLayout, jsonLayout;
        std::vector<Listener*> listeners;
        bool devMode;
    };
}
