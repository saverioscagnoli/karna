#pragma once

#include "../types.h"

typedef struct {
    u32 width;
    u32 height;
} KaSize;

static inline KaSize ka_size(u32 width, u32 height) {
    return (KaSize){
        .width = width,
        .height = height,
    };
}
