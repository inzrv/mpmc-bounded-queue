cmake_minimum_required(VERSION 3.20)

project(pc_queue
  VERSION 0.1.0
  LANGUAGES CXX
)

# -----------------------
# Options
# -----------------------
option(PC_ENABLE_SANITIZERS "Enable ASan/UBSan in Debug-like builds" OFF)

# Default build type (single-config generators)
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -----------------------
# Common library target (header-only)
# -----------------------
add_library(pc INTERFACE)
target_include_directories(pc INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Helpful warnings
if (MSVC)
  target_compile_options(pc INTERFACE /W4 /permissive-)
else()
  target_compile_options(pc INTERFACE -Wall -Wextra -Wpedantic)
endif()

# -----------------------
# Sanitizers (Clang/GCC)
# -----------------------
function(pc_enable_sanitizers target_name)
  if (NOT PC_ENABLE_SANITIZERS)
    return()
  endif()

  if (MSVC)
    message(WARNING "Sanitizers are not enabled for MSVC in this template.")
    return()
  endif()

  target_compile_options(${target_name} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(${target_name} PRIVATE -fsanitize=address,undefined)
endfunction()

# -----------------------
# Demo executable
# -----------------------
add_executable(pc_demo
  src/main.cpp
)
target_link_libraries(pc_demo PRIVATE pc)
pc_enable_sanitizers(pc_demo)

# -----------------------
# Bench executable (optional)
# -----------------------
file(GLOB PC_BENCH_SOURCES CONFIGURE_DEPENDS bench/*.cpp)
if(PC_BENCH_SOURCES)
  add_executable(pc_bench ${PC_BENCH_SOURCES})
  target_link_libraries(pc_bench PRIVATE pc)
  # Typically bench is Release-ish
  if (NOT MSVC)
    target_compile_options(pc_bench PRIVATE -O3)
  endif()
  pc_enable_sanitizers(pc_bench)
endif()

# -----------------------
# Tests: GoogleTest
# -----------------------
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # harmless on non-MSVC
add_subdirectory(external/googletest)

enable_testing()
include(GoogleTest)

file(GLOB PC_TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
if(NOT PC_TEST_SOURCES)
  message(STATUS "No tests found in /tests (skipping pc_tests target).")
else()
  add_executable(pc_tests ${PC_TEST_SOURCES})
  target_link_libraries(pc_tests PRIVATE pc GTest::gtest_main)
  pc_enable_sanitizers(pc_tests)

  gtest_discover_tests(pc_tests)
endif()