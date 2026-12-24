#include "internal/clock.h"
#include <SDL3/SDL_timer.h>
#include <stdlib.h>

int main(void) {
    Clock *clock = kn_clock_default();
    if (!clock) return 1;
    kn_clock_set_target_tps(clock, 100000000);
    kn_clock_set_target_tps(clock, 0);
    kn_clock_set_target_tps(clock, SDL_NS_PER_SECOND + 1);
    if (clock->tick_rate != 10) return 2;

    Uint64 start = 1ULL << 55;
    clock->last_tick = start;
    clock->scale = 0.5;
    kn_clock_advance(clock, start + 1);
    kn_clock_consume(clock);
    if (kn_clock_next_tick(clock) != start + 20) return 3;
    kn_clock_advance(clock, start + 10);
    if (kn_clock_alpha(clock) != 0.5) return 4;

    clock->scale = 0;
    kn_clock_advance(clock, start + 20);
    if (kn_clock_next_tick(clock) != start + 20 + SDL_MS_TO_NS(100)) return 5;
    clock->scale = -1;
    kn_clock_advance(clock, start + 30);
    if (kn_clock_alpha(clock) != 0.5) return 6;

    clock->scale = 2;
    if (kn_clock_next_tick(clock) != start + 33) return 7;
    kn_clock_advance(clock, start + 130);
    if (kn_clock_next_tick(clock) != start + 130 || clock->dropped != 75) return 8;
    for (int i = 0; i < 5; ++i) kn_clock_consume(clock);
    if (clock->elapsed != 50 || kn_clock_alpha(clock) != 0.5) return 9;
    free(clock);
    return 0;
}
