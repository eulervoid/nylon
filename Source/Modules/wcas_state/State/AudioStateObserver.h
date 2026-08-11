/*
 *  AudioStateObserver.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class AudioStateObserver : protected ObservableTimer::Listener
    {
    public:
        AudioStateObserver (ObservableTimer& timer)
            : timer (timer),
              parameterMap(),
              lastUpdate (false)
        {
        }

        AudioStateObserver()
            : timer (30),
              parameterMap(),
              lastUpdate (false)
        {
        }

        /**
         * Link a list of parameters to ui parameters with the same path.
         * The path is a combination of parameterGroup and parameterId.
         * @param parameters
         */
        virtual void linkParameters (std::vector<FaustPluginParameter*> parameters)
        {
            if (!parameterMap.empty())
            {
                for (auto* parameter : parameters)
                {
                    auto id = parameter->getId();
                    for (auto& p : parameterMap)
                        if (id == parameterGroup + p.first)
                        {
                            parameterMap[p.first].parameter = parameter;
                            for (auto&& f : parameterMap[p.first].parameterFunctions)
                                f (parameter);
                        }
                }

                parameterUpdated();
                timer.addListener (this);
            }
        }

        virtual void parameterUpdated()
        {
            // override to update ui.
        }

        virtual /**
         * Signal, that this class accepts parameters with id name.
         * @param name
         */
            void
            registerParameter (const String& name)
        {
            if (name.isEmpty() || parameterMap.count (name) > 0)
                return;

            ParameterData pd;
            parameterMap.emplace (name, pd);
        }

        /**
         * Get first parameter.
         * @return
         */
        FaustPluginParameter* getParameter()
        {
            if (!parameterMap.empty())
                return (*parameterMap.begin()).second.parameter;
            else
                return nullptr;
        }

        /**
         * Get parameter with specified id.
         * @param parameterId
         * @return
         */
        FaustPluginParameter* getParameter (const String& parameterId)
        {
            if (parameterMap.count (parameterId))
                return parameterMap[parameterId].parameter;
            else
                return nullptr;
        }

        void setParameterGroup (const String& parameterGroup)
        {
            this->parameterGroup = parameterGroup;
        }

        /**
         * The parameterGroup defines the path of the module without it's parameter id.
         * @return
         */
        String getParameterGroup()
        {
            return parameterGroup;
        }

        std::vector<FaustPluginParameter*> getAllParameters()
        {
            std::vector<FaustPluginParameter*> parameters;
            parameters.reserve (parameterMap.size());
            for (auto& p : parameterMap)
                parameters.push_back (p.second.parameter);

            return parameters;
        }

        ObservableTimer& getTimer()
        {
            return timer;
        }

        /**
         * Calls beginGesture for a parameter with a certain ID.
         * @param parameterId
         */
        void beginChangeGestureFor (const String& parameterId)
        {
            if (auto* p = getParameter (parameterId))
                p->beginChangeGesture();
        }

        /**
         * Calls endGesture for a parameter with a certain ID.
         * @param parameterId
         */
        void endChangeGestureFor (const String& parameterId)
        {
            if (auto* p = getParameter (parameterId))
                p->endChangeGesture();
        }

        void addParameterFunction (const String& parameterId, std::function<void (FaustPluginParameter*)> func)
        {
            for (auto& p : parameterMap)
                if (p.first == parameterId)
                    p.second.parameterFunctions.push_back (func);
        }

    protected:
        void observableTimerCallback() override
        {
            bool update = false;
            for (auto& p : parameterMap)
                if (parameterUpdated (p.second))
                {
                    p.second.normalizedValue = p.second.parameter->getValueNormalized();
                    p.second.modId[0] = p.second.parameter->getModId (0);
                    p.second.modAmount[0] = p.second.parameter->getModAmount (0);
                    p.second.modType[0] = p.second.parameter->getModType (p.second.modId[0]);
                    p.second.modId[1] = p.second.parameter->getModId (1);
                    p.second.modAmount[1] = p.second.parameter->getModAmount (1);
                    p.second.modType[1] = p.second.parameter->getModType (p.second.modId[1]);
                    p.second.modValue = p.second.parameter->getValueModulated();

                    for (auto&& f : p.second.parameterFunctions) // these are specific listener functions. Very handy!
                        f (p.second.parameter);

                    update = true;
                }

            if (update || lastUpdate)
                parameterUpdated();

            lastUpdate = update;
        }

    private:
        struct ParameterData
        {
            FaustPluginParameter* parameter = nullptr;
            float normalizedValue = 0;
            float modValue = 0;
            std::array<int, 2> modId = { { 0, 0 } };
            std::array<float, 2> modAmount = { { 0, 0 } };
            std::array<FaustPluginParameter::ModType, 2> modType = { { FaustPluginParameter::UNSIGNED, FaustPluginParameter::UNSIGNED } };
            std::vector<std::function<void (FaustPluginParameter*)>> parameterFunctions;
        };

        /**
         * Checks if any parameter of this state was updated.
         * @param pd    The last values of the parameter
         * @return      True if the values have changed since the last check.
         *              False if they are still the same.
         */
        bool parameterUpdated (ParameterData& pd)
        {
            if (!pd.parameter)
                return false;
            else
            {
                bool updated = false;
                for (int slot = 0; slot < 2; slot++)
                {
                    auto newModId = pd.parameter->getModId (slot);
                    auto newModAmount = pd.parameter->getModAmount (slot);
                    auto newModType = pd.parameter->getModType (newModId);
                    updated = updated || (pd.modId[slot] != newModId) || (pd.modAmount[slot] != newModAmount) || (pd.modType[slot] != newModType);
                }

                return (areDifferent (pd.normalizedValue, pd.parameter->getValueNormalized()))
                       || (areDifferent (pd.modValue, pd.parameter->getValueModulated()))
                       || updated;
            }
        }

        bool areDifferent (float a, float b)
        {
            return std::abs (a - b) > wcas::floatCompare;
        }

    private:
        ObservableTimer timer;
        String parameterGroup;
        std::map<String, ParameterData> parameterMap;
        bool lastUpdate;
    };
}
