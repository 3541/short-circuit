/*
 * SERVER
 *
 * Copyright (c) 2024, Alex O'Brien <3541@3541.website>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0. If a copy of
 * the MPL was not distributed with this file, you can obtain one at http://mozilla.org/MPL/2.0/.
 */

module;

#include <coroutine>
#include <expected>
#include <vector>

module sc.net.server;

import sc.co.future;
import sc.io.interface;
import sc.lib.error;
import sc.lib.nonnull;

namespace sc::net {

co::Future<> Server::run(io::Interface& io) {
    std::vector<co::Future<std::expected<void, lib::Box<lib::Error>>>> futures;
    futures.reserve(m_listeners.size());

    for (auto& listener : m_listeners)
        futures.push_back(std::move(*listener)(io));

    for (auto& future : futures)
        co_await std::move(future);
}

} // namespace sc::net
