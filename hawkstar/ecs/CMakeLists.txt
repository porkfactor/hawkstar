cmake_minimum_required(VERSION 3.10.0)

add_library(ecs INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/archetype.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/component.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/engine.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/entity.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/identity_generator.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/object_pool.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/system.hpp
)

target_include_directories(ecs INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)