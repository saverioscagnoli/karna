#pragma once

#include <karna/types.h>

typedef struct {
    u64 frame_duration;
    u64 last_frame;
    u64 next_frame;
    u64 delta;
} KnPacer;

KnPacer kn_pacer_default(void);
void kn_pacer_set_target_fps(KnPacer *pacer, u64 target);
bool kn_pacer_is_due(KnPacer *pacer, u64 now);
OptionU64 kn_pacer_deadline(KnPacer *pacer);
u64 kn_pacer_idle_backoff(KnPacer *pacer);
void kn_pacer_record(KnPacer *pacer, u64 now);
