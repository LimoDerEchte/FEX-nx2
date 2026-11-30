// SPDX-License-Identifier: MIT
#pragma once

#include "WaylandTransport.h"

#ifdef __cplusplus
extern "C" {
#endif

// The display thread owns the transport. Wait returns false on shutdown
// and must let the guest server execute before the next readiness check.
int fex_xcb_open_transport(const struct FexWaylandTransport* transport,
                           bool (*wait_for_guest)(void*), void* wait_data);
uint32_t fex_xcb_transport_ready(uint32_t events);

#ifdef __cplusplus
}
#endif
