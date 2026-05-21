cmake_minimum_required(VERSION 3.16)
project(secureio_tools C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)

include(CTest)
enable_testing()

add_library(secureio_common STATIC
    src/secureio_common.c
)

target_include_directories(secureio_common PUBLIC include)

add_executable(secureioctl src/secureioctl.c)
target_link_libraries(secureioctl PRIVATE secureio_common)

target_include_directories(secureioctl PRIVATE include)

add_executable(sensor_ingest src/sensor_ingest.cpp)
target_link_libraries(sensor_ingest PRIVATE secureio_common)
target_include_directories(sensor_ingest PRIVATE include)

add_executable(telemetry_bridge src/telemetry_bridge.cpp)
target_link_libraries(telemetry_bridge PRIVATE secureio_common)
target_include_directories(telemetry_bridge PRIVATE include)

add_executable(test_secureio_common tests/test_secureio_common.c)
target_link_libraries(test_secureio_common PRIVATE secureio_common)
target_include_directories(test_secureio_common PRIVATE include)

add_test(NAME secureio_common_test COMMAND test_secureio_common)
