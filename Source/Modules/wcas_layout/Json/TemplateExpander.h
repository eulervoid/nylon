/*
 *  TemplateExpander.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#ifdef INCLUDE_FOR_DEVELOPMENT
    #include "../Json/json.hpp"
    #include <JuceHeader.h>
#endif

namespace wcas
{

    /**
     * A Wrapper for packing templates.
     */
    struct TemplateValue
    {
        TemplateValue (String componentId, String property, Json value) : componentId (std::move (componentId)),
                                                                          property (std::move (property)),
                                                                          value (std::move (value))
        {
        }

        String componentId, property;
        Json value;
    };

    class TemplateExpander
    {
    public:
        /**
         * Parse a json layout file and replace all json objects of type "Replacement" with
         * their corresponding template.
         * @param jsonApp The json layout file.
         */
        void parse (Json& jsonApp)
        {
            templates = findTemplates (jsonApp);

            auto& jsonLayout = jsonApp["layout"];
            if (jsonLayout.is_null() || !jsonLayout.is_object())
            {
                DBG ("Unable to find layout property in main object.");
                return;
            }

            expand (jsonLayout);
        }

    private:
        /**
         * Find all defined templates and put them in a map.
         * @param jsonApp The json layout file.
         * @return A map of templateIDs and templates.
         */
        std::map<std::string, Json> findTemplates (const Json& jsonApp)
        {
            std::map<std::string, Json> tMap {};

            auto jsonTemplates = jsonApp["templates"];
            if (jsonTemplates.is_null() || !jsonTemplates.is_array())
            {
                DBG ("Unable to find template property in main object.");
                return tMap;
            }

            for (auto jsonTemplate : jsonTemplates)
            {
                auto type = jsonTemplate["type"];
                if (type.is_null() || type != "template")
                    continue;

                auto name = jsonTemplate["name"];
                if (name.is_null() || !name.is_string())
                    continue;

                auto t = jsonTemplate["template"];
                if (t.is_null())
                    continue;

                tMap.emplace (name.get<std::string>(), t);
            }

            return tMap;
        }

        /**
         * Replace an object of type replacement with its template.
         * @param json
         */
        void expand (Json& json, std::vector<TemplateValue> leftOverValues = {})
        {
            auto type = json["type"];
            if (type.is_null() || !type.is_string())
            {
                DBG ("Invalid type! Skipping object.");
                jassertfalse;
                return;
            }

            std::vector<TemplateValue> lov;
            if (type == "replacement")
            {
                auto replacement = expandReplacement (json, leftOverValues);
                json.swap (replacement);
            }

            auto& elementTemplate = json["element"];
            if (!elementTemplate.is_null() && !elementTemplate.empty())
                expand (elementTemplate, leftOverValues);

            auto& children = json["children"];
            if (!children.is_null())
                for (auto& child : children)
                    expand (child, leftOverValues);
        }

        /**
         * Switch an object of type replacement with its template.
         * @param replacement The replacemant json object
         * @param leftOverValues These are template values, that were left of from another replacement.
         * They occur when recursively defining templates and referring to a deeper level json id that can't be found
         * until the a recursive template has been expanded.
         * @return A fully replaced and usable json object.
         */
        Json expandReplacement (const Json& replacement, std::vector<TemplateValue>& leftOverValues)
        {
            auto jsonTemplateName = replacement["template"];
            if (jsonTemplateName.is_null() || !jsonTemplateName.is_string())
            {
                DBG ("No template name in replacement defined!");
                jassertfalse;
                return Json();
            }

            auto t = templates[jsonTemplateName.get<std::string>()];
            if (t.is_null())
            {
                DBG ("Could not find template!");
                jassertfalse;
                return Json();
            }

            auto jsonValues = replacement["values"];
            if (jsonValues.is_null() || !jsonValues.is_array())
                return Json();

            // Join new values and left over values into one list.
            auto templateValues = getTemplateValues (jsonValues);
            templateValues.insert (std::end (templateValues), std::begin (leftOverValues), std::end (leftOverValues));
            leftOverValues.clear();

            for (const auto& tv : templateValues)
                if (!replace (tv, t))
                    leftOverValues.push_back (tv);

            return t;
        }

        /**
         * Get a list of values, that need to be replaced in the template.
         * @param jsonValues
         * @return
         */
        std::vector<TemplateValue> getTemplateValues (const Json& jsonValues)
        {
            std::vector<TemplateValue> templateValues;
            for (const auto& jtv : jsonValues)
            {
                if (jtv.is_array() && jtv.size() == 3)
                {
                    TemplateValue tv (jtv.at (0).get<std::string>(), jtv.at (1).get<std::string>(), jtv.at (2));
                    templateValues.push_back (tv);
                }
            }
            return templateValues;
        }

        /**
         * Replace all template values in the template.
         * @param templateValue The values to replace, if possible.
         * @param in The template
         */
        static bool replace (const TemplateValue& templateValue, Json& in)
        {
            auto id = in["id"];
            if (!id.is_null() && (id.get<std::string>() == templateValue.componentId))
            {
                auto& property = in[templateValue.property.toStdString()];
                if (!property.is_null())
                {
                    property = templateValue.value;
                    return true;
                }
            }
            else
            {
                auto& children = in["children"];
                if (!children.is_null() && children.is_array())
                    for (auto& child : children)
                        if (replace (templateValue, child))
                            return true;
            }

            return false;
        }

    private:
        std::map<std::string, Json> templates;
    };

}
