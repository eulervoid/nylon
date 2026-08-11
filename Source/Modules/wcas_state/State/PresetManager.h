/*
 *  PresetManager.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class PresetManager : public wcas::UiStateObserver,
                          private ChangeListener
    {
    public:
        PresetManager (const PresetManager&) = delete;

        explicit PresetManager (StateManager& stateManager)
            : stateManager (stateManager),
              userPresetDirectory (wcas::file::getUserDataDirectory().getChildFile ("Presets")),
              globalPresetDirectory (wcas::file::getGlobalDataDirectory().getChildFile ("Presets")),
              currentPreset (Json())
        {
            registerUiParameterId (presetNameId);
            scanDiskPresets ({ userPresetDirectory, globalPresetDirectory });

            if (! presets.empty())
                currentPreset = presets.front();

            stateManager.getUndoManager()->addChangeListener (this);
        }

        ~PresetManager()
        {
            masterReference.clear();
        }

        void loadPreset (Preset preset)
        {
            String actionDescription = String ("Loading Preset: ") + preset.getName();
            DBG (actionDescription);

            try
            {
                auto action = new LoadPresetAction (*this, preset);
                stateManager.getUndoManager()->beginNewTransaction (actionDescription);
                stateManager.getUndoManager()->perform (action);

                auto* managed = getPresetById (preset.getPresetId());
                currentPreset = managed ? *managed : preset;
            } catch (std::exception& e)
            {
                DBG ("Could not open preset :" + preset.getName());
                DBG ("Exception: " + String (e.what()));
            }
        }

        Preset* saveToPreset (const String& name, const std::vector<String>& tags)
        {
            Json jsonState;
            jsonState["settings"] = stateManager.makeJsonSnapshot();
            jsonState["settings"]["name"] = name.toStdString();
            jsonState["user"]["username"] = "local";
            jsonState["name"] = name.toStdString();
            jsonState["favourite"] = false;

            for (auto& tag : tags)
            {
                Json jsonTag;
                jsonTag["name"] = tag.toStdString();
                jsonState["tags"].push_back (jsonTag);
            }

            return installPreset (Preset (jsonState));
        }

        void resavePreset()
        {
            if (currentPreset.isValid())
            {
                currentPreset.updateTo (currentPreset.withState (stateManager.makeJsonSnapshot()));
                currentPreset.resave();
                displayPresetName (currentPreset.getName());
            }
        }

        Preset* installPreset (const Preset& preset)
        {
            if (managePreset (preset))
            {
                auto* managed = &presets.back();
                managed->saveTo (userPresetDirectory.getChildFile (preset.getName() + ".preset"));
                return managed;
            }

            if (auto* old = getPresetById (preset.getPresetId()))
            {
                old->updateTo (preset);
                return old;
            }

            return nullptr;
        }

        void uninstallPreset (Preset& preset)
        {
            if (auto* p = getPresetById (preset.getPresetId()))
            {
                p->remove();
                unmanagePreset (*p);
            }
        }

        void setFavourite (const String& presetId, bool favourite)
        {
            if (auto* p = getPresetById (presetId))
            {
                p->setFavourite (favourite);
                if (currentPreset.getPresetId() == presetId)
                    currentPreset = *p;
            }
        }

        std::list<Preset> searchLocal (const String& what, bool onlyFavourites)
        {
            if (what.isEmpty() && ! onlyFavourites)
                return presets;

            std::list<wcas::Preset> result;
            if (what.isEmpty() && onlyFavourites)
            {
                std::copy_if (std::begin (presets), std::end (presets), std::back_inserter (result), [] (const Preset& p) {
                    return p.isFavourite();
                });
            }
            else
            {
                auto sArr = StringArray::fromTokens (String (what).toLowerCase(), " ");
                sArr.removeEmptyStrings (true);

                std::copy_if (std::begin (presets), std::end (presets), std::back_inserter (result), [&] (const Preset& p) {
                    if (onlyFavourites && ! p.isFavourite())
                        return false;

                    for (const auto& s : sArr)
                    {
                        if (String (p.getName()).toLowerCase().contains (s) || String (p.getUsername()).toLowerCase().contains (s))
                            return true;

                        for (const auto& tag : p.getTags())
                            if (String (tag).toLowerCase().contains (s))
                                return true;
                    }

                    return false;
                });
            }

            return result;
        }

        File& getLocalPresetDirectory() { return userPresetDirectory; }

        File& getGlobalPresetDirectory() { return globalPresetDirectory; }

        const std::list<Preset>& getPresets() const { return presets; }

        Preset* getPresetById (const String& presetId)
        {
            if (presetId.isEmpty())
                return nullptr;

            auto preset = std::find_if (std::begin (presets), std::end (presets), [=] (const Preset& p) { return p.getPresetId() == presetId; });
            if (preset != std::end (presets))
                return &(*preset);
            return nullptr;
        }

        void nextPreset()
        {
            auto it = std::find (std::begin (presets), std::end (presets), currentPreset);
            if (it != std::end (presets))
            {
                auto next = std::next (it);
                if (next != std::end (presets))
                    loadPreset (*next);
                else
                    loadPreset (presets.front());
            }
        }

        void previousPreset()
        {
            auto it = std::find (std::begin (presets), std::end (presets), currentPreset);
            if (it != std::end (presets))
            {
                auto next = std::next (it, -1);
                if (next != std::end (presets))
                    loadPreset (*next);
                else
                    loadPreset (presets.back());
            }
        }

        Preset* getPresetByName (const String& presetName)
        {
            if (presetName.isEmpty())
                return nullptr;

            auto preset = std::find_if (std::begin (presets), std::end (presets), [=] (const Preset& p) { return p.getName() == presetName; });
            if (preset != std::end (presets))
                return &(*preset);
            return nullptr;
        }

        Preset getCurrentPreset() { return currentPreset; }

        void setCurrentPreset (Preset& newPreset) { currentPreset = newPreset; }

    private:
        void scanDiskPresets (const std::vector<File>& presetDirectories)
        {
            for (auto& dir : presetDirectories)
            {
                if (! dir.exists())
                    dir.createDirectory();

                RangedDirectoryIterator dirIt (dir, true, "*.preset");
                for (DirectoryEntry entry : dirIt)
                    managePreset (Preset::fromFile (entry.getFile()));
            }
        }

        bool managePreset (const Preset& preset)
        {
            if (! preset.isValid())
                return false;

            if (std::find (std::begin (presets), std::end (presets), preset) == std::end (presets))
            {
                presets.push_back (preset);
                return true;
            }
            return false;
        }

        void unmanagePreset (const Preset& preset)
        {
            presets.erase (std::remove (std::begin (presets), std::end (presets), preset), std::end (presets));
        }

        void displayPresetName (const String& newName)
        {
            setParameterFromUi (presetNameId, String (newName));
        }

        void changeListenerCallback (ChangeBroadcaster*) override
        {
            checkStateForChanges();
        }

        void checkStateForChanges()
        {
            auto currentPresetName = currentPreset.getName();
            auto undoDescriptions = stateManager.getUndoManager()->getUndoDescriptions();
            if (undoDescriptions.isEmpty() || undoDescriptions[0].contains (String ("Loading Preset:")))
                displayPresetName (currentPresetName);
            else
                displayPresetName ("  " + currentPresetName + " *");
        }

    public:
        const String presetNameId = "/preset/name";

    private:
        StateManager& stateManager;
        File userPresetDirectory, globalPresetDirectory;
        std::list<Preset> presets;
        Preset currentPreset;

        WeakReference<PresetManager>::Master masterReference;
        friend class WeakReference<PresetManager>;
        friend struct LoadPresetAction;
    };
}
