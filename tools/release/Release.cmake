# Looks whether the files of a release are right, and writes the list that goes with them. The release's workflow and
# `scfa package` run the same lines, from the root:
#
#   cmake -P tools/release/Release.cmake version <tag> <package or program>...
#     The game's program in each reports the release <tag> as its version, and nothing else (check/ProgramVersion.h).
#   cmake -P tools/release/Release.cmake embedded-data <package or program>...
#     The programs for Windows carry this commit's data/scfa and the textures of the interface (check/EmbeddedData.h),
#     and no package has them loose beside the exe, where only a development build looks.
#   cmake -P tools/release/Release.cmake glibc report|weaken <file>...
#     Nothing for Linux needs a newer glibc than the oldest that players have (check/GlibcVersions.h), the row LINUX
#     oldest-glibc of cmake/settings/tools.cmake. `weaken` first makes the needs of a file weak, in the file.
#   cmake -P tools/release/Release.cmake parity-gate <report.json>
#     Whether the replay checks allow a release (check/ParityGate.h): it prints a line and ends with 0 or, for no, with 3.
#   cmake -P tools/release/Release.cmake unproved <package>...
#     None of them is one that nobody has played the recorded games with (cmake/settings/released.cmake).
#   TAG=... SHA=... [PARITY_RUN=...] [CHANNEL=faf-develop] cmake -P tools/release/Release.cmake manifest <release.json>
#     Writes the list (check/Manifest.h) from SHA256SUMS.txt beside it and from report/report.json, when that is there.
#
# Paths go by the folder in which it is started. It needs CMake, Ninja and a C++ compiler, and unpacks with CMake.

# Engine addition: https://github.com/Draiget/scfa-re/issues/942
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaPolicy.cmake" NO_POLICY_SCOPE)
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaSmallTool.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaTools.cmake")

get_filename_component(ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
set(BUILD "${ROOT}/build/release-tool")

# The programs that a player starts, by the names that they have in the packages, and those with the engine's data.
set(GAMES main_x64.exe main.exe ForgedAlliance scfa_client libscfa_client.so)
set(WINDOWS_GAMES main_x64.exe main.exe)
set(WITH_DATA ${WINDOWS_GAMES} server_x64.exe)

# The words after this script's name.
set(words "")
set(own FALSE)
math(EXPR last "${CMAKE_ARGC} - 1")
foreach(at RANGE ${last})
  if(own)
    list(APPEND words "${CMAKE_ARGV${at}}")
  elseif("${CMAKE_ARGV${at}}" MATCHES "(^|[/\\])Release\\.cmake$")
    set(own TRUE)
  endif()
endforeach()
list(POP_FRONT words check)
set(needed 1)
if("${check}" MATCHES "^(version|glibc)$")
  set(needed 2)
elseif(NOT "${check}" MATCHES "^(embedded-data|parity-gate|unproved|manifest)$")
  message(FATAL_ERROR "There is no check '${check}'. This file's first lines list them.")
endif()
list(LENGTH words count)
if(count LESS needed)
  message(FATAL_ERROR "'${check}' needs ${needed} words or more, and got ${count}. This file's first lines list them.")
endif()

scfa_small_tool(program scfa_release_check tools/release/check "${BUILD}")
set(wrong FALSE)

# Starts the program and notes what it refuses.
macro(look)
  execute_process(COMMAND "${program}" ${ARGN} RESULT_VARIABLE status)
  if(NOT status EQUAL 0)
    set(wrong TRUE)
  endif()
endmacro()

macro(refuse text)
  set(wrong TRUE)
  if("$ENV{GITHUB_ACTIONS}" STREQUAL "")
    message("FAILED ${text}")
  else()
    message("::error::${text}")
  endif()
endmacro()

# Unpacks <archive> into the empty folder <folder>: all of it, or the files named after them.
function(unpack archive folder)
  file(REMOVE_RECURSE "${folder}")
  file(MAKE_DIRECTORY "${folder}")
  execute_process(COMMAND "${CMAKE_COMMAND}" -E tar xf "${archive}" -- ${ARGN} WORKING_DIRECTORY "${folder}"
    RESULT_VARIABLE status OUTPUT_VARIABLE said ERROR_VARIABLE said)
  if(NOT status EQUAL 0)
    message(FATAL_ERROR "${archive} was not unpacked (${status}): ${said}")
  endif()
endfunction()

# Sets <names> to what the package <file> holds, and <found> to the files among it with one of the names after them.
function(look_into names found file)
  execute_process(COMMAND "${CMAKE_COMMAND}" -E tar tf "${file}" OUTPUT_VARIABLE list ERROR_VARIABLE said
    RESULT_VARIABLE status OUTPUT_STRIP_TRAILING_WHITESPACE)
  if(NOT status EQUAL 0)
    message(FATAL_ERROR "${file} cannot be read (${status}): ${said}")
  endif()
  string(REPLACE "\n" ";" list "${list}")
  set(programs "")
  foreach(entry IN LISTS list)
    string(REGEX REPLACE "^.*/" "" name "${entry}") # "" for a folder
    if(name IN_LIST ARGN)
      list(APPEND programs "${entry}")
    endif()
  endforeach()
  set(${names} "${list}" PARENT_SCOPE)
  set(${found} "${programs}" PARENT_SCOPE)
endfunction()

set(PACKAGE "\\.(zip|apk|tar\\.gz)$")
set(unpacked "${BUILD}/unpacked")

if(check STREQUAL "version")
  list(POP_FRONT words tag)
  foreach(file IN LISTS words)
    get_filename_component(file "${file}" ABSOLUTE)
    get_filename_component(shown "${file}" NAME)
    if(NOT file MATCHES "${PACKAGE}")
      look(version "tag=${tag}" "name=${shown}: ${shown}" "program=${file}")
      continue()
    endif()
    look_into(names games "${file}" ${GAMES})
    set(count 0)
    if(games)
      unpack("${file}" "${unpacked}" ${games})
    endif()
    foreach(game IN LISTS games)
      file(READ "${unpacked}/${game}" first LIMIT 2 HEX)
      if(first STREQUAL "2321") # "#!": the Mac app starts with a script, ForgedAlliance
        continue()
      endif()
      math(EXPR count "${count} + 1")
      look(version "tag=${tag}" "name=${shown}: ${game}" "program=${unpacked}/${game}")
    endforeach()
    if(count EQUAL 0) # so that one with another name is not passed over
      list(JOIN GAMES ", " games)
      refuse("${shown} has no game program (${games})")
    endif()
  endforeach()

elseif(check STREQUAL "embedded-data")
  # Looks at the program <file>, which goes by the name <shown>.
  macro(look_at_data file shown)
    execute_process(COMMAND "${program}" resource "program=${file}" "name=${shown}" "out=${BUILD}/scfa.tar.zst"
      RESULT_VARIABLE status)
    if(status EQUAL 0)
      unpack("${BUILD}/scfa.tar.zst" "${BUILD}/archive")
      unpack("${BUILD}/archive/scfa.nx2" "${BUILD}/carried")
      look(data "carried=${BUILD}/carried" "data=${ROOT}/data/scfa" "name=${shown}")
    else()
      set(wrong TRUE)
    endif()
  endmacro()

  foreach(file IN LISTS words)
    get_filename_component(file "${file}" ABSOLUTE)
    get_filename_component(shown "${file}" NAME)
    if(NOT file MATCHES "${PACKAGE}")
      look_at_data("${file}" "${shown}")
      continue()
    endif()
    look_into(names programs "${file}" ${WITH_DATA})
    set(loose ${names})
    list(FILTER loose INCLUDE REGEX "^(\\./)?(scfa/|scfa-ui\\.nx2)")
    if(loose)
      list(TRANSFORM loose REPLACE "^(\\./)?(scfa/|scfa-ui\\.nx2).*" "\\2")
      list(REMOVE_DUPLICATES loose)
      list(JOIN loose ", " loose)
      refuse("${shown}: carries ${loose} next to the exe")
    endif()
    set(games ${programs})
    list(FILTER games EXCLUDE REGEX "server_x64\\.exe$")
    if(NOT games)
      list(JOIN WINDOWS_GAMES " or " games)
      refuse("${shown}: has no ${games}")
    endif()
    if(programs)
      unpack("${file}" "${unpacked}" ${programs})
    endif()
    foreach(one IN LISTS programs)
      look_at_data("${unpacked}/${one}" "${shown}: ${one}")
    endforeach()
  endforeach()

elseif(check STREQUAL "glibc")
  list(POP_FRONT words how)
  if(NOT how MATCHES "^(report|weaken)$")
    message(FATAL_ERROR "glibc report or glibc weaken, not '${how}'")
  endif()
  scfa_tool_of(newest LINUX oldest-glibc RELEASE)
  list(TRANSFORM words PREPEND "file=")
  look(glibc "how=${how}" "newest=${newest}" ${words})

elseif(check STREQUAL "parity-gate")
  execute_process(COMMAND "${program}" parity-gate "report=${words}" RESULT_VARIABLE status)
  if(status EQUAL 3)
    cmake_language(EXIT 3)
  elseif(NOT status EQUAL 0)
    set(wrong TRUE)
  endif()

elseif(check STREQUAL "unproved")
  list(TRANSFORM words PREPEND "file=")
  look(unproved ${words})

elseif(check STREQUAL "manifest")
  get_filename_component(folder "${words}" DIRECTORY)
  if(folder STREQUAL "")
    set(folder ".")
  endif()
  set(report "")
  if(EXISTS "${CMAKE_CURRENT_BINARY_DIR}/report/report.json") # the folder in which this was started
    set(report "report/report.json")
  endif()
  string(STRIP "$ENV{CHANNEL}" mark)
  string(TIMESTAMP now "%Y-%m-%dT%H:%M:%SZ" UTC)
  look(manifest "out=${words}" "sums=${folder}/SHA256SUMS.txt" "root=${ROOT}" "report=${report}" "written=${now}"
    "tag=$ENV{TAG}" "commit=$ENV{SHA}" "run=$ENV{PARITY_RUN}" "mark=${mark}")
endif()

file(REMOVE_RECURSE "${unpacked}" "${BUILD}/archive" "${BUILD}/carried" "${BUILD}/scfa.tar.zst")
if(wrong)
  message(FATAL_ERROR "${check}: not right, see above")
endif()
