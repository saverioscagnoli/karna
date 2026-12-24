#include <karna/app.h>
#include <SDL3/SDL_main.h>

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    KnApp *app = kn_new_app();
    if (!app) return 1;

    kn_run_app(app);
    kn_destroy_app(app);
    return 0;
}
