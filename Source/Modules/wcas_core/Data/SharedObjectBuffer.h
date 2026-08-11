/*
 *  SharedObjectBuffer.h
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
    class SharedObjectBuffer : public SharedObjectSource<SharedObjectType>::Listener,
                               public ChangeBroadcaster
    {
    public:
        void sharedObjectReceived (std::shared_ptr<SharedObjectType> obj, String id) override
        {
            std::atomic_store (&data, obj);
        }

        SharedObjectType* get()
        {
            return data.get();
        }

        inline bool ready()
        {
            return data.get() != nullptr;
        }

    private:
        std::shared_ptr<SharedObjectType> data;
    };

}
