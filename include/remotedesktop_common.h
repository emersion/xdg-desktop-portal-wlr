#ifndef REMOTEDESKTOP_COMMON_H
#define REMOTEDESKTOP_COMMON_H

#include <stdbool.h>
#include <wayland-client-protocol.h>

#include "wlr-virtual-pointer-unstable-v1-client-protocol.h"

#define XDP_REMOTE_PROTO_VER 1

struct xdpw_remotedesktop_context {
	uint32_t available_device_types;

	// xdpw
	struct xdpw_state *state;

	// wlroots
	struct wl_registry *registry;
	struct zwlr_virtual_pointer_manager_v1 *virtual_pointer_manager;

	// sessions
	struct wl_list remotedesktop_instances;
};

struct xdpw_remotedesktop_session_data {
	struct zwlr_virtual_pointer_v1 *virtual_pointer;
	uint32_t devices;
	uint32_t pressed_buttons;
};

enum device_types {
	KEYBOARD = 1,
	POINTER = 2,
	TOUCHSCREEN = 4,
};

uint32_t get_time_ms();

#endif
