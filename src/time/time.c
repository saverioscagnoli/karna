#include "time.h"

#include <karna/types.h>
#include <karna/log.h>

#include <SDL3/SDL_timer.h>

void ka_time_set_target_tps(KaTime *time, u64 target) {
    if (target == 0 || target > SDL_NS_PER_SECOND)
        return;

    ka_log_debug("set target tick rate to %lu", target);
    time->clock->tick_duration = SDL_NS_PER_SECOND / target;
}

f64 ka_time_scale(KaTime *time) {
    return time->clock->scale;
}

void ka_time_set_scale(KaTime *time, f64 scale) {
    if (scale < 0.0)
        return;

    ka_log_debug("set simulation time scale to %f", scale);
    time->clock->scale = scale;
}

f64 ka_time_alpha(KaTime *time) {
    return (f64)time->clock->accumulator / (f64)time->clock->tick_duration;
}

void ka_time_set_target_fps(KaTime *time, u64 target) {
    if (target == 0 || target > SDL_NS_PER_SECOND)
        return;

    ka_log_debug("set target fps to %lu", target);
    time->pacer->frame_duration = SDL_NS_PER_SECOND / target;
    time->pacer->next_frame = time->pacer->last_frame + time->pacer->frame_duration;
}

f32 ka_time_delta(KaTime *time) {
    return (f32)time->pacer->delta / (f32)SDL_NS_PER_SECOND;
}
