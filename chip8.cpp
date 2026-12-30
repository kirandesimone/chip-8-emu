#include "chip8.h"

static void
chip8Init(Chip8& chip8)
{
    // TODO: need to init CHIP-8 with stuff still
    chip8.pc = PROGRAM_BASE;
    memcpy((void*)(chip8.memory + FONT_BASE), (void*)font, ARRAY_LEN(font));
    memset((void*)chip8.buffer, 0, CHIP8_BUFFER_WIDTH * CHIP8_BUFFER_HEIGHT);
}

static inline void
chip8DecreaseTimers(Chip8& chip8)
{
    chip8.delay_timer--;
    chip8.sound_timer--;
}

static void
chip8WriteToBuffer(Chip8& chip8, unsigned char vx, unsigned char vy, unsigned char n)
{
    unsigned char x = chip8.vregisters[vx] % CHIP8_BUFFER_WIDTH;
    unsigned char y = chip8.vregisters[vy] % CHIP8_BUFFER_HEIGHT;
    chip8.vregisters[VF] = 0;

    // the math aint mathin
    for (uint8_t row {}; row < n; ++row) {
        uint8_t sprite = chip8.memory[chip8.i + row];

        for (uint8_t col {}; col < SPRITE_LEN; ++col) {
            uint8_t pixel = sprite >> (7 - col) & 1;
            int pixel_index = CHIP8_BUFFER_WIDTH * y + x;

            if (pixel && chip8.buffer[pixel_index]) {
                chip8.buffer[pixel_index] = 0;
                chip8.vregisters[VF] = 1;
            }
            else {
                chip8.buffer[pixel_index] = 1;
            }

            x += 1;
            if (x >= CHIP8_BUFFER_WIDTH) break;
        }

        y += 1;
        if (y >= CHIP8_BUFFER_HEIGHT) break;
    }
}

static inline uint16_t
chip8FetchInstruction(Chip8& chip8)
{
    unsigned short instruction = chip8.memory[chip8.pc++] << INSTRUCTION_SHIFT;
    instruction |= chip8.memory[chip8.pc++];

    return instruction;
}

static void
chip8ExecInstruction(Chip8& chip8, unsigned short instruction)
{
    // should add constants for each shift number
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
        memset((void *)chip8.buffer, 0, sizeof(chip8.buffer));
    } break;
    case JMP:
    {
        chip8.pc = addr;
    } break;
    case SET_REG:
    {
        chip8.vregisters[reg1] = imm8;
    } break;
    case ADD:
    {
        chip8.vregisters[reg1] += imm8;
    } break;
    case SET_I:
    {
        chip8.i = addr;
    } break;
    case DRAW:
    {
        chip8WriteToBuffer(chip8, reg1, reg2, imm4);
    } break;
    default:
        break;
    }
}
