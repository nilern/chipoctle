#ifndef EMULATOR_H
#define EMULATOR_H

#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>

static size_t const displayWidth = 64;
static size_t const displayHeight = 48;

static uint32_t const backgroundColor = 0;
static uint32_t const foregroundColor = 0xffffffff;

typedef struct Emulator {
    uint8_t v[16];
    uint16_t i;
    uint8_t* memory;
    bool* display;
} Emulator;

Emulator makeEmulator(void);

void destroyEmulator(Emulator* emulator);

#endif // EMULATOR_H
