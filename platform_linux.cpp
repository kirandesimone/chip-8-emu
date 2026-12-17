#include <string.h>
#include <stdio.h>
#include <wayland-client.h>

#include "chip8.cpp"

static unsigned char g_running {1};

int
main(int argc, char* argv[])
{
    wl_display* display = wl_display_connect(NULL);
    if (!display) {
        fprintf(stderr, "Failed to connect to Wayland display.\n");
        return 1;
    }
    fprintf(stderr, "Connection established.\n");

    Chip8 chip {};
    chip8_init(chip);
    
    while (g_running) {
        // code

        for (int instruction_count {};
            instruction_count < target_instructions_per_frame;
            ++instruction_count)
        {
            unsigned short instruction = fetch_instruction(chip);
            decode_exec_instruction(chip, instruction);
        }

        //chip_8.delay_timer--;
        //chip_8.sound_timer--;

    }

    wl_display_disconnect(display);
    return 0;
}

