cmake_minimum_required(VERSION 3.0)
project(ed25519)

add_library(ed25519 INTERFACE)

target_include_directories(ed25519 INTERFACE ${CMAKE_CURRENT_LIST_DIR})
target_sources(ed25519 INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/fe.c
        ${CMAKE_CURRENT_LIST_DIR}/ge.c
        ${CMAKE_CURRENT_LIST_DIR}/sc.c
        ${CMAKE_CURRENT_LIST_DIR}/sha512.c
        ${CMAKE_CURRENT_LIST_DIR}/verify.c
)
