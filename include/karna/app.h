#pragma once

typedef struct KnApp KnApp;

KnApp *kn_new_app(void);

void kn_run_app(KnApp *app);
void kn_destroy_app(KnApp *app);
