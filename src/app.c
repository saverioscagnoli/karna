#include "internal/app.h"
#include "internal/clock.h"
#include "internal/pacer.h"
#include "internal/scene_manager.h"
#include "internal/time.h" // IWYU pragma: keep
#include "internal/window.h"

#include <karna/scene.h>

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL.h>

#include <stdio.h>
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
        .should_quit = false,
        .device = device,
        .windows = NULL,
        .clock = kn_clock_default()
    };

    // To remove
    if (!kn_window_create(app, "bruh moment #2", 800, 600)) {
        kn_destroy_app(app);
        return NULL;
    }

    return app;
}

KnSceneManager *kn_app_scenes(KnApp *app) {
    return &app->scenes;
}

static void fixed_update_scene(KnApp *app, KnWindow *window, KnScene *scene) {
   if (!scene->fixed_update) return;

   KnTime time = {
       .clock = &app->clock,
       .pacer = &window->pacer,
   };

   KnUpdateContext ctx = {
       .window = window,
       .time = &time,
       .scenes = &app->scenes,
   };

   scene->fixed_update(scene->state, &ctx);
}

static void fixed_update_scenes(KnApp *app, KnWindow *window) {
    KnSceneManager *manager = &app->scenes;

    for (isize i = arrlen(manager->stack); i-- > 0;) {
        KnScene *scene = &manager->stack[i];

        fixed_update_scene(app, window, scene);

        if (!scene->update_below)
            break;
    }
}

static void update_scene(KnApp *app, KnWindow *window, KnScene *scene) {
    if (!scene->update) return;

    KnTime time = {
        .clock = &app->clock,
        .pacer = &window->pacer,
    };

    KnUpdateContext ctx = {
        .window = window,
        .time = &time,
        .scenes = &app->scenes,
    };

    scene->update(scene->state, &ctx);
}

static void update_scenes(KnApp *app, KnWindow *window) {
    KnSceneManager *manager = &app->scenes;

    for (isize i = arrlen(manager->stack); i-- > 0;) {
        KnScene *scene = &manager->stack[i];

        update_scene(app, window, scene);

        if (!scene->update_below)
            break;
    }
}

static void draw_scene(KnApp *app, KnWindow *window, const KnScene *scene) {
    if (!scene->draw) return;

    const KnTime time = {
        .clock = &app->clock,
        .pacer = &window->pacer,
    };

    KnDrawContext ctx = {
        .window = window,
        .time = &time,
    };

    scene->draw(scene->state, &ctx);
}

static void draw_scenes(KnApp *app, KnWindow *window) {
    KnSceneManager *manager = &app->scenes;
    isize count = arrlen(manager->stack);
    isize first = count;

    while (first > 0) {
        first--;

        if (!manager->stack[first].draw_below)
            break;
    }

    for (isize i = first; i < count; i++) {
        draw_scene(app, window, &manager->stack[i]);
    }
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

        if (app->should_quit) break;

        if (arrlen(app->scenes.commands) && hmlen(app->windows)) {
            KnWindow *window = app->windows[0].value;
            KnTime time = { .clock = &app->clock, .pacer = &window->pacer };
            KnLoadContext load = { .window = window, .time = &time, .scenes = &app->scenes };
            KnUnloadContext unload = { .scenes = &app->scenes };
            kn_scene_manager_flush(&app->scenes, &load, &unload);
        }

        u64 now = SDL_GetTicksNS();
        kn_clock_advance(&app->clock, now);

        while (kn_clock_should_tick(&app->clock)) {
            for (isize i = 0; i < hmlen(app->windows); i++) {
                KnWindow *window = app->windows[i].value;
                fixed_update_scenes(app, window);
            }

            kn_clock_consume(&app->clock);
        }

        for (isize i = 0; i < hmlen(app->windows); i++) {
            KnWindow *window = app->windows[i].value;

            if (!kn_pacer_is_due(&window->pacer, now)) {
                continue;
            }

            kn_pacer_record(&window->pacer, now);

            update_scenes(app, window);
            draw_scenes(app, window);
        }

        u64 now_rendered = SDL_GetTicksNS();
        u64 deadline = kn_clock_next_tick(&app->clock);

        for (isize i = 0; i < hmlen(app->windows); i++) {
            KnWindow *window = app->windows[i].value;
            OptionU64 next = kn_pacer_deadline(&window->pacer);
            u64 window_deadline = 0;

            if (next.has_value) window_deadline = next.value;
            else window_deadline = now_rendered + kn_pacer_idle_backoff(&window->pacer);

            deadline = SDL_min(deadline, window_deadline);
        }

        u64 now_sleep = SDL_GetTicksNS();
        if (deadline > now_sleep)
            SDL_DelayPrecise(deadline - now_sleep);
    }
}

void kn_destroy_app(KnApp *app) {
    if (!app) return;

    KnUnloadContext unload = { .scenes = &app->scenes };
    kn_scene_manager_destroy(&app->scenes, &unload);

    while (hmlen(app->windows) > 0) {
        kn_window_destroy(app, app->windows[0].value);
    }

    hmfree(app->windows);
    SDL_DestroyGPUDevice(app->device);
    free(app);
    SDL_Quit();
}
