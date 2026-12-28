#include "../internal/time.h"

#include <SDL3/SDL_timer.h>

void kn_time_set_target_fps(KnTime *time, u64 target) {
    kn_pacer_set_target_fps(time->pacer, target);
}

f32 kn_time_delta(const KnTime *time) {
    return (f32)time->pacer->delta / (f32)SDL_NS_PER_SECOND;
}
