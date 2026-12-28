#pragma once

typedef struct KnApp KnApp;
typedef struct KnSceneManager KnSceneManager;

KnApp *kn_new_app(void);
KnSceneManager *kn_app_scenes(KnApp *app);

void kn_run_app(KnApp *app);
void kn_destroy_app(KnApp *app);
