#ifndef EMULATOR_H
#define EMULATOR_H

#include <inttypes.h>

typedef struct Emulator {
    uint8_t* memory;
} Emulator;

Emulator makeEmulator(void);

void destroyEmulator(Emulator* emulator);

#endif // EMULATOR_H
