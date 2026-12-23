# scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
# Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
# Engine addition: https://github.com/Draiget/scfa-re/issues/827
#
# Finds the Xcode whose compiler is the pinned one, the row `MACOS clang` of cmake/settings/tools.cmake. A Mac can have
# several, and the active one is often the newest, whose compiler may give the simulation other results.
#
#   scfa_use_xcode(<version>)               this CMake and what it starts use an Xcode with Apple clang <version>: the
#                                           active one, else the newest that has it. Without one nothing changes
#   scfa_find_xcode(<out> <others> <version>)   the developer folder of that newest one, "" without one, and the others
#                                           with their versions, for people
#
# Which one is active stays as it is: that is a setting of the whole computer, and needs an administrator.

cmake_policy(VERSION 3.25) # `cmake -P` has no project that says so, and functions keep the policies of their file

# Sets <out> to the version of the Apple clang in the developer folder <folder>, and with "" to that of the active one.
function(_scfa_apple_clang out folder)
  set(where "")
  if(folder)
    set(where "DEVELOPER_DIR=${folder}")
  endif()
  # Without SDKROOT: one that another tool left in the environment can name another Xcode's SDK.
  execute_process(COMMAND "${CMAKE_COMMAND}" -E env --unset=SDKROOT ${where} xcrun clang --version
    OUTPUT_VARIABLE banner ERROR_QUIET)
  set(${out} "" PARENT_SCOPE)
  if(banner MATCHES "Apple clang version ([0-9.]+)")
    set(${out} "${CMAKE_MATCH_1}" PARENT_SCOPE)
  endif()
endfunction()

function(scfa_find_xcode out others version)
  file(GLOB folders "/Applications/Xcode*.app/Contents/Developer")
  list(SORT folders COMPARE NATURAL ORDER DESCENDING)
  set(seen "")
  foreach(folder IN LISTS folders ITEMS /Library/Developer/CommandLineTools)
    _scfa_apple_clang(has "${folder}")
    if(has STREQUAL version)
      set(${out} "${folder}" PARENT_SCOPE)
      return()
    elseif(has)
      string(REPLACE "/Contents/Developer" "" name "${folder}")
      list(APPEND seen "${name} has ${has}")
    endif()
  endforeach()
  list(JOIN seen ", " seen)
  set(${out} "" PARENT_SCOPE)
  set(${others} "${seen}" PARENT_SCOPE)
endfunction()

function(scfa_use_xcode version)
  _scfa_apple_clang(active "")
  if(active STREQUAL version)
    return()
  endif()
  scfa_find_xcode(folder others "${version}")
  if(folder)
    set(ENV{DEVELOPER_DIR} "${folder}")
    message(NOTICE "NOTE: This build uses ${folder}: the active Xcode has Apple clang ${active}, and the game's is ${version}.")
  endif()
endfunction()
