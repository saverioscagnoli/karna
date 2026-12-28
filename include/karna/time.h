#pragma once

#include <karna/types.h>

typedef struct KnTime KnTime;

u64     kn_time_elapsed(const KnTime *time);
f32     kn_time_delta(const KnTime *time);
f32     kn_time_fixed_delta(const KnTime *time);
f32     kn_time_fps(const KnTime *time);
u32     kn_time_fps_rounded(const KnTime *time);
u64     kn_time_frame_duration(const KnTime *time);
f32     kn_time_alpha(const KnTime *time);

void    kn_time_set_target_tps(KnTime *time, u64 target);
void    kn_time_set_target_fps(KnTime *time, u64 target);
