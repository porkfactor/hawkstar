cmake_minimum_required(VERSION 3.10.0)

list(APPEND SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/movement.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/movement.hpp
)

set(SOURCES ${SOURCES} PARENT_SCOPE)