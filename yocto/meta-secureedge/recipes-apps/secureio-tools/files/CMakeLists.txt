cmake_minimum_required(VERSION 3.16)
project(secureio-tools C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)

add_library(secureio_common STATIC secureio_common.c)
target_include_directories(secureio_common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(secureioctl secureioctl.c)
target_include_directories(secureioctl PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(secureioctl PRIVATE secureio_common)

add_executable(sensor_ingest sensor_ingest.cpp)
target_include_directories(sensor_ingest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(sensor_ingest PRIVATE secureio_common)

add_executable(telemetry_bridge telemetry_bridge.cpp)
target_include_directories(telemetry_bridge PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(telemetry_bridge PRIVATE secureio_common)

install(TARGETS secureioctl sensor_ingest telemetry_bridge RUNTIME DESTINATION bin)
install(FILES include/secureio_uapi.h DESTINATION include)
