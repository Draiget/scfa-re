# build dev|release|debug [<program>] [-D...]: builds the game, and starts nothing
#
# Group:     Change the engine
# For:       A build without starting it, for example after a change.
# Runs:      `cmake --preset`, which configures the build folder, then
#            `cmake --build --preset`. Both run every time, so a preset that
#            changed reaches a folder made before the change.
# Arguments: dev      the game for daily work: optimized, without
#                     optimization across files and without the recorded
#                     profile
#            release  the game, optimized, as players get it. Its build folder is
#                     called play
#            debug    the game, not optimized: to look for a fault
#            Behind the kind one program, to build only that. Without it these
#            are the game and the server.
#            game       what `play` starts
#            server     the dedicated server, which hosts games
#            headless   the game without a window, which plays a replay and
#                       compares its checksums
#            editor     the map editor, on Windows
#            Or what another command builds, a build preset
#            <os>-<arch>-<name> of CMakePresets.json:
#              test    every test program, for `test release`
#              races, memory   the same for `test races`, on Windows inside WSL,
#                      and `test memory`
#              coverage   the same for `coverage`
#              profile    the game that `profile` records with
#            -D<NAME>=<VALUE>, an option of the build that its folder keeps. An
#            option that the preset sets itself, like SCFA_COMPILER_CACHE, comes
#            back with the next command. What the toolchain file reads, like
#            another compiler, and SCFA_DEPENDENCIES_DIR count for every profile
#            when release has them.
# Example:   scfa build dev headless
# Time:      Long in a new folder, where the shader compiler is built from
#            source too; later only what changed.
# Results:   In build/<os>-<arch>-dev, -play for release, or -debug: the
#            programs, and CMakeFiles/CMakeConfigureLog.yaml with what
#            configure tried. For one program the last line says where it is.
# Exit:      0, or the status of the step that failed.

function(scfa_build)
  # Besides the kinds there are the builds of single commands. `play` is the name of a build folder and no word for it.
  set(arguments ${ARGV})
  set(program "")
  if("${ARGV0}" MATCHES "^(test|coverage|profile|races|memory)$")
    list(POP_FRONT arguments profile)
  else()
    scfa_read_kind(build kind profile arguments ${ARGV})
    if("${arguments}" MATCHES "^(game|server|headless|editor)(;|$)")
      list(POP_FRONT arguments program)
      if(NOT DEFINED SCFA_BUILDS_${program})
        scfa_refuse(build "There is no ${program} for ${SCFA_SYSTEM_TITLE}: the map editor is a program for Windows.")
      endif()
    endif()
  endif()
  # For CMake an option that is only declared has been read when it was given without a type. With one,
  # SCFA_MACOS_ALLOW_UNPINNED_TOOLCHAIN:BOOL=ON would be refused beside the right compiler, where nobody asks for it.
  list(TRANSFORM arguments REPLACE "^(-D[^:=]+):([Bb][Oo][Oo][Ll]|[Ss][Tt][Rr][Ii][Nn][Gg])=" "\\1=")
  foreach(argument IN LISTS arguments)
    if(NOT argument MATCHES "^-D[A-Za-z0-9_.:-]+=") # with a * in it, CMake would forget every option that fits
      scfa_refuse(build "build takes a kind, then game, server, headless or editor for that program alone, and
-D<NAME>=<VALUE>, not ${argument}.")
    elseif(argument MATCHES "^-DSCFA_MODE[:=]") # a dev build would call itself the release whose commit it has
      scfa_refuse(build "The kind chooses the mode: write the kind, and no -DSCFA_MODE.")
    endif()
  endforeach()
  if(profile STREQUAL "races" AND DEFINED SCFA_IN_WSL_test_races)
    scfa_in_wsl(build races ${arguments})
    return()
  endif()
  if(program STREQUAL "")
    scfa_build_profile("${profile}" ${arguments})
    return()
  endif()
  list(GET SCFA_BUILDS_${program} 0 target)
  list(GET SCFA_BUILDS_${program} 1 file)
  scfa_build_target("${profile}" "${target}" ${arguments})
  scfa_build_folder("${profile}" folder)
  scfa_print("Program: ${folder}/${file}")
endfunction()
