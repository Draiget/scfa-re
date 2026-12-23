# The kinds of build that a person chooses between: `scfa play dev`, `scfa test debug`. Every command that has the
# choice asks scfa_read_kind, so that a word means the same everywhere, and its first line names the kinds.
#
# The kind is asked for and never assumed: a game of the wrong kind looks like a slow engine, and a test of the wrong kind
# like a right one.

# What a kind is for, in the words of help and of a refusal.
set(SCFA_KINDS dev release debug)
set(SCFA_KIND_dev "optimized, without optimization across files and without the recorded profile: for daily work")
set(SCFA_KIND_release "optimized, as players get the game")
set(SCFA_KIND_debug "not optimized, so slow: to look for a fault")

# The build preset of CMakePresets.json that each command builds for a kind, without <os>-<arch>-. A preset
# <name>-tests builds the test programs in the build folder of <name>.
set(SCFA_BUILD_OF_play_dev dev)
set(SCFA_BUILD_OF_play_release play)
set(SCFA_BUILD_OF_play_debug debug)
set(SCFA_BUILD_OF_build_dev dev)
set(SCFA_BUILD_OF_build_release play)
set(SCFA_BUILD_OF_build_debug debug)
set(SCFA_BUILD_OF_test_dev dev-tests)
set(SCFA_BUILD_OF_test_release test)
set(SCFA_BUILD_OF_test_debug debug-tests)
set(SCFA_BUILD_OF_test_replays_dev dev)
set(SCFA_BUILD_OF_test_replays_release play)
set(SCFA_BUILD_OF_test_replays_debug debug)

# Sets <kind> to the first word behind <command>, <profile> to the build that it stands for and <rest> to the words after
# it. Without a kind, or with another word, says which there are and ends the command before anything is built.
function(scfa_read_kind command kind_out profile_out rest_out)
  set(rest ${ARGN})
  set(kind "")
  if(NOT rest STREQUAL "")
    list(POP_FRONT rest kind)
  endif()
  if(NOT kind IN_LIST SCFA_KINDS)
    scfa_refuse_kind("${command}" "${kind}")
  endif()
  string(REPLACE " " "_" name "${command}")
  set(${kind_out} "${kind}" PARENT_SCOPE)
  set(${profile_out} "${SCFA_BUILD_OF_${name}_${kind}}" PARENT_SCOPE)
  set(${rest_out} "${rest}" PARENT_SCOPE)
endfunction()

# Ends <command>, which was given <word> in place of a kind, with a line to copy for each kind.
function(scfa_refuse_kind command word)
  list(JOIN SCFA_KINDS ", " kinds)
  set(text "`${SCFA_COMMAND} ${command}` needs the kind of build behind it: ${kinds}")
  if(word MATCHES "^[A-Za-z0-9]") # else an option, with the kind forgotten before it
    string(APPEND text "; not ${word}")
  endif()
  string(APPEND text ".")
  foreach(kind IN LISTS SCFA_KINDS)
    string(LENGTH "${kind}" length)
    math(EXPR gap "10 - ${length}")
    string(REPEAT " " ${gap} gap)
    string(APPEND text "\n  ${SCFA_COMMAND} ${command} ${kind}${gap}${SCFA_KIND_${kind}}")
  endforeach()
  scfa_refuse("${command}" "${text}")
endfunction()

# Sets <out> to the words behind the command's name that build <profile> and start nothing.
function(scfa_words_to_build profile out)
  set(words "build ${profile}")
  foreach(kind IN LISTS SCFA_KINDS)
    if(profile STREQUAL SCFA_BUILD_OF_build_${kind})
      set(words "build ${kind}")
    elseif(profile STREQUAL SCFA_BUILD_OF_test_${kind} AND profile MATCHES "-tests$")
      set(words "test ${kind} -N") # ctest only lists them
    endif()
  endforeach()
  set(${out} "${words}" PARENT_SCOPE)
endfunction()
