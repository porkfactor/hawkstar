cmake_minimum_required(VERSION 3.10.0)

list(APPEND SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/player.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/player.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/rigid_body.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/rigid_body.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/sprite.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/sprite.hpp
)

set(SOURCES ${SOURCES} PARENT_SCOPE)