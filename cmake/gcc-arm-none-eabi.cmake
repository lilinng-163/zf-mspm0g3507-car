# Target system
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Toolchain prefix
set(cross_compile_prefix arm-none-eabi-)
set(CMAKE_C_COMPILER ${cross_compile_prefix}gcc)
set(CMAKE_CXX_COMPILER ${cross_compile_prefix}g++)
set(CMAKE_ASM_COMPILER ${cross_compile_prefix}gcc)
set(CMAKE_AR ${cross_compile_prefix}ar)
set(CMAKE_OBJCOPY ${cross_compile_prefix}objcopy)
set(CMAKE_SIZE ${cross_compile_prefix}size)
set(CMAKE_OBJDUMP ${cross_compile_prefix}objdump)

# MSPM0G3507 Cortex-M0+ architecture flags
set(CPU_OPTIONS -mcpu=cortex-m0plus -mthumb -mfloat-abi=soft CACHE INTERNAL "CPU compile options")

# Apply to all compile commands
add_compile_options(${CPU_OPTIONS} -ffunction-sections -fdata-sections -fno-common)
add_link_options(${CPU_OPTIONS} -Wl,-gc-sections,--print-memory-usage)

# C++ standard library fix (newlib nano + -fno-exceptions + C++17)
add_compile_options(
    $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
    $<$<COMPILE_LANGUAGE:CXX>:-D_NOTHROW=>
    $<$<COMPILE_LANGUAGE:CXX>:-Wno-register>
)

