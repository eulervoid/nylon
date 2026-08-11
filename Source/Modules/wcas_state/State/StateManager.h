/*
 *  StateManager.h
 *  Nylon
 *
 *  Copyright (c) 2017 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class StateManager
    {
    public:
        explicit StateManager (AudioProcessor* processor) : processor (processor),
                                                            lastStateName ("preset")
        {
        }

        void undo()
        {
            undoManager.undo();
        }

        void redo()
        {
            undoManager.redo();
        }

        void clearUndoHistory()
        {
            undoManager.clearUndoHistory();
        }

        UndoManager* getUndoManager()
        {
            return &undoManager;
        }

        bool hasParameter (const String& id)
        {
            auto existing = parameters.find (id);
            return existing == parameters.end();
        }

        /**
         * Gets the parameter object for the given id. Creates and returns it, if it doesn't exist yet.
         * @param id unique parameter identifier
         * @return the parameter object responsible for the given id
         */
        FaustPluginParameter* registerAndOrGetParameter (String id, bool addToProcessor = true)
        {
            auto existing = parameters.find (id);
            if (existing == parameters.end())
            {
                FaustPluginParameter* parameter = new FaustPluginParameter (String (id), &undoManager);
                parameters.insert ({ id, parameter });
                if (addToProcessor)
                    processor->addParameter (parameter);

                return parameter;
            }
            else
            {
                if (addToProcessor && !processor->getParameters().contains (existing->second))
                {
                    processor->addParameter (existing->second);
                }

                return existing->second;
            }
        }

        /**
         * Gets a parameter by id, returns nullptr if it does not exist.
         * @param id
         * @return
         */
        FaustPluginParameter* getParameter (const String& id)
        {
            auto existing = parameters.find (id);
            if (existing == parameters.end())
                return nullptr;
            else
                return existing->second;
        }

        void updateParameters (int lastTriggeredVoiceId)
        {
            for (auto& param : parameters)
            {
                param.second->setLastTriggeredVoiceId (lastTriggeredVoiceId);
                param.second->updateZones();
            }
        }

        void clearZones()
        {
            for (auto& param : parameters)
                param.second->clearZones();
        }

        std::vector<FaustPluginParameter*> getModTypeParameters()
        {
            std::vector<FaustPluginParameter*> modTypeParams;
            // modulators 1 and 6 are not switchable because they are amp envs
            // therefor excluded in the loop
            for (int i = 1; i < 5; i++)
            {
                std::stringstream stream;
                stream << "/modulator" << i + 1 << "/type";
                FaustPluginParameter* param = getParameter (stream.str());
                if (param != nullptr)
                {
                    modTypeParams.push_back (param);
                }
                else
                    jassertfalse;
            }
            jassert (modTypeParams.size() == 4);
            return modTypeParams;
        }

        void setModulationTypeParameters()
        {
            std::vector<FaustPluginParameter*> modTypeParams = getModTypeParameters();
            for (auto pair : parameters)
            {
                // if this fails you're setting modTypeParameters more than once.
                pair.second->linkModTypeParameters (modTypeParams);
            }
        }

        void initCircle()
        {
            std::array<String, 2> ids { "/a/oscillator", "/b/oscillator" };
            std::array<String, 2> forms { "/left", "/right" };
            std::array<String, 3> handles { "/left", "/knot", "/right" };
            std::array<String, 2> coordinates { "/x", "/y" };

            std::vector<String> parameters;
            for (auto& id : ids)
                for (auto& form : forms)
                    for (int i = 0; i < 4; i++)
                        for (auto& handle : handles)
                            for (auto& coordinate : coordinates)
                            {
                                auto pid = id + form + "/nodes/" + std::to_string (i) + handle + coordinate;
                                parameters.push_back (pid);
                            }

            std::vector<float> cds { -.55f, 1, 0, 1, .55f, 1, 1, .55f, 1, 0, 1, -.55f, .55f, -1, 0, -1, -.55f, -1, -1, -.55f, -1, 0, -1, .55f };

            int idx = 0;
            for (auto s : parameters)
            {
                if (this->parameters.find (s) != this->parameters.end())
                    if (auto* p = this->parameters.at (s))
                    {
                        p->setValueDenormalized (cds[idx]);
                        idx++;
                        if (idx > 23)
                            idx = 0;
                    }
            }
        }

        std::vector<FaustPluginParameter*> getParameterVector()
        {
            std::vector<FaustPluginParameter*> paramVector;
            for (auto& p : parameters)
            {
                paramVector.emplace_back (p.second);
            }
            return paramVector;
        }

        Json makeJsonSnapshot()
        {
            Json jstate {};
            jstate["name"] = lastStateName.toStdString();
            Json& jparams = jstate["parameters"];
            Json& jmods = jstate["modulations"];

            for (auto& p : parameters)
            {
                if (!p.second->persistent)
                    continue;

                auto id = Json::json_pointer (p.first.toStdString());
                jparams[id] = p.second->getValueDenormalized();
                if (p.second->modulatable)
                {
                    for (int i = 0; i < 2; i++)
                    {
                        if (p.second->getModId (i) == 0)
                            continue;

                        Json jmod {};
                        jmod["mod_id"] = p.second->getModId (i);
                        jmod["amount"] = p.second->getModAmount (i);
                        jmods[id].push_back (jmod);
                    }
                }
            }

            return jstate;
        }

        void restoreJsonSnapshot (Json jstate)
        {
            lastStateName = jstate["name"].get<std::string>();
            Json& jparams = jstate["parameters"];
            Json& jmods = jstate["modulations"];

            // keep track of some things for error handling / debugging
            String lastParamId { "none" };

            // we need to first initialize these parameters. The order is important
            for (auto& p : parameters)
                if (p.first == "/preferences/audio/voices")
                    initParameterValue (p.first, p.second, jparams);

            for (auto& p : parameters)
            {
                lastParamId = p.first;

                try
                {
                    if (p.first == "/preferences/audio/voices" || !p.second->persistent)
                        continue;

                    initParameterValue (p.first, p.second, jparams);
                    initParameterModulations (p.first, p.second, jmods);

                } catch (const nlohmann::json::exception& e)
                {
                    DBG ("Error while trying to restore parameter: " + String (lastParamId));
                    DBG ("Exception was thrown: " + String (e.what()));
                }
            }

            processor->reset();
        }

        String getLastStateName()
        {
            return lastStateName;
        }

    private:
        void initParameterValue (const String& id, FaustPluginParameter* parameter, Json& jsonParameters)
        {
            float parameterValue = jsonParameters[Json::json_pointer (id.toStdString())];
            parameter->setValueDenormalized (parameterValue);
        }

        void initParameterModulations (const String& id, FaustPluginParameter* parameter, Json& jsonModulations)
        {
            parameter->clearModulations();

            int i = 0;
            for (auto& mod : jsonModulations[Json::json_pointer (id.toStdString())])
            {
                int modId = mod["mod_id"];
                float modAmount = mod["amount"];

                if (modId != 0 && modAmount != 0)
                    parameter->setModulation (i, modId, modAmount);

                i++;
            }
        }

    private:
        std::map<String, FaustPluginParameter*> parameters;
        AudioProcessor* processor;
        UndoManager undoManager;
        String lastStateName;
    };

}
