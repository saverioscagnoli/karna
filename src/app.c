#include "internal/app.h"
#include "internal/window.h"
#include "karna/window.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL.h>

#include <stdlib.h>
#include <stb_ds.h>

KnApp *kn_new_app(void) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("failed to initialize SDL: %s", SDL_GetError());
        return NULL;
    }

    KnApp *app = malloc(sizeof *app);
    if (!app) {
        SDL_Quit();
        return NULL;
    }

    SDL_GPUDevice *device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL, true, NULL);

    if (!device) {
        SDL_Log("failed to create gpu device: %s", SDL_GetError());
        free(app);
        SDL_Quit();
        return NULL;
    }

    *app = (KnApp){
        .device = device,
        .windows = NULL
    };

    if (!kn_window_create(app, "bruh moment #2", 800, 600)) {
        kn_destroy_app(app);
        return NULL;
    }

    return app;
}

void kn_run_app(KnApp *app) {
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
                    KnWindow *window = hmget(app->windows, event.window.windowID);
                    if (window) {
                        kn_window_destroy(app, window);
                    } else {
                        SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "couldnt get window");
                    }

                    if (hmlen(app->windows) == 0) {
                        app->should_quit = true;
                        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "all windows were closed. Sending quit signal");
                    }

                    break;
                }
            }
        }
    }
}

void kn_destroy_app(KnApp *app) {
    if (!app) return;

    while (hmlen(app->windows) > 0) {
        kn_window_destroy(app, app->windows[0].value);
    }

    hmfree(app->windows);
    SDL_DestroyGPUDevice(app->device);
    free(app);
    SDL_Quit();
}
