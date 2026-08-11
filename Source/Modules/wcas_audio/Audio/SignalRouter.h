/*
 *  SignalRouter.h
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef NYLON_ROUTER_H
#define NYLON_ROUTER_H

#include <map>
#include <vector>
#include <string>

template <typename Value>
class Signal
{
public:
    Signal (const String& id)
        : id (id)
    {
        source = nullptr;
        destinations = std::vector<Value*>();
    }

    void update()
    {
        if (source != nullptr)
        {
            for (auto dest : destinations)
                *dest = *source;
        }
    }

    void addDestination (Value* destination)
    {
        destinations.push_back (destination);
    }

    void setSource (Value* source)
    {
        this->source = source;
    }

private:
    const String id;
    std::vector<Value*> destinations;
    Value* source;
};

/***
 *
 */
class SignalRouter
{
public:
    void connectSource (const String& id, FAUSTFLOAT* zone)
    {
        auto signal = getOrCreateSignal (id);
        signal->setSource (zone);
    }

    void connectDestination (const String& id, FAUSTFLOAT* zone)
    {
        auto signal = getOrCreateSignal (id);
        signal->addDestination (zone);
    }

    void update()
    {
        for (auto& s : signals)
            s.second->update();
    }

    void clear()
    {
        signals.clear();
    }

private:
    Signal<FAUSTFLOAT>* getOrCreateSignal (const String& id)
    {
        auto existing = signals.find (id.toStdString());
        if (existing == signals.end())
        {
            signals[id] = std::make_unique<Signal<FAUSTFLOAT>> (id);
            return signals[id].get();
        }
        else
            return existing->second.get();
    }

    std::map<String, std::unique_ptr<Signal<FAUSTFLOAT>>> signals;
};

class DoneChecker
{
public:
    DoneChecker (SignalRouter* signals, std::vector<std::string> signalIds)
        : destinations (signalIds.size())
    {
        for (int i = 0; i < signalIds.size(); i++)
        {
            signals->connectDestination (signalIds[i], &destinations[i]);
        }
    }

    bool done()
    {
        bool done = true;
        for (auto d : destinations)
            done = done && (d >= 1);
        return done;
    }

    std::vector<FAUSTFLOAT> destinations;
};

class Receiver
{
public:
    Receiver (SignalRouter* signals, const std::string& id) : signal (0)
    {
        signals->connectDestination (id, &signal);
    }

    float value()
    {
        return signal;
    }

private:
    float signal;
};

#endif // NYLON_ROUTER_H
