#include "internal/app.h"

#include <karna/window.h>
#include <karna/math.h>
#include <karna/types.h>

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>

#include <stdlib.h>
#include <stb_ds.h>

struct KnWindow {
    SDL_Window *raw;
    KnSize size;
};

KnWindow *kn_window_create(KnApp *app, const char *title, u32 width, u32 height) {
    KnWindow *window = malloc(sizeof *window);
    if (!window) return NULL;

    SDL_Window *raw = SDL_CreateWindow(title, (i32)width, (i32)height, SDL_WINDOW_RESIZABLE);
    if (!raw) {
        SDL_Log("failed to create window: %s", SDL_GetError());
        free(window);
        return NULL;
    }

    SDL_WindowID id = SDL_GetWindowID(raw);

    if (!SDL_ClaimWindowForGPUDevice(app->device, raw)) {
        SDL_Log("failed to claim window for gpu: %s", SDL_GetError());
        SDL_DestroyWindow(raw);
        free(window);
        return NULL;
    }

    *window = (KnWindow){.raw = raw, .size = kn_size(width, height)};
    hmput(app->windows, id, window);

    return window;
}

void kn_window_destroy(KnApp *app, KnWindow *window) {
    SDL_WindowID id = SDL_GetWindowID(window->raw);

    (void)hmdel(app->windows, id);

    SDL_ReleaseWindowFromGPUDevice(app->device, window->raw);
    SDL_DestroyWindow(window->raw);

    free(window);
}
