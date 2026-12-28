#include <karna/log.h>
#include <SDL3/SDL_log.h>
#include <stdio.h>

#define CYAN   "\x1b[36m"
#define PURPLE "\x1b[35m"
#define GREEN  "\x1b[32m"
#define YELLOW "\x1b[33m"
#define RED    "\x1b[31m"
#define GRAY   "\x1b[90m"
#define WHITE  "\x1b[97m"
#define RESET  "\x1b[0m"

static const char *category_name(int category) {
    switch (category) {
        case SDL_LOG_CATEGORY_APPLICATION: return "app";
        case SDL_LOG_CATEGORY_ERROR:       return "error";
        case SDL_LOG_CATEGORY_ASSERT:      return "assert";
        case SDL_LOG_CATEGORY_SYSTEM:      return "system";
        case SDL_LOG_CATEGORY_AUDIO:       return "audio";
        case SDL_LOG_CATEGORY_VIDEO:       return "video";
        case SDL_LOG_CATEGORY_RENDER:      return "render";
        case SDL_LOG_CATEGORY_INPUT:       return "input";
        case SDL_LOG_CATEGORY_GPU:         return "gpu";
        default:                           return "other";
    }
}

static void kn_log_output(void *userdata, int category, SDL_LogPriority priority, const char *message) {
    (void)userdata;

    const char *color;
    const char *level;

    switch (priority) {
        case SDL_LOG_PRIORITY_TRACE:
        case SDL_LOG_PRIORITY_VERBOSE:  color = CYAN;   level = "TRCE"; break;
        case SDL_LOG_PRIORITY_DEBUG:    color = PURPLE; level = "DEBG"; break;
        case SDL_LOG_PRIORITY_WARN:     color = YELLOW; level = "WARN"; break;
        case SDL_LOG_PRIORITY_ERROR:
        case SDL_LOG_PRIORITY_CRITICAL: color = RED;    level = "ERRO"; break;
        default:                        color = GREEN;  level = "INFO"; break;
    }

    fprintf(stderr, "%s[%s]" RESET " " GRAY "[%s]" RESET " " WHITE "%s" RESET "\n",
            color, level, category_name(category), message);
}

static SDL_LogPriority to_sdl_priority(KnLogLevel level) {
    switch (level) {
        case KN_LOG_TRACE: return SDL_LOG_PRIORITY_TRACE;
        case KN_LOG_DEBUG: return SDL_LOG_PRIORITY_DEBUG;
        case KN_LOG_INFO:  return SDL_LOG_PRIORITY_INFO;
        case KN_LOG_WARN:  return SDL_LOG_PRIORITY_WARN;
        case KN_LOG_ERROR: return SDL_LOG_PRIORITY_ERROR;
    }
    return SDL_LOG_PRIORITY_INFO;
}

void kn_log_init(KnLogLevel level) {
    SDL_SetLogOutputFunction(kn_log_output, NULL);
    SDL_SetLogPriorities(to_sdl_priority(level));
}
