# Added in our engine implementation (https://github.com/Draiget/scfa-re/issues/610): reads the versions of the tools,
# which stand in cmake/settings/tools.cmake and nowhere else.
#
# The build and the commands include this file and ask with scfa_tool_of. Scripts run it:
#
#   cmake "-DTOOL=LINUX llvm RELEASE" -P cmake/ScfaTools.cmake             prints one value
#   cmake -DOUTPUTS=<file> [-DCOMMIT=<commit>] -P cmake/ScfaTools.cmake    for .github/actions/tools: writes every
#                                                                          RELEASE as <system>-<name>=<value>
#   cmake "-DPACKAGES=ninja numpy" -DREQUIREMENTS=<file> -P cmake/ScfaTools.cmake    for pip, with this system's digests

cmake_policy(VERSION 3.25) # `cmake -P` has no project that says so

# Sets <names> to the rows of <text>, a tools.cmake, as "<SYSTEM> <name>", and <out>_<SYSTEM>_<name>_<KEY> to each value.
#
# GUARDED(security): the file is read as text and never included.
#   Why: Replay check and Nightly release take the versions of the commit that they build, with rights that the commit's
#     author does not have. An included file runs whatever is in it.
#   Guard: ToolRules.NobodyRunsTheFile in https://github.com/Draiget/scfa-re/blob/master/tests/launch/ToolRules.cpp
function(scfa_read_tools text names out)
  string(REGEX REPLACE "\n *#[^\n]*" "" text "\n${text}") # a comment between the words of a row too
  string(REPLACE ";" "," text "${text}")
  string(REGEX MATCHALL "(^|\n)scfa_tool\\([^\n]+(\n  [A-Z0-9]+ [^\n]+)*" rows "${text}")
  set(all "")
  foreach(row IN LISTS rows)
    if(NOT row MATCHES "scfa_tool\\(([A-Z]+) ([A-Za-z0-9-]+) (RELEASE [^\n]+.*)\\)[ \n]*$")
      message(FATAL_ERROR "cmake/settings/tools.cmake: not `scfa_tool(<SYSTEM> <name> RELEASE <value>`:${row}")
    endif()
    set(name "${CMAKE_MATCH_1} ${CMAKE_MATCH_2}")
    set(place "${out}_${CMAKE_MATCH_1}_${CMAKE_MATCH_2}")
    string(REGEX REPLACE "\n *" ";" words "${CMAKE_MATCH_3}")
    set(sums "")
    foreach(word IN LISTS words)
      string(REGEX MATCH "^([A-Z0-9]+) \"?([^\"]*)" _ "${word}")
      set(key "${CMAKE_MATCH_1}")
      set(value "${CMAKE_MATCH_2}")
      if(key STREQUAL "SHA256")
        list(APPEND sums "${value}")
      elseif(key MATCHES "^(RELEASE|FLOOR|NEWEST|HELD|PACKAGE|SIGNED|UNCHECKED)$")
        set("${place}_${key}" "${value}" PARENT_SCOPE)
      else()
        message(FATAL_ERROR "cmake/settings/tools.cmake, ${name}: no such word as in `${word}`")
      endif()
    endforeach()
    set("${place}_SHA256" "${sums}" PARENT_SCOPE)
    list(APPEND all "${name}")
  endforeach()
  set(${names} "${all}" PARENT_SCOPE)
endfunction()

# Sets <out> to the <key> of a row, SHA256 with the platform behind it: scfa_tool_of(version WINDOWS llvm RELEASE),
# scfa_tool_of(sum ALL ninja SHA256 linux-x64). Stops when there is none, so that a misspelt name is no empty version.
function(scfa_tool_of out system name key)
  set(file "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/settings/tools.cmake")
  file(READ "${file}" text)
  scfa_read_tools("${text}" names tool)
  set(value "${tool_${system}_${name}_${key}}")
  if(ARGC EQUAL 5)
    list(FILTER value INCLUDE REGEX "^${ARGV4} ")
    string(REGEX REPLACE "^[^ ]+ " "" value "${value}")
  endif()
  if(value STREQUAL "")
    message(FATAL_ERROR "cmake/settings/tools.cmake has no ${key} ${ARGN} for ${system} ${name}")
  endif()
  if(NOT CMAKE_SCRIPT_MODE_FILE)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${file}")
  endif()
  set(${out} "${value}" PARENT_SCOPE)
endfunction()

# Whether <value> can go into an address, a cache's name and a container's: a version, or an image with its digest.
function(_scfa_is_plain out value)
  string(REGEX MATCH "^([A-Za-z0-9.-]+|(ubuntu|redis):[0-9.]+@sha256:[0-9a-f]+)$" plain "${value}")
  if(plain STREQUAL "")
    set(${out} FALSE PARENT_SCOPE)
  else()
    set(${out} TRUE PARENT_SCOPE)
  endif()
endfunction()

# Plants what the author of a commit could write in place of a version. Runs before each reading for a workflow.
function(_scfa_prove_plain)
  foreach(bad IN ITEMS "1.2/../../x" "1.2 -x" "$(id)" "`id`" "1.2\nllvm=9" "ubuntu:22.04" "redis:7" "somebody/image@sha256:0a" "1.2'" "%0A" "")
    _scfa_is_plain(plain "${bad}")
    if(plain)
      message(FATAL_ERROR "cmake/ScfaTools.cmake takes `${bad}` for a version")
    endif()
  endforeach()
endfunction()

# Writes what pip installs: each of <packages> in its version, with the digest of its file for this system.
function(_scfa_tools_for_pip file packages)
  string(TOLOWER "${CMAKE_HOST_SYSTEM_NAME}" system)
  string(REPLACE "darwin" "macos" system "${system}")
  set(arch x64)
  if(system STREQUAL "macos")
    set(arch arm64)
  endif()
  set(lines "")
  string(REGEX MATCHALL "[^ ]+" packages "${packages}")
  foreach(name IN LISTS packages)
    scfa_tool_of(release ALL "${name}" RELEASE)
    scfa_tool_of(digest ALL "${name}" SHA256 "pypi-${system}-${arch}")
    string(APPEND lines "${name}==${release} --hash=sha256:${digest}\n")
  endforeach()
  file(WRITE "${file}" "${lines}")
endfunction()

# For a workflow: every RELEASE as an output, of <commit> when one is given. One from before the file gets this one's.
function(_scfa_tools_for_workflow file commit)
  _scfa_prove_plain()
  file(READ "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/settings/tools.cmake" text)
  if(commit)
    include("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/ScfaGitVariables.cmake")
    find_program(git git REQUIRED)
    if(NOT commit MATCHES "^[0-9a-f]+$")
      message(FATAL_ERROR "Not a commit: ${commit}")
    endif()
    execute_process(COMMAND "${git}" cat-file -e "${commit}^{commit}" RESULT_VARIABLE missing ERROR_QUIET)
    if(missing)
      execute_process(COMMAND "${git}" fetch --quiet --depth=1 origin "${commit}" COMMAND_ERROR_IS_FATAL ANY)
    endif()
    execute_process(COMMAND "${git}" show "${commit}:cmake/settings/tools.cmake" OUTPUT_VARIABLE theirs
      RESULT_VARIABLE missing ERROR_QUIET)
    if(NOT missing)
      set(text "${theirs}")
    endif()
  endif()
  scfa_read_tools("${text}" names tool)
  set(outputs "")
  foreach(name IN LISTS names)
    string(REPLACE " " "_" place "${name}")
    set(value "${tool_${place}_RELEASE}")
    # They go into addresses, names of caches and of containers.
    _scfa_is_plain(plain "${value}")
    if(NOT plain)
      message(FATAL_ERROR "cmake/settings/tools.cmake, ${name}: `${value}` is neither a plain version nor an image "
        "with its digest")
    endif()
    string(REGEX REPLACE "^ALL " "" name "${name}")
    string(REPLACE " " "-" name "${name}")
    string(TOLOWER "${name}" name)
    string(APPEND outputs "${name}=${value}\n")
  endforeach()
  string(REGEX MATCH "windows-x64 ([0-9a-f]+)" _ "${tool_WINDOWS_llvm_SHA256}")
  string(APPEND outputs "windows-llvm-sha256=${CMAKE_MATCH_1}\n")
  string(REGEX MATCH "linux-x64 ([0-9a-f]+)" _ "${tool_ANDROID_ndk_SHA256}")
  string(APPEND outputs "android-ndk-sha256=${CMAKE_MATCH_1}\n")
  file(TO_CMAKE_PATH "${file}" file)
  file(APPEND "${file}" "${outputs}")
  message("${outputs}")
  if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin" AND DEFINED ENV{GITHUB_ACTIONS})
    _scfa_choose_xcode()
  endif()
endfunction()

# The image of a Mac has several, and the active one changes with the image: the steps after this one get the newest with
# the pinned compiler.
function(_scfa_choose_xcode)
  include("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/ScfaXcode.cmake")
  scfa_tool_of(version MACOS clang RELEASE)
  scfa_find_xcode(folder others "${version}")
  if(NOT folder)
    message(FATAL_ERROR "No Xcode here has Apple clang ${version}: ${others}")
  endif()
  execute_process(COMMAND sudo xcode-select --switch "${folder}" COMMAND_ERROR_IS_FATAL ANY)
endfunction()

if(CMAKE_SCRIPT_MODE_FILE STREQUAL CMAKE_CURRENT_LIST_FILE)
  if(OUTPUTS)
    _scfa_tools_for_workflow("${OUTPUTS}" "${COMMIT}")
  elseif(REQUIREMENTS)
    _scfa_tools_for_pip("${REQUIREMENTS}" "${PACKAGES}")
  elseif(TOOL)
    separate_arguments(TOOL)
    scfa_tool_of(value ${TOOL})
    execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "${value}")
  else()
    message(FATAL_ERROR "Usage: cmake \"-DTOOL=LINUX llvm RELEASE\" -P cmake/ScfaTools.cmake")
  endif()
endif()
