cmake_minimum_required(VERSION 3.22)

file(GLOB_RECURSE SRCS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(device_output OBJECT)
target_sources(device_output PRIVATE ${SRCS})
target_include_directories(device_output PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/inc")
target_link_libraries(device_output PUBLIC middleware SeekFree FreeRTOS CMSIS)
