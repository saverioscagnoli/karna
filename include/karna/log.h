#pragma once

#include <SDL3/SDL_log.h>

typedef enum KnLogLevel {
    KN_LOG_TRACE,
    KN_LOG_DEBUG,
    KN_LOG_INFO,
    KN_LOG_WARN,
    KN_LOG_ERROR,
} KnLogLevel;

void kn_log_init(KnLogLevel level);

#define kn_log_trace(...) SDL_LogTrace(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
#define kn_log_debug(...) SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
#define kn_log_info(...)  SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
#define kn_log_warn(...)  SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
#define kn_log_error(...) SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, __VA_ARGS__)
