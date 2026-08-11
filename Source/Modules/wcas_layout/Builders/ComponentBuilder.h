/*
 *  ComponentBuilder.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ComponentBuilder : public AbstractBuilder
    {
    public:
        ComponentBuilder (ObservableTimer& uiTimer)
            : AbstractBuilder (uiTimer)
        {
            addBuilder ("layout", std::make_shared<LayoutBuilder> (uiTimer));
            addBuilder ("base", std::make_shared<BaseBuilder> (uiTimer));
            addBuilder ("stack", std::make_shared<StackBuilder> (uiTimer));
            addBuilder ("overlay", std::make_shared<OverlayBuilder> (uiTimer));
            addBuilder ("viewer", std::make_shared<ViewerBuilder> (uiTimer));

            addBuilder ("bezierView", std::make_shared<BezierViewBuilder> (uiTimer));
            addBuilder ("filter", std::make_shared<FilterEditorBuilder> (uiTimer));
            addBuilder ("chorus", std::make_shared<ChorusEditorBuilder> (uiTimer));
            addBuilder ("delay", std::make_shared<DelayEditorBuilder> (uiTimer));
            addBuilder ("routing", std::make_shared<RoutingViewBuilder> (uiTimer));

            addBuilder ("adsr", std::make_shared<AdsrEditorBuilder> (uiTimer));
            addBuilder ("lfo", std::make_shared<LfoEditorBuilder> (uiTimer));
            addBuilder ("oscilloscope", std::make_shared<OscilloscopeBuilder> (uiTimer));
            addBuilder ("scope", std::make_shared<TriggeredScopeBuilder> (uiTimer));
            addBuilder ("indicator", std::make_shared<IndicatorBuilder> (uiTimer));

            addBuilder ("knob", std::make_shared<KnobBuilder> (uiTimer));
            addBuilder ("button", std::make_shared<ButtonBuilder> (uiTimer));
            addBuilder ("label", std::make_shared<LabelBuilder> (uiTimer));
            addBuilder ("valuelabel", std::make_shared<ValueLabelBuilder> (uiTimer));
            addBuilder ("iconChoice", std::make_shared<IconChoiceBuilder> (uiTimer));
            addBuilder ("textChoice", std::make_shared<TextChoiceBuilder> (uiTimer));
            addBuilder ("modulatorIcon", std::make_shared<ModulatorIconBuilder> (uiTimer));
            addBuilder ("textfield", std::make_shared<TextfieldBuilder> (uiTimer));
            addBuilder ("text", std::make_shared<TextBuilder> (uiTimer));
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
            Base* component = nullptr;

            auto type = wcas::json::getString (json, "type");
            if (type.isEmpty())
            {
                jassertfalse;
                DBG ("Invalid type! Skipping object. Json: " + json.dump (2));
                return nullptr;
            }

            // look for builder and create component.
            auto builder = builders.find (type);
            if (builder != builders.end())
                component = builder->second->build (json);
            else
                return nullptr;

            // add all children recursively
            auto& children = json["children"];
            if (!children.is_null() && children.is_array())
                for (auto&& child : children)
                {
                    component->addChildAndTakeOwnerShip (build (child));
                }

            return component;
        }

        /**
         * Add a builder for a specific type to the list.
         * @param type
         * @param builder
         */
        void addBuilder (const String& type, std::shared_ptr<AbstractBuilder> builder)
        {
            builders.emplace (type, builder);
        }

    private:
        std::map<String, std::shared_ptr<AbstractBuilder>> builders;
    };
}
