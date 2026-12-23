# scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
# Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
# Engine addition: https://github.com/Draiget/scfa-re/issues/610
#
# Configures each preset of this system, also those of the tests, the coverage and the profiles, and looks whether the
# engine has its settings there (cmake/ScfaCheckSettings.cmake). It compiles nothing, so it takes minutes. A new preset
# is found by its name.
#
#   cmake -DWORK=<folder> [-DANDROID=ON] -P cmake/ScfaCheckPresets.cmake
#
# ANDROID=ON: the presets for Android, which every system can build, instead of this system's.

cmake_minimum_required(VERSION 3.25)

get_filename_component(ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
if(NOT WORK)
  message(FATAL_ERROR "-DWORK=<folder> is missing: the build folders go there")
endif()
if(ANDROID)
  set(names "^(release-)?android-")
elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
  set(names "^(clang|(release-)?windows)-")
elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin")
  set(names "^(release-)?macos-")
else()
  set(names "^(release-)?linux-")
endif()

file(READ "${ROOT}/CMakePresets.json" json)
string(JSON count LENGTH "${json}" configurePresets)
math(EXPR last "${count} - 1")
set(presets "")
foreach(index RANGE ${last})
  string(JSON name GET "${json}" configurePresets ${index} name)
  string(JSON hidden ERROR_VARIABLE none GET "${json}" configurePresets ${index} hidden)
  if(name MATCHES "${names}" AND NOT hidden STREQUAL "ON")
    list(APPEND presets "${name}")
  endif()
endforeach()
if(NOT presets)
  message(FATAL_ERROR "CMakePresets.json has no preset whose name matches ${names}")
endif()

set(wrong "")
foreach(preset IN LISTS presets)
  message(STATUS "${preset}")
  execute_process(COMMAND "${CMAKE_COMMAND}" --preset "${preset}" -B "${WORK}/${preset}"
    WORKING_DIRECTORY "${ROOT}" RESULT_VARIABLE status)
  if(status EQUAL 0)
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${WORK}/${preset}" --target engine_check
      WORKING_DIRECTORY "${ROOT}" RESULT_VARIABLE status)
  endif()
  if(NOT status EQUAL 0)
    list(APPEND wrong "${preset}")
  endif()
endforeach()
if(wrong)
  list(JOIN wrong ", " wrong)
  message(FATAL_ERROR "Not as it should be: ${wrong}. The reason stands above, at each.")
endif()
list(JOIN presets ", " presets)
message(STATUS "Right: ${presets}")
