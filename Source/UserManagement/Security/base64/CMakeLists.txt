cmake_minimum_required(VERSION 3.0)
project(base64)

add_library(base64 INTERFACE)

target_include_directories(base64 INTERFACE ${CMAKE_CURRENT_LIST_DIR})
target_sources(base64 INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/base64.h
        ${CMAKE_CURRENT_LIST_DIR}/base64.cpp)
