# debug [game options]: starts the debug build of the game in a debugger
#
# Group:     Look for faults
# For:       A crash, a failed check or a wrong value.
# Runs:      The search for the game's files, the build of `play debug`, and
#            the debugger with the game in it. The game starts with the
#            debugger's own command (`run`), and Ctrl+C stops it there.
# Arguments: The game's, as for play.
# Example:   scfa debug /windowed 1920 1080
# Time:      Long in a new folder, where everything is built first; later only
#            what changed. Ends with the debugger (`quit`), or at once when there
#            is no terminal.
# Results:   In build/<os>-<arch>-debug: the game's program with its
#            symbols, and the same files as for play. A crash report is written
#            only when the game goes on after the debugger stopped at the crash.
# Exit:      The debugger's status, or that of the step that failed.

list(GET SCFA_DEBUGGER 0 SCFA_NEEDS)

function(scfa_debug)
  if("${ARGV0}" IN_LIST SCFA_KINDS) # the game would get it without a word
    scfa_refuse(debug "debug takes no kind: it always starts the debug build in the debugger.")
  endif()
  # On this terminal Ctrl+C, which stops the game in the debugger, would also end this CMake and leave the debugger
  # without its terminal.
  scfa_own_terminal(launcher ${SCFA_LAUNCHER})
  scfa_build_folder(debug folder)
  string(JOIN " " debugger ${SCFA_DEBUGGER})
  string(REPLACE "<folder>" "${folder}" debugger "${debugger}")
  scfa_start_game(debug "${launcher}" "${debugger}" ${ARGV})
endfunction()
