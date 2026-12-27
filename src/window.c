#include "internal/app.h" // IWYU pragma: keep
#include "karna/math/size.h"
#include "internal/window.h"

#include <karna/math.h>
#include <karna/types.h>

#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>

#include <stdlib.h>
#include <stb_ds.h>

/********** PRIVATE **********/

KnWindow *kn_window_create(KnApp *app, const char *title, u32 width, u32 height) {
    KnWindow *window = malloc(sizeof *window);
    if (!window) return NULL;

    SDL_Window *raw = SDL_CreateWindow(title, (i32)width, (i32)height, SDL_WINDOW_RESIZABLE);
    if (!raw) {
        SDL_Log("failed to create window: %s", SDL_GetError());
        free(window);
        return NULL;
    }

    SDL_WindowID id = SDL_GetWindowID(raw);

    if (!SDL_ClaimWindowForGPUDevice(app->device, raw)) {
        SDL_Log("failed to claim window for gpu: %s", SDL_GetError());
        SDL_DestroyWindow(raw);
        free(window);
        return NULL;
    }

    *window = (KnWindow){
        .raw = raw,
        .pacer = kn_pacer_default(),
    };

    hmput(app->windows, id, window);

    return window;
}

void kn_window_destroy(KnApp *app, KnWindow *window) {
    SDL_WindowID id = SDL_GetWindowID(window->raw);

    (void)hmdel(app->windows, id);

    SDL_ReleaseWindowFromGPUDevice(app->device, window->raw);
    SDL_DestroyWindow(window->raw);

    free(window);
}

/********** PUBLIC GETTERS **********/

u32 kn_window_get_id(const KnWindow *window) {
    return SDL_GetWindowID(window->raw);
}

const char *kn_window_get_title(const KnWindow *window) {
    return SDL_GetWindowTitle(window->raw);
}

KnSize kn_window_get_size(const KnWindow *window) {
    i32 w = 0;
    i32 h = 0;

    if (!SDL_GetWindowSize(window->raw, &w, &h)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to get window size: %s", SDL_GetError());
        return kn_size(0, 0);
    }

    return kn_size((u32)w, (u32)h);
}

KnSize kn_window_get_pixel_size(const KnWindow *window) {
    i32 w = 0;
    i32 h = 0;

    if (!SDL_GetWindowSizeInPixels(window->raw, &w, &h)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to get window size in pixels: %s", SDL_GetError());
        return kn_size(0, 0);
    }

    return kn_size((u32)w, (u32)h);
}

f32 kn_window_get_opacity(const KnWindow *window) {
    return SDL_GetWindowOpacity(window->raw);
}

/********** PUBLIC SETTERS **********/

void kn_window_set_title(KnWindow *window, const char *title) {
    if (!SDL_SetWindowTitle(window->raw, title)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set window title: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set window title: (window %d, %s)", kn_window_get_id(window), title);
}

void kn_window_set_size(KnWindow *window, KnSize size) {
    if (!SDL_SetWindowSize(window->raw, (i32)size.width, (i32)size.height)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set window size: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set window size: (window %d, %dx%d)", kn_window_get_id(window), size.width, size.height);
}

void kn_window_set_windowed(KnWindow *window, bool windowed) {
    if (!SDL_SetWindowFullscreen(window->raw, !windowed) || (windowed && !SDL_RestoreWindow(window->raw))) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set windowed state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "requested windowed=%s for window %u", windowed ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_maximized(KnWindow *window, bool maximized) {
    bool ok = maximized
        ? SDL_SetWindowFullscreen(window->raw, false) && SDL_MaximizeWindow(window->raw)
        : SDL_RestoreWindow(window->raw);

    if (!ok) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set maximized state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "requested maximized=%s for window %u", maximized ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_minimized(KnWindow *window, bool minimized) {
    bool ok = minimized
        ? SDL_SetWindowFullscreen(window->raw, false) && SDL_MinimizeWindow(window->raw)
        : SDL_RestoreWindow(window->raw);

    if (!ok) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set minimized state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "requested minimized=%s for window %u", minimized ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_fullscreen(KnWindow *window, bool fullscreen) {
    if (!SDL_SetWindowFullscreen(window->raw, fullscreen)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set fullscreen: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "requested fullscreen=%s for window %u", fullscreen ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_hidden(KnWindow *window, bool hidden) {
    bool ok = hidden
        ? SDL_HideWindow(window->raw)
        : SDL_ShowWindow(window->raw);

    if (!ok) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set hidden state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "requested hidden=%s for window %u", hidden ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_focusable(KnWindow *window, bool focusable) {
    if (!SDL_SetWindowFocusable(window->raw, focusable)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set focusable state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set focusable=%s for window %u", focusable ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_resizable(KnWindow *window, bool resizable) {
    if (!SDL_SetWindowResizable(window->raw, resizable)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set resizable state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set resizable=%s for window %u", resizable ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_decorated(KnWindow *window, bool decorated) {
    if (!SDL_SetWindowBordered(window->raw, decorated)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set decorated state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set decorated=%s for window %u", decorated ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_always_on_top(KnWindow *window, bool always_on_top) {
    if (!SDL_SetWindowAlwaysOnTop(window->raw, always_on_top)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set always on top state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set always on top=%s for window %u", always_on_top ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_mouse_grabbed(KnWindow *window, bool grabbed) {
    if (!SDL_SetWindowMouseGrab(window->raw, grabbed)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set mouse grab state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set mouse grabbed=%s for window %u", grabbed ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_keyboard_grabbed(KnWindow *window, bool grabbed) {
    if (!SDL_SetWindowKeyboardGrab(window->raw, grabbed)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set keyboard grab state: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set keyboard grabbed=%s for window %u", grabbed ? "true" : "false", kn_window_get_id(window));
}

void kn_window_set_relative_mouse(KnWindow *window, bool relative) {
    if (!SDL_SetWindowRelativeMouseMode(window->raw, relative)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "failed to set relative mouse mode: %s", SDL_GetError());
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set relative mouse mode=%s for window %u", relative ? "true" : "false", kn_window_get_id(window));
}

/********** PUBLIC WINDOW ATTRIBUTES GETTERS **********/

bool kn_window_is_windowed(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED)) == 0;
}

bool kn_window_is_maximized(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_MAXIMIZED) != 0;
}

bool kn_window_is_minimized(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_MINIMIZED) != 0;
}

bool kn_window_is_fullscreen(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_FULLSCREEN) != 0;
}

bool kn_window_is_hidden(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_HIDDEN) != 0;
}

bool kn_window_is_focusable(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_NOT_FOCUSABLE) == 0;
}

bool kn_window_is_resizable(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_RESIZABLE) != 0;
}

bool kn_window_is_decorated(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_BORDERLESS) == 0;
}

bool kn_window_is_always_on_top(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_ALWAYS_ON_TOP) != 0;
}

bool kn_window_is_utility(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_UTILITY) != 0;
}

bool kn_window_is_transparent(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_TRANSPARENT) != 0;
}

bool kn_window_is_high_pixel_density(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_HIGH_PIXEL_DENSITY) != 0;
}

bool kn_window_is_mouse_grabbed(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_MOUSE_GRABBED) != 0;
}

bool kn_window_is_keyboard_grabbed(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_KEYBOARD_GRABBED) != 0;
}

bool kn_window_is_relative_mouse(const KnWindow *window) {
    return (SDL_GetWindowFlags(window->raw) & SDL_WINDOW_MOUSE_RELATIVE_MODE) != 0;
}
