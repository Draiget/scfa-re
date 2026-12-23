# test dev|release|debug [options]: builds the tests and runs all, or those you name
#
# Group:     Change the engine
# For:       Every change, before its commit.
# Runs:      1. Every test, one for each hardware thread at a time, or fewer
#               when the memory holds fewer. When something does not build, the
#               build goes on with the rest; the tests that need it count as
#               failed, the others run, and 2 is left out, as a line then says.
#            2. With release, also after failed tests, the parts that the change asks for,
#               each a command of its own: `test races` and `test memory`, the
#               tests again, for data races and for memory errors, when code or
#               its build differs from upstream's master. `help` lists all
#               parts, and the help of each says when it runs here.
#            One line says why each part runs, or why it does not. The recorded
#            games of `test replays` are not among them, because they need a
#            network and the game's files: when the simulation, a container,
#            the network code or the replay code differs, a line says so.
# Arguments: dev      optimized, in the build folder of the game that `play dev`
#                     starts: while you work
#            release  optimized: what a change has to pass
#            debug    not optimized, so slow: to look for a fault, or for one
#                     that only one of the two builds has
#            Behind it ctest's options, which choose from the tests of 1, and only
#            those run then: -R <regex> the ones whose name matches,
#            --rerun-failed the ones that failed last time.
# Example:   scfa test release -R sim_math
# Time:      Long in a new folder, where everything is built first; later only
#            what changed is built, and the tests take minutes. The help of each
#            part has its time.
# Results:   In Testing/Temporary of build/<os>-<arch>-test, -dev or -debug:
#            LastTest.log with the output of every test,
#            LastTestsFailed.log with the names of the tests that failed. The
#            parts have their own places.
# Exit:      0 when everything was built and passed; else not 0, and the last
#            lines name what failed and how to repeat only that.

include("${SCFA_ROOT}/cmake/launch/change.cmake")

# Each file in test/ is a part with a command of its own. One that a change can ask for adds itself to SCFA_TEST_PARTS,
# in the order they run, and names in SCFA_TEST_FINDER_<part> the function that finds the changed file (scfa_reason).
set(SCFA_TEST_PARTS "")
scfa_glob_pattern(_scfa_pattern "${CMAKE_CURRENT_LIST_DIR}")
file(GLOB _files "${_scfa_pattern}/test/*.cmake")
foreach(_file IN LISTS _files)
  include("${_file}")
endforeach()
set(SCFA_NEEDS "") # what `test replays` needs, `test` does not

function(scfa_test)
  if("${ARGV0}" MATCHES "^[A-Za-z0-9]" AND NOT ARGV0 IN_LIST SCFA_KINDS)
    set(folder "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/test")
    scfa_glob_pattern(pattern "${folder}")
    file(GLOB parts RELATIVE "${folder}" "${pattern}/*.cmake")
    string(REPLACE ".cmake" "" parts "${parts}")
    string(JOIN ", " parts ${parts})
    list(JOIN SCFA_KINDS ", " kinds)
    scfa_refuse(test "test takes a kind of build (${kinds}) or a part (${parts}), not ${ARGV0}.")
  endif()
  scfa_read_kind(test kind profile options ${ARGV})
  scfa_build_tests(test "${profile}" failure ${options})
  scfa_try_tests(status "${profile}" "test ${kind}" "${failure}" ${options})
  scfa_unlock()
  set(failed "")
  if(NOT status EQUAL 0)
    if(options OR NOT kind STREQUAL "release")
      scfa_exit("${status}")
    endif()
    if(failure)
      # The other parts are builds of the same code: what does not build here does not build there.
      foreach(part IN LISTS SCFA_TEST_PARTS)
        scfa_reason(because "${SCFA_TEST_FINDER_${part}}")
        if(because AND NOT DEFINED SCFA_NOT_HERE_test_${part})
          scfa_print("${part}: not run, as not everything was built. ${because}: \
run ${SCFA_COMMAND} test ${part}, which tests the rest")
        endif()
      endforeach()
      scfa_exit("${status}")
    endif()
    set(failed "\n  test (${status}); only the failed tests again: ${SCFA_COMMAND} test ${kind} --rerun-failed")
  endif()
  if(options OR NOT kind STREQUAL "release") # the parts have builds of their own, and `test release` starts them
    return()
  endif()

  # A failed test says nothing about what the other parts look for.
  set(untested "")
  foreach(part IN LISTS SCFA_TEST_PARTS)
    if(DEFINED SCFA_NOT_HERE_test_${part})
      scfa_print("${part}: not run here, ${SCFA_NOT_HERE_test_${part}}")
      continue()
    endif()
    if(part STREQUAL "scripts" AND "$ENV{SCFA_SCRIPTS_FOLLOW}")
      scfa_print("scripts: another part of this `check` looks at them")
      continue()
    endif()
    scfa_asks_for("${part}" asks "${SCFA_TEST_FINDER_${part}}")
    if(asks AND DEFINED SCFA_IN_WSL_test_${part} AND NOT SCFA_DRY_RUN)
      scfa_wsl_lacks(lacks _)
      if(lacks) # WSL is no part of Windows, so without it `test` has not failed
        string(APPEND untested "\n  test ${part}: ${lacks}")
        continue()
      endif()
    endif()
    if(asks AND SCFA_DRY_RUN)
      cmake_language(CALL "scfa_test_${part}")
      scfa_unlock()
    elseif(asks)
      # In a process of its own: it may end its script.
      scfa_try(part_status cmake -P cmake/launch/scfa.cmake -- test "${part}")
      if(NOT part_status EQUAL 0)
        string(APPEND failed "\n  test ${part} (${part_status}); its last lines above say what failed")
        if(status EQUAL 0)
          set(status "${part_status}")
        endif()
      endif()
    endif()
  endforeach()

  scfa_reason(because scfa_changed_for_replays)
  if(because)
    scfa_print("replays: not played, they need a network and the game's files. ${because}: \
run ${SCFA_COMMAND} test replays release, or ${SCFA_COMMAND} check, which plays them too")
  endif()
  if(untested) # last, so that nobody takes the result for that of all parts
    message("\nNOT TESTED here:${untested}")
  endif()
  if(failed)
    message("\nFailed:${failed}")
    scfa_exit("${status}")
  endif()
endfunction()
