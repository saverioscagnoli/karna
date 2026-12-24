#pragma once

#include <karna/types.h>

typedef struct KnSize {
    u32 width;
    u32 height;
} KnSize;

static inline KnSize kn_size(u32 width, u32 height) {
    return (KnSize){ width, height };
}
