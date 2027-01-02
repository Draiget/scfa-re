# scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
# Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#
# Builds the tests of architecture-guard on their own, without any part of the game, and runs them.
#
#   cmake -P tests/architecture-guard/RunTests.cmake

include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaPolicy.cmake" NO_POLICY_SCOPE)
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaSmallTool.cmake")

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
set(build "${root}/build/architecture-guard-tests")
scfa_small_tool(program scfa_architecture_guard_tests tests/architecture-guard "${build}")
execute_process(COMMAND "${CMAKE_CTEST_COMMAND}" --test-dir "${build}" --show-only=json-v1
  OUTPUT_VARIABLE known COMMAND_ERROR_IS_FATAL ANY)
foreach(test architecture-guard architecture-guard-no-case architecture-guard-skipped-case
    architecture-guard-forbidden-calls)
  if(NOT known MATCHES "\"name\" : \"${test}\"") # one that is gone would fail nothing
    message(FATAL_ERROR "The build has no test ${test}")
  endif()
endforeach()

# A test that is deleted, or whose file nobody compiles any more, fails nothing either.
set(list "${CMAKE_CURRENT_LIST_DIR}/cases.txt")
file(STRINGS "${list}" listed REGEX "^[^#]")
execute_process(COMMAND "${program}" --gtest_list_tests OUTPUT_VARIABLE lines COMMAND_ERROR_IS_FATAL ANY)
string(REGEX MATCHALL "[^\r\n]+" lines "${lines}")
set(cases "")
foreach(line IN LISTS lines)
  if(line MATCHES "^([A-Za-z0-9_]+[.])")
    set(suite "${CMAKE_MATCH_1}")
  elseif(line MATCHES "^  ([A-Za-z0-9_]+)")
    list(APPEND cases "${suite}${CMAKE_MATCH_1}")
  endif()
endforeach()
set(gone "${listed}")
list(REMOVE_ITEM gone ${cases})
set(unlisted "${cases}")
list(REMOVE_ITEM unlisted ${listed})
if(gone OR unlisted OR NOT listed)
  list(JOIN gone "\n  " gone)
  list(JOIN unlisted "\n  " unlisted)
  message(FATAL_ERROR "${list} says other tests than the program has.\n"
    "These it lists, and they are gone. Take a line away only together with the promise that the test holds:\n  ${gone}\n"
    "These are there, and it does not list them:\n  ${unlisted}")
endif()
execute_process(COMMAND "${CMAKE_CTEST_COMMAND}" --test-dir "${build}" --output-on-failure --no-tests=error
  COMMAND_ERROR_IS_FATAL ANY)
