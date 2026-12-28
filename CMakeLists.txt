cmake_minimum_required(VERSION 3.21)
project(karna LANGUAGES C)

if(NOT TARGET SDL3::SDL3)
    find_package(SDL3 3.2 CONFIG REQUIRED)
endif()

file(GLOB_RECURSE KARNA_SOURCES CONFIGURE_DEPENDS "src/*.c")
add_library(karna STATIC ${KARNA_SOURCES})
target_compile_features(karna PUBLIC c_std_17)
set_target_properties(karna PROPERTIES C_EXTENSIONS OFF)
target_include_directories(karna PUBLIC include)
target_link_libraries(karna PUBLIC SDL3::SDL3)

if(PROJECT_IS_TOP_LEVEL)
    add_executable(demo examples/demo.c)
    target_link_libraries(demo PRIVATE karna)
    add_custom_target(run COMMAND demo DEPENDS demo USES_TERMINAL)
endif()
