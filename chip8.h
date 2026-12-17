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

#include <memory.h>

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
    unsigned long long perf_freq;
    unsigned long long perf_clock;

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

static inline unsigned short fetch_instruction(Chip8 &chip_8);

static void draw_graphics(Chip8& chip_8, unsigned char vx, unsigned char vy, unsigned char n);
static void decode_exec_instruction(Chip8& chip_8, unsigned short instruction);
static void chip8_init(Chip8& chip8);





