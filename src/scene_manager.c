#include "internal/scene_manager.h"
#include "karna/scene.h"
#include "karna/scene_manager.h"

#include <stb_ds.h>

void kn_scene_push(KnSceneManager *manager, KnScene scene) {
    KnSceneCommand cmd = {
        .type = KN_SCENE_PUSH,
        .scene = scene,
    };

    arrput(manager->commands, cmd);
}

void kn_scene_pop(KnSceneManager *manager) {
    KnSceneCommand cmd = {
        .type = KN_SCENE_POP,
    };

    arrput(manager->commands, cmd);
}

void kn_scene_replace(KnSceneManager *manager, KnScene scene) {
    KnSceneCommand cmd = {
        .type = KN_SCENE_REPLACE,
        .scene = scene,
    };

    arrput(manager->commands, cmd);
}

void kn_scene_clear(KnSceneManager *manager) {
   KnSceneCommand cmd = {
       .type = KN_SCENE_CLEAR,
   };

   arrput(manager->commands, cmd);
}

usize kn_scene_count(const KnSceneManager *manager) {
    return arrlenu(manager->stack);
}

KnScene *kn_scene_manager_current(KnSceneManager *manager) {
    if (arrlen(manager->stack) == 0)
        return NULL;

    return &arrlast(manager->stack);
}

static void push_scene(KnSceneManager *manager, KnScene scene, KnLoadContext *ctx) {
    arrput(manager->stack, scene);

    if (scene.load)
        scene.load(scene.state, ctx);
}

static void pop_scene(KnSceneManager *manager, KnUnloadContext *ctx) {
    if (arrlen(manager->stack) == 0)
        return;

    KnScene scene = arrpop(manager->stack);

    if (scene.unload)
        scene.unload(scene.state, ctx);

    if (scene.destroy)
        scene.destroy(scene.state);
}

static void clear_scenes(KnSceneManager *manager, KnUnloadContext *ctx) {
    while (arrlen(manager->stack) > 0) {
        pop_scene(manager, ctx);
    }
}

void kn_scene_manager_flush(KnSceneManager *manager, KnLoadContext *load_ctx, KnUnloadContext *unload_ctx) {
    KnSceneCommand *commands = manager->commands;
    manager->commands = NULL;

    for (isize i = 0; i < arrlen(commands); i++) {
        KnSceneCommand cmd = commands[i];

        switch (cmd.type) {
            case KN_SCENE_PUSH: {
                push_scene(manager, cmd.scene, load_ctx);
                break;
            }

            case KN_SCENE_POP: {
                pop_scene(manager, unload_ctx);
                break;
            }

            case KN_SCENE_REPLACE: {
                pop_scene(manager, unload_ctx);
                push_scene(manager, cmd.scene, load_ctx);
                break;
            }

            case KN_SCENE_CLEAR: {
               clear_scenes(manager, unload_ctx);
               break;
            }
        }
    }

    arrfree(commands);
}

void kn_scene_manager_destroy(KnSceneManager *manager, KnUnloadContext *ctx) {
    clear_scenes(manager, ctx);

    for (isize i = 0; i < arrlen(manager->commands); i++) {
        KnSceneCommand cmd = manager->commands[i];

        if (cmd.type == KN_SCENE_PUSH ||
            cmd.type == KN_SCENE_REPLACE) {
            if (cmd.scene.destroy)
                cmd.scene.destroy(cmd.scene.state);
        }
    }

    arrfree(manager->stack);
    arrfree(manager->commands);
}
