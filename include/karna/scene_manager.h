#pragma once

#include <karna/scene.h>
#include <karna/types.h>

typedef struct KnSceneManager KnSceneManager;

void kn_scene_push(KnSceneManager *manager, KnScene scene);
void kn_scene_pop(KnSceneManager *manager);
void kn_scene_replace(KnSceneManager *manager, KnScene scene);
void kn_scene_clear(KnSceneManager *manager);

usize kn_scene_count(const KnSceneManager *manager);
