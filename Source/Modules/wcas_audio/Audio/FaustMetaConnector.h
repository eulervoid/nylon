/*
 *  FaustMetaConnector.h
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

struct FaustMetaConnector : faust::Meta
{
    // do nothing, who needs metadata..
    void declare (const char* key, const char* value) override {}
};
