#pragma once

#include <stddef.h>
#include <SDL3/SDL_stdinc.h>

typedef Uint8  u8;
typedef Uint16 u16;
typedef Uint32 u32;
typedef Uint64 u64;

typedef Sint8  i8;
typedef Sint16 i16;
typedef Sint32 i32;
typedef Sint64 i64;

typedef float  f32;
typedef double f64;

typedef size_t usize;
typedef ptrdiff_t isize;

typedef struct {
    bool has_value;
    u64 value;
} OptionU64;
