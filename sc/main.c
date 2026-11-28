/*
 * SHORT CIRCUIT: MAIN — Entry point.
 *
 * Copyright (c) 2026, Alex O'Brien <3541@3541.website>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0. If a copy of
 * the MPL was not distributed with this file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#include <stdlib.h>

#include <a3/log.h>

int main(void) {
    a3_log_init(stderr, A3_LOG_INFO);

    return EXIT_SUCCESS;
}
