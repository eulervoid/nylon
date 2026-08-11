/*
 *  LevelMeter.h
 *  Nylon
 *
 *  Copyright (c) 2019 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include "Nylon.h"

namespace wcas
{

    class LevelMeter
    {
    public:
        LevelMeter (StateManager& stateManager, const std::string& id_gain, const std::string& id_left, const std::string& id_right)
            : levelLzone (0), levelRzone (0), gain (0.5f)
        {
            levelLParam = stateManager.registerAndOrGetParameter (id_left, true);
            levelRParam = stateManager.registerAndOrGetParameter (id_right, true);
            gainParam = stateManager.registerAndOrGetParameter (id_gain, true);
            gainParam->setDefault (0.5f);
            gainParam->setStringConversion (ValueStringConversion<float>::Type::FLOAT2);
            initZones();
        }

        void initZones()
        {
            levelLParam->addBargraphZone (&levelLzone);
            levelLParam->addBargraphZone (&levelLzone);
            levelLParam->addBargraphZone (&levelLzone);
            levelLParam->addBargraphZone (&levelLzone);
            levelLParam->addBargraphZone (&levelLzone);

            levelRParam->addBargraphZone (&levelRzone);
            levelRParam->addBargraphZone (&levelRzone);
            levelRParam->addBargraphZone (&levelRzone);
            levelRParam->addBargraphZone (&levelRzone);
            levelRParam->addBargraphZone (&levelRzone);

            gainParam->addValueZone (&gain);
        }

        void setLevelL (float level)
        {
            if (level == 0)
                levelLzone = 0;
            else
                levelLzone = std::max<float> (0, 1 + (0.2f * logf (level)));
        }

        void setLevelR (float level)
        {
            if (level == 0)
                levelRzone = 0;
            else
                levelRzone = std::max<float> (0, 1 + (0.2f * logf (level)));
        }

        FaustPluginParameter* levelLParam;
        FaustPluginParameter* levelRParam;
        float levelLzone;
        float levelRzone;

        FaustPluginParameter* gainParam;
        float gain;
    };
}
