#include "emulator.h"

#include <SDL.h>
#include <assert.h>

typedef struct Rect {
    int width;
    int height;
} Rect;

static char const appName[] = "Chipoctle";

static size_t const scale = 10;

static Rect const windowSize = {
    .width = displayWidth * scale,
    .height = displayHeight * scale
};

int main(int argc, char** argv) {
    assert(argc >= 2);
    FILE* const rom = fopen(argv[1], "rb");
    Emulator emulator = makeEmulator(rom);
    fclose(rom);

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window * window = SDL_CreateWindow(appName,
                                           SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                           windowSize.width, windowSize.height,
                                           0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
    SDL_Texture* texture = SDL_CreateTexture(renderer,
                                             SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC,
                                             windowSize.width, windowSize.height);
    Uint32* pixels = (Uint32*)malloc(windowSize.width * windowSize.height * sizeof(Uint32));
    assert(pixels);

    for (;/*ever*/;) {
        step(&emulator);

        for (size_t y = 0; y < windowSize.height; ++y) {
            for (size_t x = 0; x < windowSize.width; ++x) {
                bool const on = emulator.display[y / scale * displayWidth + x / scale];
                pixels[y * windowSize.width + x] = on ? foregroundColor : backgroundColor;
            }
        }
        SDL_UpdateTexture(texture, NULL, pixels, windowSize.width * sizeof(Uint32));

        SDL_Event event;
        SDL_PollEvent(&event);
        switch (event.type) {
        case SDL_QUIT: goto exit;
        }

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

exit:
    free(pixels);
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    destroyEmulator(&emulator);

    return 0;
}
