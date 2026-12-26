#include "waysmith_client.cpp"
#include "chip8.cpp"

#include <cstring>
#include <cstdio>
#include <ctime>
#include <cstdint>

static unsigned char g_running = 1;

/*
void
read_file(const char* filename, char* buffer)
{

}
*/

inline uint64_t
timespec_to_msec(const timespec* tc)
{
    return tc->tv_sec * 1000;
}

int
main()
{
    [[maybe_unused]] int wayland_sock_fd = openWaylandSocket();

    Chip8 chip_8 {};
    chip8Init(chip_8);

    timespec time_start {};
    timespec time_end {};

    while (g_running) {
        clock_gettime(CLOCK_MONOTONIC, &time_start);

        for (int instruction_count {};
            instruction_count < target_instructions_per_frame;
            ++instruction_count)
        {
            unsigned short instruction = fetchInstruction(chip_8);
            decodeExecInstruction(chip_8, instruction);
        }

        //chip_8.delay_timer--;
        //chip_8.sound_timer--;

        clock_gettime(CLOCK_MONOTONIC, &time_end);

        float elapsed_time = (float)(timespec_to_msec(&time_start) - timespec_to_msec(&time_end));
        for (; elapsed_time < target_seconds_per_frame;) {
            clock_gettime(CLOCK_MONOTONIC, &time_end);
            elapsed_time = (float)(timespec_to_msec(&time_start) - timespec_to_msec(&time_end));
        }

    }

    return 0;
}

