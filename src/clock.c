#include "internal/clock.h"

#include <karna/types.h>

#include <SDL3/SDL_log.h>
#include <SDL3/SDL_timer.h>
#include <stdlib.h>
#include <math.h>

Clock *kn_clock_default(void) {
    Clock *clock = malloc(sizeof *clock);
    if (!clock) {
       SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "failed to crate the app clock");
       free(clock);
       return NULL;
    }

    *clock =(Clock){
        .tick_duration= SDL_NS_PER_SECOND / 60,
        .accumulator = 0,
        .last_tick = SDL_GetTicksNS(),
        .elapsed = 0,
        .dropped = 0,
        .scale = 1.0,
    };

    return clock;
}

void kn_clock_set_target_tps(Clock *clock, u64 target) {
    if (target == 0 || target > SDL_NS_PER_SECOND)
        return;

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "set target tick rate to %d ticks/s", (i32)target);
    clock->tick_duration = SDL_NS_PER_SECOND / target;
}

void kn_clock_advance(Clock *clock, u64 now) {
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

void kn_clock_consume(Clock *clock) {
    clock->accumulator -= (f64)clock->tick_duration;
    clock->elapsed += clock->tick_duration;
}

void kn_clock_set_scale(Clock *clock, f64 scale) {
    if (!isfinite(scale) || scale < 0.0)
        return;

    clock->scale = scale;
}

bool kn_clock_should_tick(Clock *clock) {
    return clock->accumulator >= (f64)clock->tick_duration;
}

u64 kn_clock_next_tick(Clock *clock) {
    if (kn_clock_should_tick(clock))
        return clock->last_tick;

    if (clock->scale <= 0.0)
        return clock ->last_tick + SDL_MS_TO_NS(100);

    f64 remaining = (f64)clock->tick_duration - clock->accumulator;
    f64 delay = remaining / clock->scale;

    delay = SDL_min(delay, (f64)SDL_MS_TO_NS(100));

    return clock->last_tick + (Uint64)((f64)remaining / clock->scale);
}

double kn_clock_alpha(Clock *clock) {
    return (double)clock->accumulator / (f64)clock->tick_duration;
}
