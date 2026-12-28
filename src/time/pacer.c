#include "pacer.h"

#include <karna/types.h>

#include <SDL3/SDL_timer.h>

KaPacer ka_pacer_create() {
    u64 now = SDL_GetTicksNS();
    u64 duration = SDL_NS_PER_SECOND / 60;

    return (KaPacer) {
        .frame_duration = duration,
        .last_frame = now,
        .next_frame = now + duration,
        .delta = duration,
    };
}

bool ka_pacer_is_due(KaPacer *pacer, u64 now) {
    return now >= pacer->next_frame;
}

// When vsync is set, this should return null or something
u64 ka_pacer_deadline(KaPacer *pacer) {
    return pacer->next_frame;
}

u64 ka_pacer_idle_backoff(KaPacer *pacer) {
    return pacer->frame_duration;
}

void ka_pacer_record(KaPacer *pacer, u64 now) {
    pacer->delta = now - pacer->last_frame;
    pacer->last_frame = now;
    pacer->next_frame += pacer->frame_duration;

    if (pacer->next_frame <= now) {
        pacer->next_frame = now + pacer->frame_duration;
    }
}
