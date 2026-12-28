#pragma once

#include <karna/time.h>
#include <karna/window.h>

typedef struct KnSceneManager KnSceneManager;

typedef struct {
    KnWindow *window;
    KnTime *time;
    KnSceneManager *scenes;
} KnLoadContext;

typedef struct {
    KnWindow *window;
    KnTime *time;
    KnSceneManager *scenes;
} KnUpdateContext;

typedef struct {
    const KnWindow *window;
    const KnTime *time;
    KnSceneManager *scenes;
} KnDrawContext;

typedef struct {
    KnSceneManager *scenes;
} KnUnloadContext;

typedef struct KnScene {
    void *state;

    bool update_below;
    bool draw_below;

    void (*load)(void *state, KnLoadContext *ctx);
    void (*fixed_update)(void *state, KnUpdateContext *ctx);
    void (*update)(void *state, KnUpdateContext *ctx);
    void (*draw)(const void *state, KnDrawContext *ctx);
    void (*unload)(void *state, KnUnloadContext *ctx);
    void (*destroy)(void *state);
} KnScene;
