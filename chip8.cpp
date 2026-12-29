#include "chip8.h"

static void
chip8Init(Chip8& chip_8)
{
    // TODO: need to init CHIP-8 with stuff still
    chip_8.pc = PROGRAM_BASE;

    memcpy((void*)(chip_8.memory + FONT_BASE), (void*)font, ARRAY_LEN(font));
}

static inline void
chip8DecreaseTimers(Chip8& chip_8)
{
    chip_8.delay_timer--;
    chip_8.sound_timer--;
}

static void
chip8WriteToBuffer(Chip8& chip_8, unsigned char vx, unsigned char vy, unsigned char n)
{
    unsigned char x = chip_8.vregisters[vx] % CHIP8_BUFFER_WIDTH;
    unsigned char y = chip_8.vregisters[vy] % CHIP8_BUFFER_HEIGHT;
    chip_8.vregisters[VF] = 0;

    // the math aint mathin
    for (unsigned char row {}; row < n; ++row) {
        unsigned char sprite_row_data = chip_8.memory[chip_8.i + row];

        for (uint8_t col {}; col < SPRITE_LEN; ++col) {
            uint8_t pixel = sprite_row_data >> (7 - col) & 1;
            int buffer_pixel_position = (y * row) + (x * col);

            if (pixel && chip_8.buffer[buffer_pixel_position]) {
                chip_8.buffer[buffer_pixel_position] = 0;
                chip_8.vregisters[VF] = 1;
            }
            else {
                chip_8.buffer[buffer_pixel_position] = 1;
            }

            x += 1;
            if (x >= CHIP8_BUFFER_WIDTH) break;
        }

        y += 1;
        if (y >= CHIP8_BUFFER_HEIGHT) break;
    }
}

static inline uint16_t
chip8FetchInstruction(Chip8& chip_8)
{
    unsigned short instruction = chip_8.memory[chip_8.pc++] << INSTRUCTION_SHIFT;
    instruction |= chip_8.memory[chip_8.pc++];

    return instruction;
}

static void
chip8ExecInstruction(Chip8& chip_8, unsigned short instruction)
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
        memset((void *)chip_8.buffer, 0, sizeof(chip_8.buffer));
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
    {
        chip8WriteToBuffer(chip_8, reg1, reg2, imm4);
    } break;
    default:
        break;
    }
}
