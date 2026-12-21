# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.20.0)

add_library(
  cs_common STATIC
  antenna.c
  ble_callbacks.c
  ble_scanning.c
  cs_initiator.c
  cs_diagnostics.c
  cs_recovery.c
  cs_step_parse.c
  cs_timing.c
  cs_watchdog.c
  subevent.c
  addr_utils.c)
target_include_directories(cs_common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(cs_common PRIVATE zephyr_interface)
# Generate Zephyr headers before compiling this library to avoid parallel build
# failures.
add_dependencies(cs_common zephyr_generated_headers)
target_compile_options(
  cs_common PRIVATE $<$<C_COMPILER_ID:GNU>:-Werror=incompatible-pointer-types>)
