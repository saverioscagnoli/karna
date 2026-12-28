#include "clock.h"

#include <karna/types.h>

#include <SDL3/SDL_timer.h>

KaClock ka_clock_create() {
    return (KaClock) {
        .tick_duration = SDL_NS_PER_SECOND / 60,
        .accumulator = 0.0,
        .last_tick = SDL_GetTicksNS(),
        .elapsed = 0,
        .dropped = 0,
        .scale = 1.0,
    };
}

void ka_clock_advance(KaClock *clock, u64 now) {
    if (now < clock->last_tick)
        return;

    u64 dt = now - clock->last_tick;
    clock->last_tick = now;

    f64 cap = (f64)clock->tick_duration * 5.0;

    clock->accumulator += (f64)dt * clock->scale;

    if (clock->accumulator > cap) {
        clock->dropped += (u64)(clock->accumulator - cap);
        clock->accumulator = cap;
    }
}

void ka_clock_consume(KaClock *clock) {
    clock->accumulator -= (f64)clock->tick_duration;
    clock->elapsed += clock->tick_duration;
}

bool ka_clock_should_tick(KaClock *clock) {
    return clock->accumulator >= (f64)clock->tick_duration;
}

u64 ka_clock_next_tick(KaClock *clock) {
    if (ka_clock_should_tick(clock))
        return clock->last_tick;

    if (clock->scale <= 0.0)
        return clock->last_tick + SDL_MS_TO_NS(100);

    f64 remaining = (f64)clock->tick_duration - clock->accumulator;
    f64 delay = remaining / clock->scale;

    delay = SDL_min(delay, (f64)SDL_MS_TO_NS(100));

    return clock->last_tick + (u64)((f64)remaining / clock->scale);
}
