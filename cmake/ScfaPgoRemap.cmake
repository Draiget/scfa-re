# Added in our engine implementation: fits the stored profile to the folder this checkout is built in.
#
# A profile names every file-local function by the source path its recording build was given, and on Windows by a
# hash of that path as well. In any other folder those functions (a seventh of all recorded counts, among them the Lua
# collector's marking and the path search's tables) matched nothing and were compiled as never profiled.
# tools/pgo/remap_profile.py writes a copy of the profile that says this tree's paths; docs/SWITCHES.md has the rest.
#
#   scfa_pgo_local_profile(<var> <llvm bin folder>)
#       sets <var> to the profile to compile with: the fitted copy in the build folder, or SCFA_PGO_PROFILE itself
#       when SCFA_PGO_REMAP is off or the copy cannot be made (no Python, no llvm-profdata beside the compiler).
option(SCFA_PGO_REMAP "With SCFA_PGO_PROFILE: fit the profile's source paths to this checkout first" ON)
# Functions no recorded game ran: "cold" keeps their zero counts (the compiler builds them as code that never runs),
# "local" leaves the file-local ones out of the copy and "all" every one (built as they would be without a profile).
set(SCFA_PGO_UNRUN "all" CACHE STRING "With SCFA_PGO_REMAP: functions the recording never ran are cold, local or all")
set_property(CACHE SCFA_PGO_UNRUN PROPERTY STRINGS cold local all)

function(scfa_pgo_local_profile out_var llvm_bin)
  set(${out_var} "${SCFA_PGO_PROFILE}" PARENT_SCOPE)
  if(NOT SCFA_PGO_REMAP)
    return()
  endif()
  set(_script "${PROJECT_SOURCE_DIR}/tools/pgo/remap_profile.py")
  find_package(Python3 COMPONENTS Interpreter QUIET)
  # Only the llvm-profdata that came with the compiler: a newer one writes a file this compiler cannot read.
  find_program(SCFA_LLVM_PROFDATA NAMES llvm-profdata HINTS "${llvm_bin}" NO_DEFAULT_PATH)
  if(NOT Python3_Interpreter_FOUND OR NOT SCFA_LLVM_PROFDATA OR NOT EXISTS "${_script}")
    message(WARNING "The profile is used as stored, so file-local functions build without profile data: fitting it "
                    "to this folder needs Python 3 (found: '${Python3_EXECUTABLE}'), llvm-profdata in ${llvm_bin} "
                    "(found: '${SCFA_LLVM_PROFDATA}') and ${_script}. -DSCFA_PGO_REMAP=OFF silences this.")
    return()
  endif()

  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_script}")
  get_filename_component(_name "${SCFA_PGO_PROFILE}" NAME_WLE)
  set(_local "${CMAKE_BINARY_DIR}/pgo/${_name}.local.profdata")
  # Where the build compiles the dependencies from. Some are fetched only after this fit; the script gives their
  # names the place they will have, so the copy does not depend on what is in that folder yet.
  set(_deps "${SCFA_DEPENDENCIES_DIR}")
  if(NOT _deps)
    set(_deps "${PROJECT_SOURCE_DIR}/dependencies")
  endif()
  # The copy is made again only when something it is made from changes, so a configure costs nothing otherwise.
  file(MD5 "${SCFA_PGO_PROFILE}" _profile_md5)
  file(MD5 "${_script}" _script_md5)
  set(_key "${_profile_md5} ${_script_md5} ${SCFA_LLVM_PROFDATA} ${PROJECT_SOURCE_DIR} ${_deps} ${SCFA_PGO_UNRUN}")
  set(_have "")
  if(EXISTS "${_local}" AND EXISTS "${_local}.key")
    file(READ "${_local}.key" _have)
  endif()
  if(NOT _have STREQUAL _key)
    execute_process(
      COMMAND "${Python3_EXECUTABLE}" "${_script}" --profdata "${SCFA_LLVM_PROFDATA}" --in "${SCFA_PGO_PROFILE}"
              --out "${_local}" --source-dir "${PROJECT_SOURCE_DIR}" --deps-dir "${_deps}"
              --unrun "${SCFA_PGO_UNRUN}"
      RESULT_VARIABLE _result
      OUTPUT_VARIABLE _said OUTPUT_STRIP_TRAILING_WHITESPACE
      ERROR_VARIABLE _error ERROR_STRIP_TRAILING_WHITESPACE)
    if(NOT _result EQUAL 0 OR NOT EXISTS "${_local}")
      message(WARNING "The profile is used as stored, so file-local functions build without profile data: "
                      "tools/pgo/remap_profile.py ended with '${_result}'.\n${_said}\n${_error}")
      return()
    endif()
    message(STATUS "${_said}")
    file(WRITE "${_local}.key" "${_key}")
  else()
    message(STATUS "remap_profile: the copy fitted to this folder is up to date")
  endif()
  set(${out_var} "${_local}" PARENT_SCOPE)
endfunction()
