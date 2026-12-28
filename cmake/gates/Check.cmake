# Runs one check of a pull request: builds scfa_gates (cmake/gates/Gates.cpp) on its own, in seconds and without any
# other part of the game, and starts it. The workflows and `scfa check` run the same line.
#
#   cmake -P cmake/gates/Check.cmake platform-macros [<base> <head> | <file>]   the lines that <head> adds, or all
#   cmake -P cmake/gates/Check.cmake shared-fields [<base> <head> | <file>]
#   cmake -P cmake/gates/Check.cmake license-line [<file>]
#   cmake -P cmake/gates/Check.cmake faf-game
#
# A <file> goes by its path from the root. The header of each check says what it refuses, and why.

# Engine addition: https://github.com/Draiget/scfa-re/issues/941
include("${CMAKE_CURRENT_LIST_DIR}/../ScfaPolicy.cmake" NO_POLICY_SCOPE)
include("${CMAKE_CURRENT_LIST_DIR}/../ScfaNetwork.cmake")

get_filename_component(ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
set(BUILD "${ROOT}/build/gates-tool")

# FAF's branches whose game people play or are about to, and where their version stands.
set(FAF_BRANCHES develop deploy/fafdevelop deploy/fafbeta deploy/faf)
set(FAF_FILE "https://raw.githubusercontent.com/FAForever/fa/<branch>/mod_info.lua")

# The words after this script's name.
set(words "")
set(own FALSE)
math(EXPR last "${CMAKE_ARGC} - 1")
foreach(at RANGE ${last})
  if(own)
    list(APPEND words "${CMAKE_ARGV${at}}")
  elseif("${CMAKE_ARGV${at}}" MATCHES "(^|[/\\])Check\\.cmake$")
    set(own TRUE)
  endif()
endforeach()
list(POP_FRONT words check)
list(LENGTH words count)

set(options "root=${ROOT}")
if("${check}" MATCHES "^(platform-macros|shared-fields)$" AND count EQUAL 2)
  list(GET words 0 base)
  list(GET words 1 head)
  list(APPEND options "base=${base}" "head=${head}")
elseif("${check}" MATCHES "^(platform-macros|shared-fields|license-line)$" AND count LESS 2)
  if(count)
    file(TO_CMAKE_PATH "${words}" file)
    list(APPEND options "file=${file}")
  endif()
elseif(NOT "${check}" STREQUAL "faf-game" OR count)
  message(FATAL_ERROR "There is no check '${check}' with ${count} words. This file's first lines list them.")
endif()

# One at a time: two of `scfa check` may need the program at once.
file(MAKE_DIRECTORY "${BUILD}")
file(LOCK "${BUILD}/lock" RESULT_VARIABLE why)
if(why)
  message(FATAL_ERROR "${BUILD}/lock: ${why}")
endif()

# The program. Its build does nothing when no source of it changed, and says something only when it fails.
if(CMAKE_HOST_WIN32)
  set(toolchain clang-cl-x64)
  set(program "${BUILD}/scfa_gates.exe")
elseif(CMAKE_HOST_APPLE)
  set(toolchain macos-clang-arm64)
  set(program "${BUILD}/scfa_gates")
else()
  set(toolchain linux-clang-x64)
  set(program "${BUILD}/scfa_gates")
endif()
if(NOT EXISTS "${BUILD}/build.ninja")
  # With the compiler of this computer's builds; one that only runs these checks has none, and any for C++23 will do.
  set(first "")
  foreach(compiler "-DCMAKE_TOOLCHAIN_FILE=${ROOT}/cmake/toolchains/${toolchain}.cmake" -UCMAKE_TOOLCHAIN_FILE)
    execute_process(COMMAND "${CMAKE_COMMAND}" --fresh -S "${ROOT}/cmake/gates" -B "${BUILD}" -G Ninja
      -DCMAKE_BUILD_TYPE=Release "${compiler}" OUTPUT_VARIABLE said ERROR_VARIABLE said RESULT_VARIABLE status)
    if(status EQUAL 0)
      break()
    endif()
    file(REMOVE "${BUILD}/build.ninja")
    if(first STREQUAL "")
      set(first "${said}") # what this computer's builds lack, and how to get it
    endif()
  endforeach()
  if(NOT status EQUAL 0)
    message("${first}\n\nWithout ${toolchain}.cmake:\n${said}")
    message(FATAL_ERROR "cmake/gates was not configured (${status}): it needs the compiler of the game or another for C++23")
  endif()
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${BUILD}"
  OUTPUT_VARIABLE said ERROR_VARIABLE said RESULT_VARIABLE status)
if(NOT status EQUAL 0)
  message("${said}")
  message(FATAL_ERROR "cmake/gates did not build (${status})")
endif()

# Sets <out> to the file that <url> was written to, "" when the server has none there. No digest: the check asks what
# stands there today.
function(get_newest out url file)
  foreach(wait IN LISTS SCFA_WAITS ITEMS "")
    file(DOWNLOAD "${url}" "${file}" INACTIVITY_TIMEOUT ${SCFA_SILENCE} STATUS status LOG log TLS_VERIFY ON)
    list(GET status 0 number)
    if(number EQUAL 0)
      set(${out} "${file}" PARENT_SCOPE)
      return()
    endif()
    if("${log}" MATCHES "HTTP/[0-9.]+ 404")
      set(${out} "" PARENT_SCOPE)
      return()
    endif()
    scfa_passes(passes "${status}" "${log}")
    if(NOT passes OR wait STREQUAL "")
      scfa_download_error(text "${status}")
      message(FATAL_ERROR "${url}: ${text}")
    endif()
    execute_process(COMMAND "${CMAKE_COMMAND}" -E sleep ${wait})
  endforeach()
endfunction()

if(check STREQUAL "faf-game")
  set(rows "")
  foreach(branch IN LISTS FAF_BRANCHES)
    string(REPLACE "<branch>" "${branch}" url "${FAF_FILE}")
    string(REPLACE "/" "-" name "${branch}")
    get_newest(file "${url}" "${BUILD}/faf-${name}.lua")
    string(APPEND rows "${branch}=${file}\n")
  endforeach()
  file(WRITE "${BUILD}/faf-branches.txt" "${rows}end\n")
  list(APPEND options "branches=${BUILD}/faf-branches.txt")
endif()

execute_process(COMMAND "${program}" "${check}" ${options} RESULT_VARIABLE status)
if(NOT status EQUAL 0)
  message(FATAL_ERROR "${check} did not pass (${status})")
endif()
