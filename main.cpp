
/*************************************
 * 0xFFF  ______________
 *       |              |
 *       |    STACK     | Grows down
 * 0xFE0 |              |
 *        -------------
 *       |              |
 *       |
 *       |    PROGRAM
 *       |
 * 0x200 |              |
 *        -------------
 * 0x09F |              |
 *       |     FONT
 * 0x050 |              |
 *        -------------
 * 0x000 |_____________ |
 ************************************/

// Windows Headers
#include <memory.h>
#include <Windows.h>

#define KIBIBYTES(a) ((a) * 1024)
#define ASSERT(expr) (expr) ? 0 : *(int *)0 = 0;
#define ARRAY_LEN(a) sizeof((a)) / sizeof((a)[0])

#define MEMORY_SIZE KIBIBYTES(4)
#define STACK_BASE 0xFFF
#define STACK_END 0xFE0
#define PROGRAM_BASE 0x200 // byte 512
#define FONT_BASE 0x50
#define FONT_END 0x9F

#define INSTRUCTION_SHIFT 8
#define CLS_RET 0x00
#define JMP 0x01
#define SET_REG 0x06
#define ADD 0x07
#define SET_I 0x0A
#define DRAW 0x0D

static unsigned char g_running {1};

constexpr unsigned char font[] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

constexpr float target_seconds_per_frame = 1 / 60.0f;
constexpr int instructions_per_second {700};
constexpr int target_instructions_per_frame {instructions_per_second / 60}; // game speed
constexpr int graphics_buffer_height {64};
constexpr int graphics_buffer_width {32};

struct Chip8 {
    unsigned char memory[MEMORY_SIZE];

    unsigned char delay_timer; // time register 1
    unsigned char sound_timer; // time register 2

    unsigned short i;  // index register
    unsigned short pc; // program counter
    unsigned short sp; // stack pointer

    unsigned char keypad[16];
    unsigned char graphics[graphics_buffer_height * graphics_buffer_width];

    // General Purpose Registers
    unsigned char vregisters[16];
};

static void
read_rom(Chip8* chip_8, const char* rom_filename)
{
    HANDLE rom_handle = CreateFile(rom_filename, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    unsigned long err = GetLastError();

    LARGE_INTEGER file_size {};
    GetFileSizeEx(rom_handle, &file_size);

    unsigned long bytes_read {};
    ReadFile(rom_handle, (void *)(chip_8->memory + PROGRAM_BASE),
        (unsigned long)file_size.QuadPart, &bytes_read, NULL);
}

static void
draw_graphics(Chip8& chip_8, unsigned char vx, unsigned char vy, unsigned char n)
{
    unsigned char x = chip_8.vregisters[vx] % graphics_buffer_width;
    unsigned char y = chip_8.vregisters[vy] % graphics_buffer_height;
    chip_8.vregisters[15] = 0; // set VF to 0

    for (unsigned char row {}; row < n; ++row) {
        unsigned char sprite = chip_8.memory[chip_8.i];
        for (; sprite; sprite >>= 1) {
        }
    }
}

static inline unsigned short
fetch_instruction(Chip8 &chip_8)
{
    unsigned short instruction = (chip_8.memory[chip_8.pc++] << INSTRUCTION_SHIFT)
        | chip_8.memory[chip_8.pc++];

    return instruction;
}

static void
decode_exec_instruction(Chip8 &chip_8, unsigned short instruction)
{
    unsigned short op = (instruction >> 12) & 0xF;
    unsigned char reg1 = (instruction >> 8) & 0xF;
    unsigned char reg2 = (instruction >> 4) & 0xF;
    unsigned char imm4 = instruction & 0xF;
    unsigned char imm8 = instruction & 0xFF;
    unsigned short addr = instruction & 0xFFF;

    switch (op)
    {
    case CLS_RET:
    {
        memset((void *)chip_8.graphics, 0, sizeof(chip_8.graphics));
    } break;
    case JMP:
    {
        chip_8.pc = addr;
    } break;
    case SET_REG:
    {
        chip_8.vregisters[reg1] = imm8;
    } break;
    case ADD:
    {
        chip_8.vregisters[reg1] += imm8;
    } break;
    case SET_I:
    {
        chip_8.i = addr;
    } break;
    case DRAW:
        draw_graphics(chip_8, reg1, reg2, imm4);
        break;
    default:
        break;
    }
}

int main()
{
    LARGE_INTEGER perf_freq;
    QueryPerformanceFrequency(&perf_freq);

    // TODO: need to init CHIP-8 with stuff still
    Chip8 chip_8 {
        .pc = PROGRAM_BASE,
    };
    memcpy((void*)(chip_8.memory + FONT_BASE), (void*)font, ARRAY_LEN(font));
    read_rom(&chip_8, "..\\IBM Logo.ch8");

    while (g_running) {
        LARGE_INTEGER last_counts;
        QueryPerformanceCounter(&last_counts);

        // code

        for (int instruction_count {};
            instruction_count < target_instructions_per_frame;
            ++instruction_count)
        {
            unsigned short instruction = fetch_instruction(chip_8);
            decode_exec_instruction(chip_8, instruction);
        }

        //chip_8.delay_timer--;
        //chip_8.sound_timer--;

        LARGE_INTEGER end_counts;
        QueryPerformanceCounter(&end_counts);

        long long elapsed_counts = end_counts.QuadPart - last_counts.QuadPart;
        float elapsed_seconds = ((float)elapsed_counts) / perf_freq.QuadPart;

        while (elapsed_seconds < target_seconds_per_frame) {
            QueryPerformanceCounter(&end_counts);
            elapsed_counts = end_counts.QuadPart - last_counts.QuadPart;
            elapsed_seconds = ((float)elapsed_counts) / perf_freq.QuadPart;
        }
    }

    return 0;
}
