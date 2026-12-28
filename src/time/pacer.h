#pragma once

#include <karna/types.h>

typedef struct {
    u64 frame_duration;
    u64 last_frame;
    u64 next_frame;
    u64 delta;
} KaPacer;

KaPacer ka_pacer_create();

bool ka_pacer_is_due(KaPacer *pacer, u64 now);
u64 ka_pacer_deadline(KaPacer *pacer);
u64 ka_pacer_idle_backoff(KaPacer *pacer);
void ka_pacer_record(KaPacer *pacer, u64 now);
