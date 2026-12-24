cmake_minimum_required(VERSION 3.25)
project(karna VERSION 0.1.0 LANGUAGES C)

option(KARNA_BUILD_EXAMPLES "Build the SDL demo" ${PROJECT_IS_TOP_LEVEL})
option(KARNA_BUILD_TESTS "Run the demo headlessly with CTest" ${PROJECT_IS_TOP_LEVEL})
option(KARNA_SANITIZE "Use AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

include(cmake/SDL.cmake)

add_library(karna STATIC
    src/app.c
    src/clock.c
    src/window.c
    src/stb.c
)
add_library(karna::karna ALIAS karna)
target_include_directories(karna PUBLIC include)
target_compile_features(karna PUBLIC c_std_11)
target_link_libraries(karna PUBLIC SDL3::SDL3)
set_target_properties(karna PROPERTIES POSITION_INDEPENDENT_CODE ON C_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(karna PRIVATE /W4)
else()
    target_compile_options(karna PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()

if(KARNA_SANITIZE)
    if(MSVC OR NOT CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
        message(FATAL_ERROR "KARNA_SANITIZE requires GCC or Clang with GNU-style flags")
    endif()
    target_compile_options(karna PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(karna PUBLIC -fsanitize=address,undefined)
endif()

if(KARNA_BUILD_EXAMPLES)
    if(ANDROID)
        add_library(hello_world SHARED examples/main.c)
        set_target_properties(hello_world PROPERTIES OUTPUT_NAME main)
    else()
        add_executable(hello_world MACOSX_BUNDLE examples/main.c)
    endif()
    target_link_libraries(hello_world PRIVATE karna::karna SDL3::SDL3)
    if(WIN32 AND TARGET SDL3::SDL3-shared)
        add_custom_command(TARGET hello_world POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:SDL3::SDL3-shared>" "$<TARGET_FILE_DIR:hello_world>"
            VERBATIM)
    endif()
    if(KARNA_BUILD_TESTS AND NOT CMAKE_CROSSCOMPILING AND NOT ANDROID)
        enable_testing()
        add_executable(clock_test tests/clock.c)
        target_include_directories(clock_test PRIVATE src)
        target_link_libraries(clock_test PRIVATE karna::karna SDL3::SDL3)
        add_test(NAME clock_test COMMAND clock_test)
        add_executable(app_events tests/app_events.c)
        target_include_directories(app_events PRIVATE src)
        target_link_libraries(app_events PRIVATE karna::karna SDL3::SDL3)
        add_test(NAME app_events COMMAND app_events)
        set_tests_properties(app_events PROPERTIES TIMEOUT 10)
    endif()
endif()
