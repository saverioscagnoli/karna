#include "app.h"
#include "karna/app.h"
#include "karna/window.h"
#include "time/clock.h"
#include "time/pacer.h"

#include <karna/log.h>
#include <karna/types.h>

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_stdinc.h>

#include <stb_ds.h>

void ka_app_window_create(KaApp *app, const char *title, u32 width, u32 height) {
    SDL_Window *raw = SDL_CreateWindow(title, (i32)width, (i32)height, SDL_WINDOW_RESIZABLE);
    if (!raw) {
        ka_log_error("failed to create window '%s': %s", title, SDL_GetError());
        return;
    }

    KaWindow *window = SDL_malloc(sizeof *window);
    if (!window) {
        ka_log_error("failed to allocated memory for window creation: %s", SDL_GetError());
        SDL_ReleaseWindowFromGPUDevice(app->device, raw);
        SDL_DestroyWindow(raw);
        return;
    }

    SDL_WindowID id = SDL_GetWindowID(raw);

    if (!SDL_ClaimWindowForGPUDevice(app->device, raw)) {
        ka_log_error("failed to claim window '%s' for gpu device: %s", title, SDL_GetError());
        SDL_DestroyWindow(raw);
        return;
    }

    *window = (KaWindow) {
        .raw = raw,
        .pacer = ka_pacer_create(),
    };

    ka_log_debug("successfully created window '%s' (%ux%u)", title, width, height);
    hmput(app->windows, id, window);
}

void ka_app_window_destroy(KaApp *app, SDL_WindowID id) {
    KaWindow *window = hmget(app->windows, id);

    if (!window)
        return;

    hmdel(app->windows, id);

    SDL_ReleaseWindowFromGPUDevice(app->device, window->raw);
    SDL_DestroyWindow(window->raw);
    SDL_free(window);
}

KaApp *ka_app_new(void) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        ka_log_error("failed to initialize SDL: %s", SDL_GetError());
        return NULL;
    }

    KaApp *app = SDL_malloc(sizeof *app);
    if (!app) {
        ka_log_error("failed to allocate memory: %s", SDL_GetError());
        return NULL;
    }

    SDL_GPUDevice *device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL, true, NULL);
    if (!device) {
        ka_log_error("failed to initialize gpu device: %s", SDL_GetError());
        SDL_free(app);
        SDL_Quit();
        return NULL;
    }

    *app = (KaApp) {
        .should_quit = false,
        .device = device,
        .windows = NULL,
        .clock = ka_clock_create(),
    };

    // TODO: Remove this and make dynamic window creation
    ka_app_window_create(app, "demo window", 1280, 720);
    ka_log_debug("app initialized");

    return app;
}

void ka_app_run(KaApp *app) {
    if (!app) return;

    SDL_Event event;

    while (!app->should_quit) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT: {
                    app->should_quit = true;
                    break;
                }

                case SDL_EVENT_WINDOW_CLOSE_REQUESTED: {
                    KaWindow *window = hmget(app->windows, event.window.windowID);
                    if (window) {
                        ka_app_window_destroy(app, event.window.windowID);
                    } else {
                        ka_log_debug("couldn't get window for cleanup");
                    }

                    if (hmlen(app->windows) == 0) {
                        app->should_quit = true;
                        ka_log_info("all windows were closed. Sending quit signal");
                    }
                    break;
                }
            }
        }

        if (app->should_quit)
            return;

        u64 now = SDL_GetTicksNS();
        ka_clock_advance(&app->clock, now);

        while (ka_clock_should_tick(&app->clock)) {
            for (isize i = 0; i < hmlen(app->windows); i++) {
                KaWindow *window = app->windows[i].value;
                // Fixed update here
            }

            ka_clock_consume(&app->clock);
        }

        for (isize i = 0; i < hmlen(app->windows); i++) {
            KaWindow *window = app->windows[i].value;

            if (!ka_pacer_is_due(&window->pacer, now))
                continue;

            ka_pacer_record(&window->pacer, now);
            // update scene
            // draw scene
        }

        u64 now_after_render = SDL_GetTicksNS();
        u64 deadline = ka_clock_next_tick(&app->clock);

        for (isize i = 0; i < hmlen(app->windows); i++) {
            KaWindow *window = app->windows[i].value;
            u64 next = ka_pacer_deadline(&window->pacer);

           deadline = SDL_min(deadline, next);
        }

        u64 now_sleep = SDL_GetTicksNS();
        if (deadline > now_sleep)
            SDL_DelayPrecise(deadline - now_sleep);
    }
}

void ka_app_destroy(KaApp *app) {
    if (!app) return;

    while (hmlen(app->windows) > 0) {
        ka_app_window_destroy(app, app->windows[0].key);
    }

    hmfree(app->windows);
    SDL_DestroyGPUDevice(app->device);
    SDL_free(app);
    SDL_Quit();
}
