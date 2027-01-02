# One library per part. Only the adapter that reads from disk links the engine's readers.
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaPolicy.cmake" NO_POLICY_SCOPE)
cmake_minimum_required(VERSION ${_scfa_release})
get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(DesyncDiff LANGUAGES C CXX)
  list(APPEND CMAKE_MODULE_PATH "${root}/cmake")
  include(ScfaPlatform)
  set(SCFA_DEPENDENCIES_DIR "${root}/dependencies")
  set(SCFA_DEPENDENCIES_ONLY zlib)
  include(ScfaDependencies)
  add_library(scfa_codegen INTERFACE)
  add_subdirectory("${root}/cmake/deps/zlib" zlib)
endif()

add_library(desync_lines STATIC "${root}/src/moho/sim/DesyncDumpLine.cpp")
target_include_directories(desync_lines PUBLIC "${root}/src")
target_compile_features(desync_lines PUBLIC cxx_std_23)
target_link_libraries(desync_lines PRIVATE scfa_codegen)

find_package(Threads REQUIRED)
add_library(desync_core STATIC core/Compare.cpp core/Workers.cpp)
target_include_directories(desync_core PUBLIC "${CMAKE_CURRENT_LIST_DIR}")
target_link_libraries(desync_core PUBLIC desync_lines Threads::Threads PRIVATE scfa_codegen)
add_library(desync_ports INTERFACE)
target_link_libraries(desync_ports INTERFACE desync_core)

add_library(desync_reader STATIC
  "${root}/src/moho/sim/DesyncDumpReader.cpp"
  "${root}/src/moho/sim/DesyncDumpArchive.cpp"
  "${root}/src/online/Zip.cpp"
  "${root}/src/online/Json.cpp"
  "${root}/src/scfa/core/memory/MemoryRefusal.cpp")
target_link_libraries(desync_reader PUBLIC desync_lines PRIVATE scfa_zlib scfa_codegen Threads::Threads)

add_library(desync_input STATIC adapters/input/Archive.cpp)
target_link_libraries(desync_input PUBLIC desync_ports PRIVATE desync_reader scfa_codegen)
add_library(desync_report STATIC adapters/report/Text.cpp)
target_link_libraries(desync_report PUBLIC desync_ports PRIVATE scfa_codegen)

# Use the same UTF-8 command line as the replay tool, including Windows paths.
add_library(desync_process STATIC)
if(SCFA_PLATFORM_WINDOWS)
  target_sources(desync_process PRIVATE "${root}/src/platform/windows/ProcessWindows.cpp")
  target_link_libraries(desync_process PRIVATE ole32 shell32)
else()
  target_sources(desync_process PRIVATE "${root}/src/platform/posix/ProcessPosix.cpp")
endif()
target_compile_features(desync_process PUBLIC cxx_std_23)
target_include_directories(desync_process PUBLIC "${root}/src")
target_link_libraries(desync_process PRIVATE scfa_codegen)

add_executable(scfa_desync_diff assembly/Main.cpp)
target_link_libraries(scfa_desync_diff PRIVATE desync_input desync_report desync_process scfa_codegen)
set(desync_targets desync_lines desync_core desync_reader desync_input desync_report desync_process scfa_desync_diff)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    foreach(target IN LISTS desync_targets)
      target_compile_options(${target} PRIVATE /EHsc /W4 /utf-8)
      target_compile_definitions(${target} PRIVATE _CRT_SECURE_NO_WARNINGS UNICODE _UNICODE)
    endforeach()
  endif()
else()
  scfa_ours(${desync_targets})
endif()
