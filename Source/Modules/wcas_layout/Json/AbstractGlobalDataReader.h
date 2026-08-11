/*
 *  AbstractGlobalDataReader.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    using Json = nlohmann::json;

    class AbstractGlobalDataReader
    {
    public:
        virtual ~AbstractGlobalDataReader() = default;
        virtual void read (const Json& globalProperty) = 0;
    };
}
