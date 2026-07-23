cmake_minimum_required(VERSION 3.22)

file(GLOB_RECURSE SRCS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(middleware OBJECT)
target_sources(middleware PRIVATE ${SRCS})
target_include_directories(middleware PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/inc")
target_link_libraries(middleware PUBLIC SeekFree FreeRTOS CMSIS)
