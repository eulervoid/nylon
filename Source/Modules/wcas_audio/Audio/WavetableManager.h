/*
 *  WavetableManager.h
 *  Nylon
 *
 *  Copyright (c) 2019 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef NYLON_BUFFERMANAGER_H
#define NYLON_BUFFERMANAGER_H

#define MAX_SOUNDFILE_PARTS 1

#ifdef _MSC_VER
    #define PRE_PACKED_STRUCTURE __pragma (pack (push, 1))
    #define POST_PACKED_STRUCTURE \
        ;                         \
        __pragma (pack (pop))
#else
    #define PRE_PACKED_STRUCTURE
    #define POST_PACKED_STRUCTURE __attribute__ ((__packed__))
#endif

namespace faust
{

    PRE_PACKED_STRUCTURE
    struct Soundfile
    {
        FAUSTFLOAT** fBuffers;
        int fLength[MAX_SOUNDFILE_PARTS]; // length of each part
        int fSampleRate[MAX_SOUNDFILE_PARTS]; // sample rate of each part
        int fOffset[MAX_SOUNDFILE_PARTS]; // offset of each part in the global buffer
        int fChannels; // max number of channels of all concatenated files

        Soundfile()
        {
            fBuffers = nullptr;
            fChannels = -1;
        }

        ~Soundfile()
        {
            // Free the real channels only
            for (int chan = 0; chan < fChannels; chan++)
            {
                delete fBuffers[chan];
            }
            delete[] fBuffers;
        }

    } POST_PACKED_STRUCTURE;

};

namespace wcas
{

    enum CoordinateType {
        X,
        Y
    };

    struct PointParameters
    {
        std::vector<FaustPluginParameter*>& get (CoordinateType c)
        {
            if (c == X)
                return x;
            else
                return y;
        }

        std::vector<FaustPluginParameter*> x;
        std::vector<FaustPluginParameter*> y;
    };

    class GeometricWavetableGenerator : AudioProcessorParameterWithID::Listener
    {
    public:
        using Soundfile = faust::Soundfile;

        GeometricWavetableGenerator (const String& prefix, const String& postfix, StateManager& stateManager)
            : stateManager (stateManager)
        {
            if (postfix == "/x")
                coordinateType = CoordinateType::X;
            else
                coordinateType = CoordinateType::Y;

            N = 4;
            for (int i = 0; i < N; i++)
            {
                auto pre = prefix + String ("/nodes/") + String (i);
                knots.x.push_back (addParameter (pre + "/knot/x"));
                lefts.x.push_back (addParameter (pre + "/left/x"));
                rights.x.push_back (addParameter (pre + "/right/x"));
                knots.y.push_back (addParameter (pre + "/knot/y"));
                lefts.y.push_back (addParameter (pre + "/left/y"));
                rights.y.push_back (addParameter (pre + "/right/y"));
            }
        }

        FaustPluginParameter* addParameter (const String& id)
        {
            auto* parameter = stateManager.registerAndOrGetParameter (id);
            if (!parameter->isInitialised())
            {
                parameter->setMapping (FaustPluginParameter::Mapping::LINEAR, -100, 100);
                parameter->setStringConversion (ValueStringConversion<FAUSTFLOAT>::Type::FLOAT2);
                parameter->setDefault (-100);
                parameter->automatable = true;
                parameter->persistent = true;
                parameter->doneInitialising();
            }
            parameter->addListener (this);
            return parameter;
        }

        struct CurvePosition
        {
            int section;
            float t;
        };

        CurvePosition curvePosition (int iteration, int size)
        {
            FAUSTFLOAT position = N * (iteration / FAUSTFLOAT (size));
            FAUSTFLOAT section = floor (position);
            FAUSTFLOAT t = position - section;
            return { int (section), t };
        }

        std::shared_ptr<Soundfile> defaultsound (int size)
        {
            auto wavetable = std::make_shared<Soundfile>();
            wavetable->fBuffers = new FAUSTFLOAT*[1];
            wavetable->fBuffers[0] = new FAUSTFLOAT[size];
            wavetable->fLength[0] = size;
            wavetable->fChannels = 1;
            wavetable->fSampleRate[0] = 44100;
            wavetable->fOffset[0] = 0;

            for (int i = 0; i < size; i++)
            {
                wavetable->fBuffers[0][i] = 0;
            }

            return wavetable;
        }

        bool parametersAreInitialised()
        {
            bool initialised = true;
            for (int i = 0; i < N; i++)
            {
                initialised = initialised && knots.x[i]->getValueDenormalized() != -100 && lefts.x[i]->getValueDenormalized() != -100 && rights.x[i]->getValueDenormalized() != -100 && knots.y[i]->getValueDenormalized() != -100 && lefts.y[i]->getValueDenormalized() != -100 && rights.y[i]->getValueDenormalized() != -100;
            }
            return initialised;
        }

        std::shared_ptr<Soundfile> generate (int size)
        {
            if (!parametersAreInitialised())
                return defaultsound (size);

            if (size <= 1)
                return defaultsound (size);

            // generate distance table (heap — size can be large enough to blow the stack as a VLA)
            std::vector<FAUSTFLOAT> dtable (static_cast<size_t> (size));
            std::vector<FAUSTFLOAT> ttable (static_cast<size_t> (size));
            FAUSTFLOAT distance = 0;
            dtable[0] = 0;
            ttable[0] = 0;
            for (int i = 1; i < size; i++)
            {
                auto previous = curvePosition (i - 1, size);
                auto current = curvePosition (i, size);
                FAUSTFLOAT px = section_value (CoordinateType::X, previous.section, previous.t);
                FAUSTFLOAT py = section_value (CoordinateType::Y, previous.section, previous.t);
                FAUSTFLOAT cx = section_value (CoordinateType::X, current.section, current.t);
                FAUSTFLOAT cy = section_value (CoordinateType::Y, current.section, current.t);
                distance += sqrt ((cx - px) * (cx - px) + (cy - py) * (cy - py));
                dtable[static_cast<size_t> (i)] = distance;
                ttable[static_cast<size_t> (i)] = current.section + current.t;
            }

            // calculate index and interpolation value from distance table
            // use t table to get appropriate t values for the distances
            std::vector<FAUSTFLOAT> scaled_ttable (static_cast<size_t> (size));
            scaled_ttable[0] = 0;
            auto totalDistance = dtable[static_cast<size_t> (size - 1)];
            if (totalDistance <= 0)
                return defaultsound (size);

            int di = 1;

            for (int i = 1; i < size; i++)
            {
                auto targetDistance = (float (i) / size) * totalDistance;
                while (di < size - 1 && targetDistance > dtable[static_cast<size_t> (di)])
                    di++;
                FAUSTFLOAT previousDistance = dtable[static_cast<size_t> (di - 1)];
                FAUSTFLOAT currentDistance = dtable[static_cast<size_t> (di)];

                if (previousDistance == currentDistance)
                {
                    scaled_ttable[static_cast<size_t> (i)] = ttable[static_cast<size_t> (di)];
                    continue;
                }

                FAUSTFLOAT delta = (targetDistance - currentDistance) / (previousDistance - currentDistance);
                scaled_ttable[static_cast<size_t> (i)] = (delta * ttable[static_cast<size_t> (di - 1)]) + ((1 - delta) * ttable[static_cast<size_t> (di)]);
            }

            auto wavetable = std::make_shared<Soundfile>();
            wavetable->fBuffers = new FAUSTFLOAT*[1];
            wavetable->fBuffers[0] = new FAUSTFLOAT[size];
            wavetable->fLength[0] = size;
            wavetable->fChannels = 1;
            wavetable->fSampleRate[0] = 44100;
            wavetable->fOffset[0] = 0;

            for (int i = 0; i < size; i++)
            {
                int section = int (floor (scaled_ttable[static_cast<size_t> (i)]));
                float t = scaled_ttable[static_cast<size_t> (i)] - section;
                wavetable->fBuffers[0][i] = section_derivative (coordinateType, section, t);
            }

            return wavetable;
        }

        FAUSTFLOAT section_value (CoordinateType c, int node, FAUSTFLOAT t)
        {
            int next = (node + 1) % N;
            return bezier_value (t,
                knots.get (c)[node]->getValueDenormalized(),
                rights.get (c)[node]->getValueDenormalized(),
                lefts.get (c)[next]->getValueDenormalized(),
                knots.get (c)[next]->getValueDenormalized());
        }

        FAUSTFLOAT section_derivative (CoordinateType c, int node, FAUSTFLOAT t)
        {
            int next = (node + 1) % N;
            return bezier_derivative (t,
                knots.get (c)[node]->getValueDenormalized(),
                rights.get (c)[node]->getValueDenormalized(),
                lefts.get (c)[next]->getValueDenormalized(),
                knots.get (c)[next]->getValueDenormalized());
        }

        FAUSTFLOAT bezier_value (FAUSTFLOAT t, FAUSTFLOAT a, FAUSTFLOAT b, FAUSTFLOAT c, FAUSTFLOAT d)
        {
            FAUSTFLOAT u = 1 - t;
            FAUSTFLOAT tt = t * t;
            FAUSTFLOAT uu = u * u;
            FAUSTFLOAT uuu = uu * u;
            FAUSTFLOAT ttt = tt * t;

            FAUSTFLOAT v = a * uuu; // first term
            v += b * 3 * uu * t; // second term
            v += c * 3 * u * tt; // third term
            v += d * ttt;

            return v;
        }

        FAUSTFLOAT bezier_derivative (FAUSTFLOAT t, FAUSTFLOAT a, FAUSTFLOAT b, FAUSTFLOAT c, FAUSTFLOAT d)
        {
            FAUSTFLOAT v1 = a * -3 + b * 9 - c * 9 + d * 3;
            FAUSTFLOAT v2 = a * 6 - b * 12 + c * 6;
            FAUSTFLOAT v3 = a * -3 + b * 3;
            return v1 * t * t + v2 * t + v3;
        }

        std::function<void()> updateCallback;

    private:
        void parameterValueChanged (int parameterIndex, float newValue) override
        {
            if (newValue == 0)
                return; // zero morph: leave buffer unchanged
            if (updateCallback)
                updateCallback();
        }

        void parameterGestureChanged (int parameterIndex, bool gestureIsStarting) override {}

    private:
        int N;
        // keeps track if this is a generator for the x or y table
        CoordinateType coordinateType;
        PointParameters knots;
        PointParameters lefts;
        PointParameters rights;
        StateManager& stateManager;
    };

    class Wavetable
    {
    public:
        using Soundfile = faust::Soundfile;

        Wavetable (int size)
            : size (size)
        {
        }

        void updateTable()
        {
            if (generator == nullptr)
                return;
            nextBuffer = generator->generate (size);
            releasePool.add (nextBuffer);
        }

        void updateZones()
        {
            if (nextBuffer)
            {
                for (auto zone : zones)
                {
                    *zone = nextBuffer.get();
                }
                std::atomic_store (&buffer, nextBuffer);
                nextBuffer = nullptr;
            }
        }

        void addZone (Soundfile** zone)
        {
            zones.push_back (zone);
        }

        void clearZones()
        {
            zones.clear();
        }

        bool isInitialised()
        {
            return generator != nullptr;
        }

        void setGenerator (std::shared_ptr<GeometricWavetableGenerator> generator)
        {
            this->generator = std::move (generator);
            this->generator->updateCallback = [this]() { this->updateTable(); };
            // updateTable();
        }

        virtual ~Wavetable() = default;

    private:
        int size;
        std::vector<Soundfile**> zones;
        std::shared_ptr<Soundfile> buffer;
        std::shared_ptr<Soundfile> nextBuffer;
        std::shared_ptr<GeometricWavetableGenerator> generator;
        wcas::ReleasePool releasePool;
    };

    class WavetableManager
    {
    public:
        Wavetable* getOrCreateWavetable (const String& id)
        {
            auto existing = wavetables.find (id.toStdString());
            if (existing == wavetables.end())
            {
                wavetables[id] = std::make_unique<Wavetable> (1024);
                return wavetables[id].get();
            }
            else
                return existing->second.get();
        }

        void updateZones()
        {
            for (auto& entry : wavetables)
                entry.second->updateZones();
        }

        void updateWavetables()
        {
            for (auto& entry : wavetables)
                entry.second->updateTable();
        }

        void clearZones()
        {
            for (auto& entry : wavetables)
                entry.second->clearZones();
        }

    private:
        std::map<String, std::unique_ptr<Wavetable>> wavetables;
    };

}
#endif // NYLON_BUFFERMANAGER_H
