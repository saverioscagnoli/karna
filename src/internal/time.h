#pragma once

#include "clock.h"
#include "pacer.h"

#include <karna/types.h>
#include <karna/time.h>

struct KnTime {
    KnClock *clock;
    KnPacer *pacer;
};
