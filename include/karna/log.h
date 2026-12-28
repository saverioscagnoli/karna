#pragma once

#include <SDL3/SDL_log.h>

typedef enum KaLogLevel {
    KA_LOG_TRACE,
    KA_LOG_DEBUG,
    KA_LOG_INFO,
    KA_LOG_WARN,
    KA_LOG_ERROR,
} KnLogLevel;

void ka_log_init(KnLogLevel level);

#define ka_log_trace(...) SDL_LogTrace(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
#define ka_log_debug(...) SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
#define ka_log_info(...)  SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
#define ka_log_warn(...)  SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
#define ka_log_error(...) SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
