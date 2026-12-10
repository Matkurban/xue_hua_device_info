# The Flutter tooling requires that developers have a version of Visual Studio
# installed that includes CMake 3.14 or later. You should not increase this
# version, as doing so will cause the plugin to fail to compile for some
# customers of the plugin.
cmake_minimum_required(VERSION 3.14)

# Project-level configuration.
set(PROJECT_NAME "xue_hua_device_info")
project(${PROJECT_NAME} LANGUAGES CXX)

# Explicitly opt in to modern CMake behaviors to avoid warnings with recent
# versions of CMake.
cmake_policy(VERSION 3.14...3.25)

# This value is used when generating builds using this plugin, so it must
# not be changed
set(PLUGIN_NAME "xue_hua_device_info_plugin")

# Any new source files that you add to the plugin should be added here.
list(APPEND PLUGIN_SOURCES
  "messages.g.cpp"
  "messages.g.h"
  "xue_hua_device_info_plugin.cpp"
  "xue_hua_device_info_plugin.h"
  "models/adapter_kind.h"
  "models/adapter_kind_result.h"
  "models/network_candidate.h"
  "models/network_selection.h"
  "models/scored_network_candidate.h"
  "helpers/string_utils.cpp"
  "helpers/string_utils.h"
  "helpers/network_selector.cpp"
  "helpers/network_selector.h"
  "helpers/storage_helper.cpp"
  "helpers/storage_helper.h"
  "collectors/device_info_collector.cpp"
  "collectors/device_info_collector.h"
  "collectors/battery_info_collector.cpp"
  "collectors/battery_info_collector.h"
  "collectors/network_info_collector.cpp"
  "collectors/network_info_collector.h"
  "collectors/storage_info_collector.cpp"
  "collectors/storage_info_collector.h"
  "collectors/display_info_collector.cpp"
  "collectors/display_info_collector.h"
)

if(MSVC)
  set_source_files_properties("messages.g.cpp" PROPERTIES COMPILE_OPTIONS "/wd4100")
else()
  set_source_files_properties("messages.g.cpp" PROPERTIES COMPILE_OPTIONS "-Wno-unused-parameter")
endif()

# Define the plugin library target. Its name must not be changed (see comment
# on PLUGIN_NAME above).
add_library(${PLUGIN_NAME} SHARED
  "include/xue_hua_device_info/xue_hua_device_info_plugin_c_api.h"
  "xue_hua_device_info_plugin_c_api.cpp"
  ${PLUGIN_SOURCES}
)

# Apply a standard set of build settings that are configured in the
# application-level CMakeLists.txt. This can be removed for plugins that want
# full control over build settings.
apply_standard_settings(${PLUGIN_NAME})

# Symbols are hidden by default to reduce the chance of accidental conflicts
# between plugins. This should not be removed; any symbols that should be
# exported should be explicitly exported with the FLUTTER_PLUGIN_EXPORT macro.
set_target_properties(${PLUGIN_NAME} PROPERTIES
  CXX_VISIBILITY_PRESET hidden)
target_compile_definitions(${PLUGIN_NAME} PRIVATE
  FLUTTER_PLUGIN_IMPL
  WIN32_LEAN_AND_MEAN)
if(MSVC)
  target_compile_options(${PLUGIN_NAME} PRIVATE /W4 /utf-8)
else()
  target_compile_options(${PLUGIN_NAME} PRIVATE -Wall -Wextra -Werror)
endif()

# Source include directories and library dependencies. Add any plugin-specific
# dependencies here.
target_include_directories(${PLUGIN_NAME}
  INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(${PLUGIN_NAME} PRIVATE flutter flutter_wrapper_plugin)
target_link_libraries(${PLUGIN_NAME} PRIVATE iphlpapi ws2_32)

# List of absolute paths to libraries that should be bundled with the plugin.
# This list could contain prebuilt libraries, or libraries created by an
# external build triggered from this build file.
set(xue_hua_device_info_bundled_libraries
  ""
  PARENT_SCOPE
)

# === Tests ===
if (${include_${PROJECT_NAME}_tests})
set(TEST_RUNNER "${PROJECT_NAME}_test")
enable_testing()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/v1.18.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "Disable installation of googletest" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(${TEST_RUNNER}
  test/xue_hua_device_info_plugin_test.cpp
  test/device_info_helpers_test.cpp
  ${PLUGIN_SOURCES}
)
apply_standard_settings(${TEST_RUNNER})
target_compile_definitions(${TEST_RUNNER} PRIVATE WIN32_LEAN_AND_MEAN)
if(MSVC)
  target_compile_options(${TEST_RUNNER} PRIVATE /W4 /utf-8)
else()
  target_compile_options(${TEST_RUNNER} PRIVATE -Wall -Wextra -Werror)
endif()
target_include_directories(${TEST_RUNNER} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(${TEST_RUNNER} PRIVATE flutter_wrapper_plugin)
target_link_libraries(${TEST_RUNNER} PRIVATE iphlpapi ws2_32)
target_link_libraries(${TEST_RUNNER} PRIVATE gtest_main gmock)
add_custom_command(TARGET ${TEST_RUNNER} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
  "${FLUTTER_LIBRARY}" $<TARGET_FILE_DIR:${TEST_RUNNER}>
)

include(GoogleTest)
gtest_discover_tests(${TEST_RUNNER})
endif()
