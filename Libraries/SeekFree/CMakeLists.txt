cmake_minimum_required(VERSION 3.22)

set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

file(GLOB_RECURSE TI_DL_SRCS CONFIGURE_DEPENDS
    "${ROOT}/../sdk/ti/driverlib/*.c"
)

file(GLOB ZF_COMMON_SRCS CONFIGURE_DEPENDS
    "${ROOT}/zf_common/*.c"
)
list(FILTER ZF_COMMON_SRCS EXCLUDE REGEX ".*zf_common_debug\\.c$")

file(GLOB ZF_DRIVER_SRCS CONFIGURE_DEPENDS
    "${ROOT}/zf_driver/*.c"
)

add_library(SeekFree OBJECT)
target_sources(SeekFree PRIVATE
    ${TI_DL_SRCS}
    ${ZF_COMMON_SRCS}
    ${ZF_DRIVER_SRCS}
    "${CMAKE_CURRENT_SOURCE_DIR}/debug_stubs.c"
    "${ROOT}/../sdk/ti_config/ti_msp_dl_config.c"
)

target_include_directories(SeekFree PUBLIC
    "${ROOT}/../sdk"
    "${ROOT}/../sdk/ti_config"
    "${ROOT}/zf_common"
    "${ROOT}/zf_driver"
    "${ROOT}/zf_device"
    "${ROOT}/zf_components"
)

target_link_libraries(SeekFree PUBLIC CMSIS FreeRTOS)

target_compile_options(SeekFree PRIVATE -w)
