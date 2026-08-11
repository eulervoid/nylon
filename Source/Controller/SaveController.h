/*
 *  SaveController.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class SaveController : public UiStateObserver
    {
    public:
        struct Components
        {
            wcas::Button *saveHeaderBtn, *saveBtn, *resaveHeaderBtn;
            Base* dialog;
        };

        SaveController (Components components, PresetManager& presetManager) : components (components),
                                                                               presetManager (presetManager)
        {
            registerUiParameterId (savePresetName);
            registerUiParameterId (saveTags);
            registerUiParameterId (saveInfo);

            components.saveHeaderBtn->setOnButtonClickFunction ([this]() {
                this->resetInputs();
                this->components.dialog->setVisible (true);
            });

#ifdef JUCE_DEBUG
            components.resaveHeaderBtn->setVisible (true);
            components.resaveHeaderBtn->setOnButtonClickFunction ([this]() {
                this->presetManager.resavePreset();
            });
#else
            components.resaveHeaderBtn->setVisible (false);
#endif

            components.saveBtn->getButton().addShortcut (KeyPress (KeyPress::returnKey));
            components.saveBtn->setOnButtonClickFunction ([this]() {
                if (validate())
                {
                    auto* localPreset = this->presetManager.saveToPreset (this->getName(), this->getTagsVector());
                    this->components.dialog->setVisible (false);
                    this->presetManager.loadPreset (*localPreset);
                }
            });
        }


        bool validate()
        {
            if (getName().isEmpty())
            {
                showMessage ("Please enter a preset name.");
                return false;
            }

            if (getTags().isEmpty())
            {
                showMessage ("Please enter at least one tag.");
                return false;
            }

            return true;
        }

        void resetInputs()
        {
            showMessage ("Name and tag your baby!");
            setParameterFromUi (savePresetName, "");
            setParameterFromUi (saveTags, "");
        }

        void showMessage (const std::string& message)
        {
            setParameterFromUi (saveInfo, String (message));
        }

        void uiTextParameterChanged (const juce::String& uiParameterId, const juce::String& text)
        {
            if (uiParameterId == savePresetName)
                name = text;
            else if (uiParameterId == saveTags)
                tags = text;
        }

        const juce::String getName()
        {
            return name;
        }

        const juce::String getTags()
        {
            return tags;
        }

        const std::vector<juce::String> getTagsVector()
        {
            auto tags = String (getTags()).replace (",", " ", true);
            auto tagArray = StringArray::fromTokens (tags, " ", "\"");
            tagArray.removeEmptyStrings (true);

            std::vector<juce::String> tagVector;
            for (const auto& t : tagArray)
                tagVector.push_back (t);

            return tagVector;
        }

    public:
        const juce::String savePresetName = "/save/name";
        const juce::String saveTags = "/save/tags";
        const juce::String saveInfo = "/save/info";

    private:
        Components components;
        PresetManager& presetManager;
        Json state;
        juce::String name, tags;
    };
}
