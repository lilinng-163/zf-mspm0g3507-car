cmake_minimum_required(VERSION 3.22)

add_library(CMSIS INTERFACE)

target_include_directories(CMSIS INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/Core/Include"
)
