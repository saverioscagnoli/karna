#pragma once

#include "clock.h"
#include "scene_manager.h"
#include "window.h"

#include <karna/app.h>

#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>

typedef struct {
    SDL_WindowID key;
    KnWindow *value;
} KnWindowEntry;

struct KnApp {
    bool should_quit;
    SDL_GPUDevice *device;
    KnWindowEntry *windows;
    KnClock clock;
    KnSceneManager scenes;
};
