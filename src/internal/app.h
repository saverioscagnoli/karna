#pragma once


#include <karna/app.h>
#include <karna/window.h>

#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>

typedef struct {
    SDL_WindowID key;
    KnWindow *value;
} KnWindowEntry;

struct KnApp {
    SDL_GPUDevice *device;
    KnWindowEntry *windows;
    bool should_quit;
};
