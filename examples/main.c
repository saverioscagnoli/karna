#include <karna/app.h>
#include <karna/log.h>
#include <SDL3/SDL_main.h>

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    kn_log_init(KN_LOG_DEBUG);
    KnApp *app = kn_new_app();
    if (!app) return 1;

    kn_run_app(app);
    kn_destroy_app(app);
    return 0;
}
