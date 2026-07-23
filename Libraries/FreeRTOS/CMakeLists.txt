cmake_minimum_required(VERSION 3.22)

file(GLOB FREERTOS_SRCS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.c"
)

set(FREERTOS_PORT_SRCS
    "${CMAKE_CURRENT_SOURCE_DIR}/Portable/port.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Portable/portasm.c"
)

set(FREERTOS_HEAP_SRC
    "${CMAKE_CURRENT_SOURCE_DIR}/MemMang/heap_4.c"
)

add_library(FreeRTOS OBJECT)
target_sources(FreeRTOS PRIVATE
    ${FREERTOS_SRCS}
    ${FREERTOS_PORT_SRCS}
    ${FREERTOS_HEAP_SRC}
)

target_include_directories(FreeRTOS PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Include"
    "${CMAKE_CURRENT_SOURCE_DIR}/Portable"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_options(FreeRTOS PRIVATE -w)
