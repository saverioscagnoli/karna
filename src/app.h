#pragma once

#include "window.h" // IWYU pragma: keep
#include "time/clock.h"

#include <karna/app.h>
#include <karna/types.h>

#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>

#include <stb_ds.h>

typedef struct {
    SDL_WindowID key;
    KaWindow *value;
} KaWindowEntry;

struct KaApp {
    bool should_quit;
    SDL_GPUDevice *device;
    KaWindowEntry *windows;
    KaClock clock;
};

void ka_app_window_create(KaApp *app, const char *title, u32 width, u32 height);
void ka_app_window_destroy(KaApp *app, SDL_WindowID id);
