#pragma once

#include <karna/types.h>

typedef struct {
    u64 tick_duration;
    f64 accumulator;
    u64 last_tick;
    u64 elapsed;
    u64 dropped;
    f64 scale;
} KaClock;

KaClock ka_clock_create(void);

void ka_clock_advance(KaClock *clock, u64 now);
void ka_clock_consume(KaClock *clock);

bool ka_clock_should_tick(KaClock *clock);
u64 ka_clock_next_tick(KaClock *clock);
