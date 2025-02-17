#include "emulator.h"

#include <SDL.h>

typedef struct Rect {
    int width;
    int height;
} Rect;

static char const appName[] = "Chipoctle";

static Rect const windowSize = {.width = 640, .height = 480};

int main(int argc, char** argv) {
    Emulator emulator = makeEmulator();
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window * screen = SDL_CreateWindow(appName,
                                           SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                           windowSize.width, windowSize.height,
                                           0);

    for (;/*ever*/;) {
        SDL_Event event;
        SDL_WaitEvent(&event);
        switch (event.type) {
        case SDL_QUIT: goto exit;
        }
    }

    exit:
    SDL_Quit();
    destroyEmulator(&emulator);
    return 0;
}
