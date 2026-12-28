#pragma once

#include <karna/types.h>

typedef struct KaTime KaTime;

// Clock

void ka_time_set_target_tps(KaTime *time, u64 target);
f64 ka_time_scale(KaTime *time);
void ka_time_set_scale(KaTime *time, f64 scale);
f64 ka_time_alpha(KaTime *time);


// Frame stuff

void ka_time_set_target_fps(KaTime *time, u64 target);
f32 ka_time_delta(KaTime *time);
