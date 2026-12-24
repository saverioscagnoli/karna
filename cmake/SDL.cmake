# A parent project can supply its own SDL target, including an SDK-specific port.
if(TARGET SDL3::SDL3)
    return()
endif()

set(KARNA_SDL_SOURCE "" CACHE PATH "Local SDL3 source checkout")
option(KARNA_USE_SYSTEM_SDL "Find SDL3 instead of downloading it" ON)

if(KARNA_SDL_SOURCE)
    add_subdirectory("${KARNA_SDL_SOURCE}" "${CMAKE_CURRENT_BINARY_DIR}/sdl" EXCLUDE_FROM_ALL)
elseif(KARNA_USE_SYSTEM_SDL)
    find_package(SDL3 3.2 CONFIG REQUIRED)
else()
    include(FetchContent)
    FetchContent_Declare(SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.2.10
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(SDL3)
endif()
