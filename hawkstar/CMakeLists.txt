cmake_minimum_required(VERSION 3.25.0)

set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/application.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/application.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/block.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/block.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/sdl_main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stage_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stage_map.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/types.hpp
)

add_subdirectory(ecs)
add_subdirectory(components)
add_subdirectory(systems)

add_executable(hawkstar ${SOURCES})

set_target_properties(hawkstar PROPERTIES
    CXX_STANDARD 11
    C_STANDARD 11
)

target_compile_definitions(hawkstar PRIVATE
    SDL_MAIN_USE_CALLBACKS
)

target_compile_options(hawkstar PRIVATE
    -Werror
    -Wall
    -Wextra
    -Wpedantic
)

target_include_directories(hawkstar PRIVATE
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>
)

target_link_libraries(hawkstar
    PRIVATE
        blessed
        ecs
        SDL3_image::SDL3_image
        SDL3_ttf::SDL3_ttf
        SDL3_mixer::SDL3_mixer
        SDL3::SDL3
)
