#include <karna/app.h>
#include <karna/types.h>
#include <karna/window.h>

#include <SDL3/SDL_stdinc.h>

KnWindow *kn_window_create(KnApp *app, const char *title, u32 width, u32 height);

void kn_window_destroy(KnApp *app, KnWindow *window);
