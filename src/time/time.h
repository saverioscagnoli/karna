#pragma once

#include "clock.h"
#include "pacer.h"

#include <karna/time.h>

struct KaTime {
    KaClock *clock;
    KaPacer *pacer;
};
