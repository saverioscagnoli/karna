#pragma once

#include <karna/scene.h>
#include <karna/scene_manager.h>

typedef enum {
    KN_SCENE_PUSH,
    KN_SCENE_POP,
    KN_SCENE_REPLACE,
    KN_SCENE_CLEAR,
} KnSceneCommandType;

typedef struct {
    KnSceneCommandType type;
    KnScene scene;
} KnSceneCommand;

struct KnSceneManager {
    KnScene *stack;
    KnSceneCommand *commands;
};

KnScene *kn_scene_manager_current(KnSceneManager *manager);

void kn_scene_manager_flush(KnSceneManager *manager, KnLoadContext *load_ctx, KnUnloadContext *unload_ctx);
void kn_scene_manager_destroy(KnSceneManager *manager, KnUnloadContext *ctx);
