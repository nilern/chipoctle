#include "emulator.h"

#include <stdlib.h>
#include <assert.h>

static size_t const memorySize = 4096; // 4 kiB

Emulator makeEmulator() {
    uint8_t* const memory = (uint8_t*)malloc(memorySize);
    assert(memory);
    return (Emulator){.memory = memory};
}

void destroyEmulator(Emulator* emulator) {
    free(emulator->memory);
}
