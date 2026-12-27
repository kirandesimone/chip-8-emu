#ifndef WAYLAND_CLIENT_H
#define WAYLAND_CLIENT_H

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <sys/un.h>
#include <sys/socket.h>

// Wayland protocol event opcodes
static constexpr uint16_t wayland_wl_registry_event_global     {0};
static constexpr uint16_t wayland_shm_pool_event_format        {0};
static constexpr uint16_t wayland_wl_buffer_event_release      {0};
static constexpr uint16_t wayland_xdg_wm_base_event_ping       {0};
static constexpr uint16_t wayland_xdg_toplevel_event_configure {0};
static constexpr uint16_t wayland_xdg_toplevel_event_close     {1};
static constexpr uint16_t wayland_xdg_surface_event_configure  {0};

// Wayland protocol request opcodes
static constexpr uint16_t wayland_wl_display_get_registry_opcode = 1;
static constexpr uint16_t wayland_wl_registry_bind_opcode = 0;
static constexpr uint16_t wayland_wl_compositor_create_surface_opcode = 0;
static constexpr uint16_t wayland_xdg_wm_base_pong_opcode = 3;
static constexpr uint16_t wayland_xdg_surface_ack_configure_opcode = 4;
static constexpr uint16_t wayland_wl_shm_create_pool_opcode = 0;
static constexpr uint16_t wayland_xdg_wm_base_get_xdg_surface_opcode = 2;
static constexpr uint16_t wayland_wl_shm_pool_create_buffer_opcode = 0;
static constexpr uint16_t wayland_wl_surface_attach_opcode = 1;
static constexpr uint16_t wayland_xdg_surface_get_toplevel_opcode = 1;
static constexpr uint16_t wayland_wl_surface_commit_opcode = 6;
static constexpr uint16_t wayland_wl_display_error_event = 0;

// Wayland protocol helpers
static constexpr uint32_t wayland_format_xrgb8888   = 1;
static constexpr uint32_t wayland_header_size_bytes = 8;
static constexpr uint32_t color_channels            = 4;

static constexpr uint32_t wayland_display_object_id = 1;

// option 1 is fixed sized structs == doesn't work well with all messages
// option 2 is byte buffer == good message agnostic
struct WaylandMessageHeader {
    uint32_t id {};
    uint16_t opcode {};
    uint16_t total_size {};
};

static unsigned char* composeWaylandMessage(uint32_t object_id, uint16_t opcode);
static unsigned char* writeToWaylandMessageBuf(unsigned char* buf, const char* msg, uint16_t msg_len);
static void freeWaylandMessage(unsigned char* buf, size_t buf_len);

static int openWaylandSocket();
static uint32_t getWaylandRegistry(int fd);

// multiple of 4 bytes??
static inline size_t 
alignup_4(size_t n) { return (n + 3) & -4;}

#endif // WAYLAND_CLIENT_H
