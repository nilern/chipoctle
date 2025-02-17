#include "emulator.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

static size_t const memorySize = 4096; // 4 kiB

static uint8_t const font[] = {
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

static size_t const fontOffset = 80;

static size_t const romStart = 0x200;

static size_t const spriteWidth = 8;

Emulator makeEmulator(FILE* rom) {
    uint8_t* const memory = (uint8_t*)malloc(memorySize);
    assert(memory);

    memcpy(memory + fontOffset, font, sizeof font / sizeof *font);

    for (int c, i = 0; (c = fgetc(rom)) != EOF; ++i) {
        memory[romStart + i] = c;
    }

    bool* const display = (bool*)malloc(displayWidth * displayHeight * sizeof(bool));
    memset(display, false, displayWidth * displayHeight);

    return (Emulator){.pc = romStart, .memory = memory, .display = display};
}

void destroyEmulator(Emulator* emulator) {
    free(emulator->memory);
    free(emulator->display);
}

void step(Emulator *emulator) {
    if (emulator->pc >= memorySize) { return; }

    uint16_t instruction = emulator->memory[emulator->pc++] << 8 | emulator->memory[emulator->pc++];

    switch (instruction & 0xF000) {
    case 0x0000:
        switch (instruction) {
        case 0x00E0: // CLS
            memset(emulator->display, false, displayWidth * displayHeight);
            break;

        case 0x00EE: // RET
            emulator->pc = emulator->stack[--emulator->sp];
            break;

        default: {}
        }
        break;

    case 0x1000: // JMP
        emulator->pc = instruction & 0x0FFF;
        break;

    case 0x2000: // CALL
        emulator->stack[emulator->sp++] = emulator->pc;
        emulator->pc = instruction & 0xFFF;
        break;

    case 0x3000: // SE (const)
        if (emulator->memory[emulator->v[(instruction >> 8) & 0xF]] == (instruction & 0xF)) {
            emulator->pc += 2;
        }
        break;

    case 0x4000: // SNE (const)
        if (emulator->memory[emulator->v[(instruction >> 8) & 0xF]] != (instruction & 0xF)) {
            emulator->pc += 2;
        }
        break;

    case 0x5000: // SE
        if (emulator->memory[emulator->v[(instruction >> 8) & 0xF]]
                == emulator->memory[emulator->v[(instruction >> 4) & 0xF]]) {
            emulator->pc += 2;
        }
        break;

    case 0x6000: // LD (const)
        emulator->v[(instruction >> 8) & 0xF] = instruction & 0xFF;
        break;

    case 0x7000: // ADD (const)
        emulator->v[(instruction >> 8) & 0xF] += instruction & 0xFF;
        break;

    case 0x8000:
        switch (instruction & 0xF) {
        case 0: // LD
            emulator->v[(instruction >> 8) & 0xF] = emulator->v[(instruction >> 4) & 0xF];
            break;

        case 1: // OR
            emulator->v[(instruction >> 8) & 0xF] |= emulator->v[(instruction >> 4) & 0xF];
            break;

        case 2: // AND
            emulator->v[(instruction >> 8) & 0xF] &= emulator->v[(instruction >> 4) & 0xF];
            break;

        case 3: // XOR
            emulator->v[(instruction >> 8) & 0xF] &= emulator->v[(instruction >> 4) & 0xF];
            break;

        case 4: { // ADD
            uint16_t const sum =
                    (uint16_t)emulator->v[(instruction >> 8) & 0xF] + (uint16_t)emulator->v[(instruction >> 4) & 0xF];
            emulator->v[(instruction >> 8) & 0xF] = sum;
            emulator->v[0xF] = sum > 0xFF;

            break;
        }

        case 5: { // SUB
            uint8_t const a = (uint16_t)emulator->v[(instruction >> 8) & 0xF];
            uint8_t const b = (uint16_t)emulator->v[(instruction >> 4) & 0xF];
            uint8_t const difference = a - b;
            emulator->v[(instruction >> 8) & 0xF] = difference & 0xFF;
            emulator->v[0xF] = a > b;

            break;
        }

        case 6: { // SHR
            uint8_t const a = emulator->v[(instruction >> 8) & 0xF];
            emulator->v[(instruction >> 8) & 0xF] = a >> 1;
            emulator->v[0xF] = a & 0x1;

            break;
        }

        case 7: { // SUB
            uint8_t const a = (uint16_t)emulator->v[(instruction >> 8) & 0xF];
            uint8_t const b = (uint16_t)emulator->v[(instruction >> 4) & 0xF];
            uint8_t const difference = b - a;
            emulator->v[(instruction >> 8) & 0xF] = difference & 0xFF;
            emulator->v[0xF] = b > a;

            break;
        }

        case 0xE: { // SHL
            uint8_t const a = emulator->v[(instruction >> 8) & 0xF];
            emulator->v[(instruction >> 8) & 0xF] = a << 1;
            emulator->v[0xF] = a >> 7;

            break;
        }

        default: assert(!"invalid instruction");
        }

        break;

    case 0x9000: // SNE
        if (emulator->memory[emulator->v[(instruction >> 8) & 0xF]]
                != emulator->memory[emulator->v[(instruction >> 4) & 0xF]]) {
            emulator->pc += 2;
        }
        break;

    case 0xD000: { // DRW
        uint8_t const x = emulator->v[(instruction >> 8) & 0xF];
        uint8_t const y = emulator->v[(instruction >> 4) & 0xF];
        uint8_t const height = instruction & 0xF;

        emulator->v[0xF] = 0;
        for (size_t spriteY = 0; spriteY < height; ++spriteY) {
            uint8_t const line = emulator->memory[emulator->i + spriteY];

            for (size_t spriteX = 0; spriteX < spriteWidth; ++spriteX) {
                bool const wasOn = emulator->display[(spriteWidth * 8) * (y + spriteY) + (x + spriteX)];
                bool const on = (line & (0x80 >> spriteX)) != 0;

                emulator->display[(spriteWidth * 8) * (y + spriteY) + (x + spriteX)] = wasOn ^ on;
                emulator->v[0xf] = wasOn && !on;
            }
        }

        break;
    }

    case 0xF000:
        switch (instruction & 0xFF)  {
        case 0x1E: { // ADD I
            emulator->i += emulator->v[(instruction >> 8) & 0xF];
            break;
        }

        case 0x33: {// LD B
            uint8_t v = emulator->v[(instruction >> 8) & 0xF];
            emulator->memory[emulator->i + 2] = v % 10;
            v /= 10;
            emulator->memory[emulator->i + 1] = v % 10;
            v /= 10;
            emulator->memory[emulator->i + 1] = v % 10;

            break;
        }

        case 0x55: // LD
            memcpy(&emulator->memory[emulator->i], emulator->v, ((instruction >> 8) & 0xF) + 1);
            break;

        case 0x65: // LD
            memcpy(emulator->v, &emulator->memory[emulator->i], ((instruction >> 8) & 0xF) + 1);
            break;

        default: assert(!"invalid instruction");
        }
        break;

    case 0xA000: // LD I (const)
        emulator->i = instruction & 0xFFF;
        break;

    default: assert(!"TODO");
    }
}
