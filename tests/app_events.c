#include "internal/app.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

static bool exits_on(Uint32 type) {
    KnApp app = {0};
    SDL_Event event = {.type = type};
    if (!SDL_PushEvent(&event)) return false;
    kn_run_app(&app);
    return app.should_quit;
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    if (!SDL_Init(SDL_INIT_EVENTS)) return 1;
    bool ok = exits_on(SDL_EVENT_WINDOW_CLOSE_REQUESTED) && exits_on(SDL_EVENT_QUIT);
    SDL_Quit();
    return ok ? 0 : 1;
}
