/*
 *  FaustParameterConnector.cpp
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "wcas_audio.h"

wcas::FaustParameterConnector::FaustParameterConnector (
    wcas::FaustProcessor* processor,
    wcas::StateManager* stateManager,
    WavetableManager* wavetableManager,
    SignalRouter* signals,
    const String& parameterPrefix)
    : processor (processor),
      stateManager (stateManager),
      wavetableManager (wavetableManager),
      signals (signals),
      prefix (parameterPrefix)
{
}

void wcas::FaustParameterConnector::openTabBox (const char* label)
{
}

void wcas::FaustParameterConnector::openHorizontalBox (const char* label)
{
    //prefix += String("/") + label;
}

void wcas::FaustParameterConnector::openVerticalBox (const char* label)
{
    //prefix += String("/") + label;
}

void wcas::FaustParameterConnector::closeBox()
{
    //prefix += String("/") + label;
}

void wcas::FaustParameterConnector::addParameter (const String& id, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step)
{
    auto* parameter = stateManager->registerAndOrGetParameter (id, true);
    addParameter (parameter, zone, init, min, max, step);
}

void wcas::FaustParameterConnector::addParameter (wcas::FaustPluginParameter* parameter, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step)
{
    parameter->addValueZone (zone);
    if (!parameter->isInitialised())
    {
        parameter->setMapping (declaredMapType(), min, max);
        parameter->setStringConversion (declaredStringConversion());
        parameter->setDefault (init);
        parameter->automatable = true;
        parameter->persistent = true;
        parameter->doneInitialising();
    }
    prototype.clear();
}

void wcas::FaustParameterConnector::addVerticalSlider (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step)
{
    // add modulation parameters
    String id = prefix + "/" + String (label).upToLastOccurrenceOf ("/", false, false);
    int type = String (label).fromLastOccurrenceOf ("/", false, false).getIntValue();
    FaustPluginParameter* parameter = stateManager->registerAndOrGetParameter (id, true);
    parameter->modulatable = true;

    switch (type)
    {
        case 0:
            addParameter (parameter, zone, init, min, max, step);
            break;
        case 1:
            parameter->addModId0Zone (zone);
            break;
        case 2:
            parameter->addModAmount0Zone (zone);
            break;
        case 3:
            parameter->addModId1Zone (zone);
            break;
        case 4:
            parameter->addModAmount1Zone (zone);
            break;
        default:
            jassertfalse; // unexpected value
    }
    prototype.clear();
}

void wcas::FaustParameterConnector::addHorizontalSlider (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step)
{
    auto id = prefix + String ("/") + String (label);
    addParameter (id, zone, init, min, max, step);
}

wcas::FaustPluginParameter::Mapping wcas::FaustParameterConnector::declaredMapType()
{
    auto mt = prototype.find ("mapping");
    if (mt == prototype.end())
        return FaustPluginParameter::Mapping::LINEAR;
    else
    {
        if (mt->second.compare ("log") == 0)
            return FaustPluginParameter::Mapping::LOGARITHMIC;
        else if (mt->second.compare ("skew3") == 0)
            return FaustPluginParameter::Mapping::SKEW03;
        else if (mt->second.compare ("skew5") == 0)
            return FaustPluginParameter::Mapping::SKEW05;
        else if (mt->second.compare ("stepped") == 0)
            return FaustPluginParameter::Mapping::STEPPED;
        else
            return FaustPluginParameter::Mapping::LINEAR;
    }
}

ValueStringConversion<FAUSTFLOAT>::Type wcas::FaustParameterConnector::declaredStringConversion()
{
    auto mt = prototype.find ("conversion");
    if (mt == prototype.end())
        return ValueStringConversion<FAUSTFLOAT>::Type::FLOAT2;
    else
    {
        if (mt->second.compare ("float0") == 0)
            return ValueStringConversion<FAUSTFLOAT>::Type::FLOAT0;
        else if (mt->second.compare ("float2") == 0)
            return ValueStringConversion<FAUSTFLOAT>::Type::FLOAT2;
        else if (mt->second.compare ("percent") == 0)
            return ValueStringConversion<FAUSTFLOAT>::Type::PERCENT;
        else if (mt->second.compare ("time") == 0)
            return ValueStringConversion<FAUSTFLOAT>::Type::TIME;
        else if (mt->second.compare ("freq") == 0)
            return ValueStringConversion<FAUSTFLOAT>::Type::FREQ;
        else if (mt->second.compare ("synceddelay") == 0)
            return ValueStringConversion<FAUSTFLOAT>::Type::SYNCEDDELAY;
        else
            return ValueStringConversion<FAUSTFLOAT>::Type::FLOAT2;
    }
}

void wcas::FaustParameterConnector::addNumEntry (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step)
{
    //addParameterReal(label, zone, init, min, max, step);
    if (std::strcmp (label, "bpm") == 0)
    {
        processor->addBpmZone (zone);
    }
    else if (std::strcmp (label, "gate") == 0)
    {
        processor->addGateZone (zone);
    }
    else if (std::strcmp (label, "noteNumber") == 0)
    {
        processor->addNoteNumberZone (zone);
    }
    else if (std::strcmp (label, "noteFrequency") == 0)
    {
        processor->addNoteFrequencyZone (zone);
    }
    else if (std::strcmp (label, "noteOnVelocity") == 0)
    {
        processor->addNoteOnVelocityZone (zone);
    }
    else if (std::strcmp (label, "noteOffVelocity") == 0)
    {
        processor->addNoteOffVelocityZone (zone);
    }
    else if (std::strcmp (label, "notePressure") == 0)
    {
        processor->addNotePressureZone (zone);
    }
    else if (std::strcmp (label, "notePitchbend") == 0)
    {
        processor->addNotePitchbendZone (zone);
    }
    else if (std::strcmp (label, "noteTimbre") == 0)
    {
        processor->addNoteTimbreZone (zone);
    }
    else if (std::strcmp (label, "done") == 0)
    {
        processor->addDoneZone (zone);
    }
    else if (std::strcmp (label, "bypass") == 0)
    {
        processor->addBypassZone (zone);
    }
    else if (std::strcmp (label, "raw") == 0)
    {
        processor->addRawParameter (zone, init);
    }
    else
        jassertfalse; // trying to add an internal parameter that is not handled.
}

void wcas::FaustParameterConnector::addHorizontalBargraph (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT min, FAUSTFLOAT max)
{
    // there is no difference between v and h bargraphs in this app..
    if (std::strcmp (label, "done") == 0)
    {
        processor->addDoneZone (zone);
    }
    else if (std::strcmp (label, "bypass") == 0)
    {
        processor->addBypassZone (zone);
    }
    else
    {
        auto id = prefix + "/" + String (label);
        signals->connectSource (id, zone);
    }
}

void wcas::FaustParameterConnector::addButton (const char* label, FAUSTFLOAT* zone)
{
    signals->connectDestination (label, zone);
}

void wcas::FaustParameterConnector::addVerticalBargraph (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT min, FAUSTFLOAT max)
{
    auto id = prefix + "/" + String (label);
    FaustPluginParameter* parameter = stateManager->registerAndOrGetParameter (id, true);
    parameter->addBargraphZone (zone);
}

void wcas::FaustParameterConnector::addSoundfile (const char* label, const char* filename, faust::Soundfile** sf_zone)
{
    // filename is "{'x'}" / "{'y'}" (Faust soundfile url)
    auto axis = String (filename)
                    .fromFirstOccurrenceOf ("'", false, false)
                    .upToFirstOccurrenceOf ("'", false, false);
    auto labelStr = String (label);
    if (axis.isNotEmpty() && labelStr.endsWith ("/" + axis))
        labelStr = labelStr.dropLastCharacters (axis.length() + 1);

    auto pre = prefix + "/" + labelStr;
    auto post = String ("/") + axis;
    auto table = wavetableManager->getOrCreateWavetable (pre + post);
    table->addZone (sf_zone);
    if (!table->isInitialised())
    {
        auto generator = std::make_shared<GeometricWavetableGenerator> (pre, post, *stateManager);
        table->setGenerator (generator);
    }
}

void wcas::FaustParameterConnector::declare (FAUSTFLOAT* zone, const char* key, const char* value)
{
    prototype.emplace (key, value);
}
