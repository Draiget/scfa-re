# Runs one npm command of design/ for the job `design` of check-files.yml, and nothing when the change leaves everything
# alone that the design's checks read: the job then passes at once. `scfa check` runs the same lines.
#
#   cmake -DSTEP=<install|check|build|test> -DBASE=<commit> -P .github/scripts/design.cmake
#   cmake -DPROVE=ON -P .github/scripts/design.cmake
#
# BASE is the commit that the change started from. Everything between it and the files as they are now counts, new files
# and what is not committed too. Without a BASE, or with one that Git does not find, the command runs: a check that is
# left out by mistake says nothing, one too many only takes time.
#
# PROVE=ON makes changes in a repository of its own below build/ and fails when one of them is judged wrongly.

include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaPolicy.cmake" NO_POLICY_SCOPE)

get_filename_component(ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)

# What the design's checks read, and what says how they run. checks/read-design.ts reads the guide's pages.
set(READ design docs/development/design-preview .github/scripts/design.cmake .github/workflows/check-files.yml
  .github/actions/tools cmake/settings/tools.cmake)

set(STEP_install ci --ignore-scripts --no-audit --no-fund)
set(STEP_check run check)
set(STEP_build run build)
set(STEP_test run test)

# Sets <out> to why the command has to run for the change from <base> in the repository <root>, "" when it need not.
function(reason_to_run out root base)
  if("${base}" MATCHES "^0*$")
    set(${out} "no commit is named that the change started from" PARENT_SCOPE)
    return()
  endif()
  execute_process(COMMAND git cat-file -e "${base}^{commit}" WORKING_DIRECTORY "${root}"
    RESULT_VARIABLE status OUTPUT_QUIET ERROR_QUIET)
  if(NOT status EQUAL 0) # a checkout of GitHub has one commit alone
    execute_process(COMMAND git fetch --quiet --no-tags --depth 1 origin "${base}" WORKING_DIRECTORY "${root}"
      OUTPUT_QUIET ERROR_QUIET)
  endif()
  execute_process(COMMAND git diff --name-only "${base}" -- ${READ} WORKING_DIRECTORY "${root}"
    RESULT_VARIABLE status OUTPUT_VARIABLE changed ERROR_VARIABLE error)
  if(NOT status EQUAL 0)
    set(${out} "Git cannot compare with ${base}: ${error}" PARENT_SCOPE)
    return()
  endif()
  execute_process(COMMAND git ls-files --others --exclude-standard -- ${READ} WORKING_DIRECTORY "${root}"
    OUTPUT_VARIABLE new COMMAND_ERROR_IS_FATAL ANY)
  string(STRIP "${changed}${new}" changed)
  set(${out} "${changed}" PARENT_SCOPE)
endfunction()

# ---- The proof ----

if(PROVE)
  set(repository "${ROOT}/build/design-gate")
  file(REMOVE_RECURSE "${repository}")

  function(in_repository out)
    execute_process(COMMAND git -c user.name=scfa-re -c user.email=scfa-re@localhost -c commit.gpgsign=false
      -c core.hooksPath=none ${ARGN} WORKING_DIRECTORY "${repository}"
      OUTPUT_VARIABLE text OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
    set(${out} "${text}" PARENT_SCOPE)
  endfunction()

  # Counts the change <what>, from <base>, as judged wrongly unless the command <runs>, ON or OFF.
  function(expect what runs base)
    reason_to_run(reason "${repository}" "${base}")
    set(judged ON)
    if(reason STREQUAL "")
      set(judged OFF)
    endif()
    if(NOT judged STREQUAL runs)
      message(SEND_ERROR "${what}: the design's command has to run: ${runs}; judged: ${judged}. ${reason}")
    endif()
  endfunction()

  file(WRITE "${repository}/design/part.ts" "1\n")
  file(WRITE "${repository}/src/game.cpp" "1\n")
  in_repository(text init --quiet)
  in_repository(text add .)
  in_repository(text commit --quiet --message first)
  in_repository(first rev-parse HEAD)
  expect("No change" OFF "${first}")
  expect("A branch without a commit before it" ON 0000000000000000000000000000000000000000)
  expect("A run by hand" ON "")
  expect("A commit that Git does not find" ON 1111111111111111111111111111111111111111)

  file(WRITE "${repository}/src/game.cpp" "2\n")
  file(WRITE "${repository}/src/new.cpp" "1\n")
  expect("Another file, not committed" OFF "${first}")
  in_repository(text add .)
  in_repository(text commit --quiet --message second)
  in_repository(second rev-parse HEAD)
  expect("Another file, committed" OFF "${first}")
  # GitHub checks out one commit alone: the one before it is fetched.
  in_repository(text clone --quiet --depth 1 "file://${repository}" one-commit)
  reason_to_run(reason "${repository}/one-commit" "${first}")
  if(NOT reason STREQUAL "")
    message(SEND_ERROR "Another file, in a checkout of one commit: the design's command has to stay out. ${reason}")
  endif()
  file(REMOVE_RECURSE "${repository}/one-commit")

  foreach(path IN ITEMS design/part.ts design/new.ts docs/development/design-preview/source.md
      .github/scripts/design.cmake .github/workflows/check-files.yml .github/actions/tools/action.yml
      cmake/settings/tools.cmake)
    file(WRITE "${repository}/${path}" "2\n")
    expect("${path}, not committed" ON "${second}")
    in_repository(text add .)
    in_repository(text commit --quiet --message next)
    expect("${path}, committed" ON "${second}")
    in_repository(second rev-parse HEAD)
    expect("Nothing after ${path}" OFF "${second}")
  endforeach()

  file(REMOVE "${repository}/design/part.ts")
  expect("A file that is gone" ON "${second}")
  file(REMOVE_RECURSE "${repository}")
  message(STATUS "Each change was judged rightly.")
  return()
endif()

# ---- The command ----

if(NOT DEFINED STEP_${STEP})
  message(FATAL_ERROR "-DSTEP=${STEP}: the design has install, check, build and test.")
endif()

reason_to_run(reason "${ROOT}" "${BASE}")
if(reason STREQUAL "")
  message(STATUS "The change leaves alone what the design's checks read: nothing to run.")
  return()
endif()
message(STATUS "The command runs for:\n${reason}")

set(npm npm)
if(CMAKE_HOST_WIN32)
  set(npm npm.cmd) # a script: Windows starts only an .exe by its bare name
endif()
execute_process(COMMAND "${npm}" ${STEP_${STEP}} WORKING_DIRECTORY "${ROOT}/design" COMMAND_ERROR_IS_FATAL ANY)
