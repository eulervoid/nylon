/*
 *  FaustParameterConnector.h
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    // forward declare FProcessor
    class FaustProcessor;

    /**
     * UI implementation that adds Parameters to the Processor
     */
    struct FaustParameterConnector : faust::UI
    {
        FaustParameterConnector (FaustProcessor* processor,
            StateManager* stateManager,
            WavetableManager* wavetableManager,
            SignalRouter* signals,
            const String& parameterPrefix = "");

        // -- structuring utilities - not used..
        void openTabBox (const char* label) override;

        void openHorizontalBox (const char* label) override;

        void openVerticalBox (const char* label) override;

        void closeBox() override;

        // -- active widgets
        void addButton (const char* label, FAUSTFLOAT* zone) override;

        void addCheckButton (const char* label, FAUSTFLOAT* zone) override {}

        void addParameter (const String& id, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step);

        void addParameter (FaustPluginParameter* parameter, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step);

        /**
         * Used for parameters that concern another parameters moduation. The label is something like /path/to/patameter/modId0
         * with the last part specifying which modulation parameter is referred to.
         * setting the playerd note etc.
         * @param label unique string identifier
         * @param zone memory address of float value
         * @param init default value (not really used here)
         * @param min lower range limit (not really used here)
         * @param max upper range limit (not really used here)
         * @param step range quantization (not really used here)
         */
        void addVerticalSlider (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step) override;

        /**
         * Used for the actual parameters of the Faust dsp object that should be connected to the layout
         * @param label unique string identifier
         * @param zone memory address of float value
         * @param init default value
         * @param min lower range limit
         * @param max upper range limit
         * @param step range quantization
         */
        void addHorizontalSlider (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step) override;

        FaustPluginParameter::Mapping declaredMapType();

        ValueStringConversion<FAUSTFLOAT>::Type declaredStringConversion();

        /**
         * Used for parameters that are used programmatically, like starting or stopping the voice,
         * setting the playerd note etc.
         * @param label unique string identifier
         * @param zone memory address of float value
         * @param init default value (not really used here)
         * @param min lower range limit (not really used here)
         * @param max upper range limit (not really used here)
         * @param step range quantization (not really used here)
         */
        void addNumEntry (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step) override;

        // -- passive widgets
        void addHorizontalBargraph (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT min, FAUSTFLOAT max) override;

        void addVerticalBargraph (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT min, FAUSTFLOAT max) override;

        // -- soundfiles
        void addSoundfile (const char* label, const char* filename, faust::Soundfile** sf_zone) override;

        // -- metadata declarations
        virtual void declare (FAUSTFLOAT* zone, const char* key, const char* value) override;

    private:
        FaustProcessor* processor;
        std::map<std::string, std::string> prototype;
        StateManager* stateManager;
        WavetableManager* wavetableManager;
        SignalRouter* signals;
        String prefix { "" };
    };
}
