/*
 *  SharedObjectSource.h
 *  Nylon
 *
 *  Copyright (c) 2017 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    template <typename SharedObjectType>
    class SharedObjectSource
    {
    public:
        virtual ~SharedObjectSource<SharedObjectType>() = default;

        struct Listener
        {
            virtual ~Listener() = default;
            virtual void sharedObjectReceived (std::shared_ptr<SharedObjectType> obj, const String& id = "") {};
        };

        virtual void addListener (Listener* listener, const String& id = "")
        {
            namedListeners[id].push_back (listener);
            onListenerAdded (listener);
        }

        virtual void emitSharedObject (std::shared_ptr<SharedObjectType> obj)
        {
            releasePool.add (obj);
            for (auto& pair : namedListeners)
                for (auto& listener : pair.second)
                    listener->sharedObjectReceived (obj, pair.first);
        }

    protected:
        virtual void onListenerAdded (Listener* listener) {}

    protected:
        std::map<String, std::vector<Listener*>> namedListeners;
        ReleasePool releasePool;
    };
}
