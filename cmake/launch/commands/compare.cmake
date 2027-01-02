# compare A.zip B.zip [more dumps] [options]: finds the first difference between desync dumps
#
# Group:     Look for faults
# For:       Players who lost sync and saved dumps of the same game.
# Runs:      Builds the small C++ reader if needed. Reads each ZIP or tar.gz
#            locally and compares every other dump with the first.
# Arguments: Give two or more paths from the checkout root or absolute paths.
#            -C, --context <lines>   lines around the difference (default 10)
#            --states <number>       state changes to show (default 20)
#            --threads <number>      total threads, 1 to 8 (default up to 4)
#            --force                 compare even when the games differ
# Example:   scfa compare first.zip second.tar.gz -C 2 --states 5
# Time:      Seconds, longer for the first build.
# Results:   The header, reported hashes, beat logs and state in the terminal.
# Exit:      0 for a match, 1 for differences, 2 for bad input.

include("${SCFA_ROOT}/cmake/ScfaSmallTool.cmake")

function(scfa_compare)
  if(ARGC EQUAL 0 AND "${SCFA_HANDED_ON}" STREQUAL "")
    scfa_help(compare)
    if(SCFA_DRY_RUN)
      return()
    endif()
    scfa_exit(2)
  endif()
  # Refuse a missing dump before fetching or compiling the reader.
  set(count 0)
  set(value OFF)
  foreach(word IN LISTS ARGV)
    if(value)
      set(value OFF)
    elseif(word STREQUAL "-C" OR word MATCHES "^--(context|states|threads)$")
      set(value ON)
    elseif(NOT word STREQUAL "--force" AND NOT word MATCHES "^-C")
      math(EXPR count "${count} + 1")
    endif()
  endforeach()
  if(count LESS 2 AND "${SCFA_HANDED_ON}" STREQUAL "")
    message("error: compare needs two dumps or more")
    scfa_exit(2)
  endif()
  set(program "build/desync-tool/scfa_desync_diff")
  if(NOT SCFA_DRY_RUN)
    scfa_small_tool(program scfa_desync_diff tools/desync-diff "${SCFA_ROOT}/build/desync-tool")
  endif()
  # Keep stdout for the report, including when the program returns 1 for a difference.
  set(SCFA_SHORT ON)
  scfa_try(status "${program}" ${ARGV} ${SCFA_HANDED_ON})
  scfa_exit("${status}")
endfunction()
