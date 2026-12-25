#include "../internal/pacer.h"
#include "karna/types.h"
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_timer.h>

KnPacer kn_pacer_default(void) {
    u64 now = SDL_GetTicksNS();
    u64 duration = SDL_NS_PER_SECOND / 60;

    return (KnPacer){
        .frame_duration = duration,
        .last_frame = now,
        .next_frame = now + duration,
        .delta = duration,
    };
}

void kn_pacer_set_target_fps(KnPacer *pacer, u64 target) {
    if (target == 0 || target > SDL_NS_PER_SECOND)
        return;

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set target fps to %d", (i32)target);
    pacer->frame_duration = SDL_NS_PER_SECOND / target;
    pacer->next_frame = pacer->last_frame + pacer->frame_duration;
}

bool kn_pacer_is_due(KnPacer *pacer, u64 now) {
    return now >= pacer->next_frame;
}

OptionU64 kn_pacer_deadline(KnPacer *pacer) {
    return (OptionU64) {
        .has_value = true,
        .value = pacer->next_frame,
    };
}

u64 kn_pacer_idle_backoff(KnPacer *pacer) {
    return pacer->frame_duration;
}

void kn_pacer_record(KnPacer *pacer, u64 now) {
    pacer->delta = now - pacer->last_frame;
    pacer->last_frame = now;

    pacer->next_frame += pacer->frame_duration;

    if (pacer->next_frame <= now) {
        pacer->next_frame = now + pacer->frame_duration;
    }
}
