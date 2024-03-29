/*
 * SHORT CIRCUIT — High-performance static web server.
 *
 * Copyright (c) 2024, Alex O'Brien <3541@3541.website>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0. If a copy of
 * the MPL was not distributed with this file, you can obtain one at http://mozilla.org/MPL/2.0/.
 */

import sc.io.interface;
import sc.net.proto.echo;
import sc.net.server;
import sc.net.transport.tcp;

using namespace sc;

int main() {
    net::Server server;
    auto& io = io::Interface::the();

    server.listen<net::Echo>(net::Tcp::make(io));
    io.run(server.run(io));
}
