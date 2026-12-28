#include "karna/time.h"
#include <karna/app.h>
#include <karna/log.h>
#include <karna/scene_manager.h>
#include <SDL3/SDL_main.h>

#include <stdio.h>

typedef struct {
    KnSize size;
    unsigned resizes;
} Demo;

static void show_size(const Demo *demo, KnWindow *window) {
    char title[128];
    snprintf(title, sizeof title, "Karna | %u x %u | Resizes: %u",
             demo->size.width, demo->size.height, demo->resizes);
    kn_window_set_title(window, title);
}

static void demo_load(void *state, KnLoadContext *ctx) {
    Demo *demo = state;
    demo->size = kn_window_get_size(ctx->window);
    show_size(demo, ctx->window);
    kn_log_info("Resize the window to update its title.");

    kn_time_set_target_fps(ctx->time, 120);
}

static void demo_update(void *state, KnUpdateContext *ctx) {
    Demo *demo = state;
    KnSize size = kn_window_get_size(ctx->window);

    printf("dt: %f\n", kn_time_delta(ctx->time));
    if (size.width == demo->size.width && size.height == demo->size.height)
        return;


    demo->size = size;
    demo->resizes++;
    show_size(demo, ctx->window);
}

static void demo_unload(void *state, KnUnloadContext *ctx) {
    (void)ctx;
    const Demo *demo = state;
    kn_log_info("Demo unloaded after %u size changes.", demo->resizes);
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    kn_log_init(KN_LOG_INFO);
    KnApp *app = kn_new_app();
    if (!app) return 1;

    // The state lives through kn_destroy_app, so no destroy callback is needed.
    Demo demo = {0};
    kn_scene_push(kn_app_scenes(app), (KnScene){
        .state = &demo,
        .load = demo_load,
        .update = demo_update,
        .unload = demo_unload,
    });

    kn_run_app(app);
    kn_destroy_app(app);
    return 0;
}
