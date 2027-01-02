# scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
# Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
# Engine addition: https://github.com/Draiget/scfa-re/issues/1498
include_guard(GLOBAL)
include("${CMAKE_CURRENT_LIST_DIR}/ScfaPolicy.cmake" NO_POLICY_SCOPE)

# scfa_host_processor(<variable>)
#   The processor of this computer as the presets name it: x64 or arm64. One that they do not know is CMake's name in small letters.
function(scfa_host_processor out)
  cmake_host_system_information(RESULT processor QUERY OS_PLATFORM)
  string(TOLOWER "${processor}" processor) # Windows writes AMD64
  string(REGEX REPLACE "^(x86_64|amd64)$" "x64" processor "${processor}")
  string(REGEX REPLACE "^aarch64$" "arm64" processor "${processor}")
  set(${out} "${processor}" PARENT_SCOPE)
endfunction()
