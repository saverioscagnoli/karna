#pragma once

#include "time/pacer.h"

#include <karna/window.h>
#include <karna/types.h>

#include <SDL3/SDL_video.h>

struct KaWindow {
    SDL_Window *raw;
    KaPacer pacer;
};
