/* SPDX-License-Identifier: MIT */

#include <zmk/ble.h>
#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>

static int reconnect_on_key(const zmk_event_t *eh) {
    const struct zmk_position_state_changed *ev = as_zmk_position_state_changed(eh);
    if (ev && ev->state) {
        zmk_ble_request_reconnect();
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(ble_reconnect, reconnect_on_key);
ZMK_SUBSCRIPTION(ble_reconnect, zmk_position_state_changed);
