cmake_minimum_required(VERSION 3.22)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

get_filename_component(PRJ_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
project(${PRJ_NAME} C CXX ASM)
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

enable_language(C CXX ASM)

add_compile_definitions(DeviceFamily_MSPM0G350X CPUCLK_FREQ=80000000)

if("${CMAKE_BUILD_TYPE}" STREQUAL "Release")
    add_compile_options(-Ofast)
elseif("${CMAKE_BUILD_TYPE}" STREQUAL "RelWithDebInfo")
    add_compile_options(-Ofast -g)
elseif("${CMAKE_BUILD_TYPE}" STREQUAL "MinSizeRel")
    add_compile_options(-Os)
elseif("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
    add_compile_options(-Og -g)
else()
    add_compile_options(-Og -g)
endif()

add_executable(${PROJECT_NAME}.elf)

target_sources(${PROJECT_NAME}.elf PRIVATE
    "${CMAKE_SOURCE_DIR}/startup/startup_mspm0g350x_gcc.c"
)

set(LINKER_SCRIPT "${CMAKE_SOURCE_DIR}/linker/mspm0g3507.ld")
target_sources(${PROJECT_NAME}.elf PRIVATE ${LINKER_SCRIPT})

target_link_options(${PROJECT_NAME}.elf PRIVATE
    -T ${LINKER_SCRIPT}
    -Wl,-Map=${PROJECT_BINARY_DIR}/${PROJECT_NAME}.map
    -specs=nano.specs
    -specs=nosys.specs
    -Wl,-u,_printf_float
)

add_subdirectory(Libraries)
add_subdirectory(middleware)
add_subdirectory(Device/input)
add_subdirectory(Device/output)
add_subdirectory(app)

target_link_libraries(${PROJECT_NAME}.elf
    app
    device_input
    device_output
    middleware
    SeekFree
    FreeRTOS
    CMSIS
)

add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}.elf>
    COMMENT "Generating hex/bin and printing memory usage"
)
