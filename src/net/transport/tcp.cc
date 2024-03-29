/*
 * TCP -- Simple TCP transport protocol.
 *
 * Copyright (c) 2024, Alex O'Brien <3541@3541.website>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0. If a copy of
 * the MPL was not distributed with this file, you can obtain one at http://mozilla.org/MPL/2.0/.
 */

module;

#include <coroutine>
#include <expected>

#include "sc/lib/try.hh"

module sc.net.transport.tcp;

import sc.co.generator;
import sc.io.interface;

namespace sc::net {

Tcp::Tcp(io::Socket socket) noexcept : m_socket{std::move(socket)} {}

co::Generator<std::expected<Tcp::Socket, Tcp::Error>> Tcp::accept(io::Interface& io) noexcept {
    auto l = io.accept(m_socket);

    while (true) {
        co_yield Socket{SC_CO_GEN_TRY(co_await l)};
    }
}

} // namespace sc::net
