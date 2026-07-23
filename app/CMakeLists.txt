cmake_minimum_required(VERSION 3.22)

file(GLOB_RECURSE APP_SRCS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(app OBJECT)
target_sources(app PRIVATE ${APP_SRCS})
target_include_directories(app PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/inc")
target_link_libraries(app PUBLIC device_input device_output middleware SeekFree FreeRTOS CMSIS)
target_compile_definitions(app PUBLIC COMPATIBLE_WITH_OLDER_VERSIONS)
