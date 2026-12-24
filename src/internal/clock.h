#pragma once

#include <karna/types.h>

#include <SDL3/SDL_stdinc.h>

typedef struct {
   u64 tick_duration;
   f64 accumulator;
   u64 last_tick;
   u64 elapsed;
   u64 dropped;
   f64 scale;
} Clock;

Clock *kn_clock_default(void);

void kn_clock_set_target_tps(Clock *clock, u64 target);
void kn_clock_advance(Clock *clock, u64 now);
void kn_clock_consume(Clock *clock);
void kn_clock_set_scale(Clock *clock, f64 scale);

bool kn_clock_should_tick(Clock *clock);

u64 kn_clock_next_tick(Clock *clock);

double kn_clock_alpha(Clock *clock);
