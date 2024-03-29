/*
 * TRY -- Imitation of the Rust try!() macro, for use with std::expected.
 *
 * Copyright (c) 2022, 2024, Alex O'Brien <3541@3541.website>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0. If a copy of
 * the MPL was not distributed with this file, you can obtain one at http://mozilla.org/MPL/2.0/.
 */

#pragma once

#include <expected>

#include "sc/lib/fwd.hh"

import sc.lib.error;
import sc.lib.stream;

#define SC_TRY_IMPL(E, RET, ...)                                                                   \
    ({                                                                                             \
        auto&& _tmp = (E);                                                                         \
        if (!_tmp)                                                                                 \
            RET std::unexpected{                                                                   \
                ::sc::lib::with_context(SC_FWD(_tmp).error() __VA_OPT__(, ) __VA_ARGS__)};         \
        *SC_FWD(_tmp);                                                                             \
    })

#define SC_TRY(E, ...)        SC_TRY_IMPL(E, return, __VA_ARGS__)
#define SC_CO_TRY(E, ...)     SC_TRY_IMPL(E, co_return, __VA_ARGS__)
#define SC_CO_GEN_TRY(E, ...) SC_TRY_IMPL(E, co_yield, __VA_ARGS__)
