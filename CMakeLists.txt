cmake_minimum_required(VERSION 3.16)

# The version lives here and nowhere else. /health, --version and the log read it.
project(regservice VERSION 1.0.0 LANGUAGES CXX)

include(cmake/CompilerCheck.cmake)
include(cmake/Warnings.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

find_package(Threads REQUIRED)

# Folders the program uses by default. --data-dir changes the data folder.
set(REGSERVICE_DATA_DIR "${CMAKE_SOURCE_DIR}/data")
set(REGSERVICE_SCENARIO_DIR "${CMAKE_SOURCE_DIR}/scenarios")
set(REGSERVICE_LOG_DIR "${CMAKE_SOURCE_DIR}/logs")
configure_file(cmake/version.h.in "${CMAKE_BINARY_DIR}/generated/version.h" @ONLY)
configure_file(cmake/build_info.h.in "${CMAKE_BINARY_DIR}/generated/build_info.h" @ONLY)

# Everything except main.cpp goes in this library, so the tests can link it.
add_library(regservice_lib STATIC)
target_include_directories(regservice_lib PUBLIC
  "${CMAKE_SOURCE_DIR}/src"
  "${CMAKE_BINARY_DIR}/generated")
target_include_directories(regservice_lib SYSTEM PUBLIC "${CMAKE_SOURCE_DIR}/vendor")
target_link_libraries(regservice_lib PUBLIC Threads::Threads)
if(WIN32)
  target_link_libraries(regservice_lib PUBLIC ws2_32)
  target_compile_definitions(regservice_lib PUBLIC
    _CRT_SECURE_NO_WARNINGS NOMINMAX WIN32_LEAN_AND_MEAN)
endif()
regservice_set_warnings(regservice_lib)

# Each folder lists its own files.
add_subdirectory(src)
add_subdirectory(src/core)
add_subdirectory(src/legacy)
add_subdirectory(src/legacy_bridge)
add_subdirectory(src/api)

add_executable(regservice src/main.cpp)
target_link_libraries(regservice PRIVATE regservice_lib)
regservice_set_warnings(regservice)

enable_testing()
add_subdirectory(tests)
