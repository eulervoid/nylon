/*
 *  Preset.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Preset
    {
    public:
        explicit Preset (const Json& json) : favourite (false)
        {
            try
            {
                if (! json.is_object())
                    return;

                if (wcas::json::has (json, "_id"))
                    presetId = json["_id"].get<std::string>();

                if (wcas::json::has (json, "name"))
                    name = json["name"].get<std::string>();

                if (wcas::json::has (json, "settings"))
                    settings = json["settings"];

                if (wcas::json::has (json, "user"))
                {
                    auto user = json["user"];
                    if (wcas::json::has (user, "username"))
                        username = user["username"].get<std::string>();
                }

                if (wcas::json::has (json, "tags"))
                    for (auto& t : json["tags"])
                        if (wcas::json::has (t, "name"))
                            tags.insert (t["name"].get<std::string>());

                if (wcas::json::has (json, "favourite") && json["favourite"].is_boolean())
                    favourite = json["favourite"].get<bool>();
                else if (wcas::json::has (json, "favoritized_by") || wcas::json::has (json, "favourized_by"))
                {
                    // Legacy cloud field: any non-empty list means favourited locally.
                    const auto& key = wcas::json::has (json, "favourized_by") ? "favourized_by" : "favoritized_by";
                    favourite = json[key].is_array() && ! json[key].empty();
                }
            } catch (std::exception&)
            {
            }
        }

        Preset (String presetId,
            String name,
            String username,
            Json settings,
            std::set<String> tags)
            : presetId (std::move (presetId)),
              name (std::move (name)),
              username (std::move (username)),
              settings (std::move (settings)),
              tags (std::move (tags)),
              favourite (false)
        {
        }

        void updateTo (const Preset& preset)
        {
            presetId = preset.getPresetId();
            name = preset.getName();
            username = preset.getUsername();
            settings = preset.getSettings();
            tags = preset.getTags();
            favourite = preset.isFavourite();
            resave();
        }

        String getPresetId() const { return presetId; }

        void setPresetId (const String& newId) { presetId = newId; }

        String getName() const { return name; }

        Json getSettings() const { return settings; }

        void setSettings (Json newSettings) { settings = std::move (newSettings); }

        String getUsername() const { return username; }

        std::set<String> getTags() const { return tags; }

        void setFavourite (bool shouldBeFavourite)
        {
            favourite = shouldBeFavourite;
            resave();
        }

        bool isFavourite() const { return favourite; }

        void saveTo (File target)
        {
            auto dir = target.getParentDirectory();
            auto stem = target.getFileNameWithoutExtension();
            auto ext = target.getFileExtension();
            int idx = 2;

            while (target.existsAsFile())
            {
                target = dir.getChildFile (stem + String (idx) + ext);
                idx++;
            }

            if (presetId.isEmpty())
                presetId = String::toHexString (target.hashCode());

            target.replaceWithText (toJson().dump (2));
            file = target;
        }

        void resave()
        {
            if (file.existsAsFile())
                file.replaceWithText (toJson().dump (2));
        }

        void remove()
        {
            if (file.existsAsFile())
                file.deleteFile();
        }

        Json toJson() const
        {
            Json json;
            json["_id"] = presetId.toStdString();
            json["name"] = name.toStdString();
            json["user"]["username"] = username.toStdString();
            json["settings"] = settings;
            json["favourite"] = favourite;

            json["tags"] = Json::array();
            for (const auto& t : tags)
            {
                Json tag;
                tag["name"] = t.toStdString();
                json["tags"].push_back (tag);
            }

            return json;
        }

        bool operator== (const Preset& rhs) const
        {
            if (presetId.isEmpty())
                return false;
            return getPresetId() == rhs.getPresetId();
        }

        Preset withState (Json newSettings) const
        {
            Preset p (presetId, name, username, std::move (newSettings), tags);
            p.favourite = favourite;
            p.file = file;
            return p;
        }

        bool isValid() const { return ! settings.is_null(); }

        bool isLocal() const { return file.existsAsFile(); }

        void setFile (File newFile) { file = std::move (newFile); }

        const File& getFile() const { return file; }

        static Preset fromFile (const File& file)
        {
            try
            {
                auto json = Json::parse (file.loadFileAsString().toStdString());
                if (isValidPreset (json))
                {
                    Preset preset (json);
                    preset.setFile (file);
                    return preset;
                }
            } catch (...)
            {
            }
            return Preset (Json());
        }

        static bool isValidPreset (const Json& json)
        {
            if (! json.is_object())
                return false;
            if (! wcas::json::has (json, "_id"))
                return false;
            if (! wcas::json::has (json, "name"))
                return false;
            if (! wcas::json::has (json, "settings"))
                return false;
            if (! wcas::json::has (json, "tags"))
                return false;
            return true;
        }

    private:
        String presetId, name, username;
        Json settings;
        std::set<String> tags;
        bool favourite = false;
        File file;
    };

}
