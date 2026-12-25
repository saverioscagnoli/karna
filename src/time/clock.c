#include "../internal/clock.h"

#include <karna/types.h>

#include <SDL3/SDL_log.h>
#include <SDL3/SDL_timer.h>
#include <math.h>

KnClock kn_clock_default(void) {
    return (KnClock){
        .tick_duration = SDL_NS_PER_SECOND / 60,
        .accumulator = 0,
        .last_tick = SDL_GetTicksNS(),
        .elapsed = 0,
        .dropped = 0,
        .scale = 1.0,
    };
}

void kn_clock_set_target_tps(KnClock *clock, u64 target) {
    if (target == 0 || target > SDL_NS_PER_SECOND)
        return;

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set target tick rate to %d ticks/s", (i32)target);
    clock->tick_duration = SDL_NS_PER_SECOND / target;
}

void kn_clock_advance(KnClock *clock, u64 now) {
    if (now < clock->last_tick) return;

    u64 dt = now - clock->last_tick;
    clock->last_tick = now;

    f64 cap = (f64)clock->tick_duration * 5.0;

    clock->accumulator += (f64)dt * clock->scale;

    if (clock->accumulator > cap) {
        clock->dropped += (u64)(clock->accumulator - cap);
        clock->accumulator = cap;
    }
}

void kn_clock_consume(KnClock *clock) {
    clock->accumulator -= (f64)clock->tick_duration;
    clock->elapsed += clock->tick_duration;
}

void kn_clock_set_scale(KnClock *clock, f64 scale) {
    if (!isfinite(scale) || scale < 0.0)
        return;

    clock->scale = scale;
}

bool kn_clock_should_tick(KnClock *clock) {
    return clock->accumulator >= (f64)clock->tick_duration;
}

u64 kn_clock_next_tick(KnClock *clock) {
    if (kn_clock_should_tick(clock))
        return clock->last_tick;

    if (clock->scale <= 0.0)
        return clock ->last_tick + SDL_MS_TO_NS(100);

    f64 remaining = (f64)clock->tick_duration - clock->accumulator;
    f64 delay = remaining / clock->scale;

    delay = SDL_min(delay, (f64)SDL_MS_TO_NS(100));

    return clock->last_tick + (Uint64)((f64)remaining / clock->scale);
}

double kn_clock_alpha(KnClock *clock) {
    return (double)clock->accumulator / (f64)clock->tick_duration;
}
