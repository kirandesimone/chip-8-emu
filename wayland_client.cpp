#include "wayland-client.h"

static int
wayland_display_connect()
{
    char* xdg_runtime_dir = getenv("XDG_RUNTIME_DIR"); 
    if (xdg_runtime_dir == NULL) {
        return -1;
    }
    
    size_t xdg_runtime_dir_len = strlen(xdg_runtime_dir);
    struct sockaddr_un unix_addr = {.sun_family = AF_UNIX};

    memcpy(unix_addr.sun_path, xdg_runtime_dir, xdg_runtime_dir_len);

    char* wayland_display = getenv("WAYLAND_DISPLAY");
    size_t wayland_display_len = strlen(wayland_display);

    if (wayland_display == NULL) {
        const char* wayland_display_default = "wayland-0";
        wayland_display_len = strlen(wayland_display_default);
        memcpy(unix_addr.sun_path + xdg_runtime_dir_len, wayland_display_default, wayland_display_len);
    }



}
