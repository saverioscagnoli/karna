#pragma once

typedef struct KaApp KaApp;

KaApp *ka_app_new(void);

void ka_app_run(KaApp *app);
void ka_app_destroy(KaApp *app);
