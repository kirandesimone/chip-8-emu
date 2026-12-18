
#include "chip8.cpp"

#include <cstring>
#include <cstdio>
#include <ctime>
#include <cstdint>
#include <wayland-client.h>

static unsigned char g_running {1};

void
linux_read_file(const char* filename, char* buffer)
{

}

inline uint64_t
linux_timespec_to_msec(const timespec* tc)
{
    return tc->tv_sec * 1000;
}


int
main()
{
    wl_display* display = wl_display_connect(NULL);
    if (!display) {
        fprintf(stderr, "Failed to connect to Wayland display.\n");
        return 1;
    }
    fprintf(stderr, "Connection established.\n");

    Chip8 chip {};
    chip8_init(chip);

    timespec time_start {};
    timespec time_end {};

    while (g_running) {
        clock_gettime(CLOCK_MONOTONIC, &time_start);

        for (int instruction_count {};
            instruction_count < target_instructions_per_frame;
            ++instruction_count)
        {
            unsigned short instruction = fetch_instruction(chip);
            decode_exec_instruction(chip, instruction);
        }

        //chip_8.delay_timer--;
        //chip_8.sound_timer--;

        clock_gettime(CLOCK_MONOTONIC, &time_end);

        float elapsed_time = (float)(linux_timespec_to_msec(&time_start) - linux_timespec_to_msec(&time_end));
        for (; elapsed_time < target_seconds_per_frame;) {
            clock_gettime(CLOCK_MONOTONIC, &time_end);
            elapsed_time = (float)(linux_timespec_to_msec(&time_start) - linux_timespec_to_msec(&time_end));
        }

    }

    wl_display_disconnect(display);
    return 0;
}

