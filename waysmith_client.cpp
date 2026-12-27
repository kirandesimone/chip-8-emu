#include "waysmith_client.h"

static uint32_t g_current_new_object_id = 1;

// first heap alloc here. should do alloc all mem for program somewhere else
// so we don't have to realloc all the time when writing the the message buf
static unsigned char*
composeWaylandMessage(uint32_t object_id, uint16_t opcode)
{
    WaylandMessageHeader* hdr = (WaylandMessageHeader*)malloc(sizeof(WaylandMessageHeader)); 
    hdr->id = object_id;
    hdr->opcode = opcode;
    hdr->total_size = sizeof(WaylandMessageHeader);

    return (unsigned char*)(hdr + 1);
}

static void
freeWaylandMessage(unsigned char* buf)
{

}

static unsigned char *
writeToWaylandMessageBuf(unsigned char* buf, const char* msg, uint16_t msg_len)
{
    WaylandMessageHeader* hdr = (WaylandMessageHeader*)buf - 1; 
    size_t aligned_msg_len = alignup_4(msg_len);
    hdr = (WaylandMessageHeader*)realloc(hdr, hdr->total_size + aligned_msg_len);
    memcpy(hdr + msg_len, msg, aligned_msg_len);
    hdr->total_size += aligned_msg_len;
    
    return (unsigned char*)(hdr + 1);
}

// Returns socket fd
static int
openWaylandSocket()
{
    size_t socket_path_len {};

    char* xdg_runtime_dir = getenv("XDG_RUNTIME_DIR");
    if (xdg_runtime_dir == NULL) {
        return -1;
    }

    size_t xdg_runtime_dir_len = strlen(xdg_runtime_dir);
    struct sockaddr_un unix_addr;
    unix_addr.sun_family = AF_UNIX;
    memcpy(unix_addr.sun_path, xdg_runtime_dir, xdg_runtime_dir_len);
    
    socket_path_len += xdg_runtime_dir_len;

    unix_addr.sun_path[socket_path_len++] = '/';

    char* wayland_display = getenv("WAYLAND_DISPLAY");
    size_t wayland_display_len = strlen(wayland_display);

    if (wayland_display == NULL) {
        const char* wayland_display_default = "wayland-0";
        wayland_display_len = strlen(wayland_display_default);
        memcpy(unix_addr.sun_path + socket_path_len, wayland_display_default, wayland_display_len);
    } 
    else {
        memcpy(unix_addr.sun_path + socket_path_len, wayland_display, wayland_display_len);
    }

    int sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        return -1;
    }

    if (-1 == connect(sock_fd, (struct sockaddr *)&unix_addr, sizeof(unix_addr))) {
        return -1;
    } 

    return sock_fd;
}

static uint32_t
getWaylandRegistry(int fd)
{
    unsigned char* buf = composeWaylandMessage(wayland_display_object_id, wayland_wl_display_get_registry_opcode);


}
