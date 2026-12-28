#include <karna/app.h>
#include <karna/log.h>

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;


    ka_log_init(KA_LOG_DEBUG);
    KaApp *app = ka_app_new();

    ka_app_run(app);
    ka_app_destroy(app);
}
