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
#include <cstdint>

#include "common.h"

#define MEMORY_SIZE KIBIBYTES(4)
#define STACK_BASE 0xFFF
#define STACK_END 0xFE0
#define PROGRAM_BASE 0x200 // byte 512
#define FONT_BASE 0x50
#define FONT_END 0x9F
#define SPRITE_LEN 8 // a sprite is 8bits long

// REGISTERS
#define VF 15

#define INSTRUCTION_SHIFT 8
#define CLS_RET 0x0
#define JMP 0x1
#define SET_REG 0x6
#define SET_I 0xA
#define ADD 0x7
#define DRAW 0xD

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

constexpr float TARGET_SECONDS_PER_FRAME = 1 / 60.0f;
constexpr int INSTRUCTIONS_PER_SECOND {700};
constexpr int TARGET_INSTRUCTIONS_PER_FRAME {INSTRUCTIONS_PER_SECOND / 60}; // game speed
constexpr int CHIP8_BUFFER_HEIGHT {64};
constexpr int CHIP8_BUFFER_WIDTH {32};
constexpr int CHIP8_BUFFER_SIZE {CHIP8_BUFFER_WIDTH * CHIP8_BUFFER_HEIGHT};

struct Chip8 {
    unsigned char memory[MEMORY_SIZE];

    unsigned char delay_timer; // time register 1
    unsigned char sound_timer; // time register 2

    unsigned short i;  // index register
    unsigned short pc; // program counter
    unsigned short sp; // stack pointer

    unsigned char keypad[16];
    unsigned char buffer[CHIP8_BUFFER_SIZE];

    // General Purpose Registers
    unsigned char vregisters[16];
};

static inline uint16_t chip8FetchInstruction(Chip8 &chip_8);
static inline void chip8DecreaseTimers(Chip8& chip_8);

static void chip8WriteToBuffer(Chip8& chip_8, unsigned char vx, unsigned char vy, unsigned char n);
static void chip8ExecInstruction(Chip8& chip_8, unsigned short instruction);
static void chip8Init(Chip8& chip_8);
