# Locks between processes, each on a file that is there for nothing else. The system gives a lock back when the process
# that has it ends, however it ends.

# Engine addition: https://github.com/Draiget/scfa-re/issues/610
include_guard(GLOBAL)
cmake_policy(VERSION 3.25) # `cmake -P` has no project that says so, and functions keep the policies of their file
include("${CMAKE_CURRENT_LIST_DIR}/ScfaDelete.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/ScfaWriteFile.cmake")

# Sets <why> to what keeps this user from opening the lock <file>, with the remedy, as after a command with sudo; to ""
# when nothing does. file(LOCK) would end the script then, and only say "creation failed".
function(scfa_lock_closed why file)
  set(${why} "" PARENT_SCOPE)
  set(place "${file}")
  while(NOT EXISTS "${place}") # file(LOCK) makes the file and its folders
    get_filename_component(place "${place}" DIRECTORY)
  endwhile()
  if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.29)
    if(IS_WRITABLE "${place}")
      return()
    endif()
  else()
    execute_process(COMMAND test -w "${place}" RESULT_VARIABLE closed ERROR_QUIET)
    if(NOT closed EQUAL 1) # Windows has no `test`, and there the lock has the owner of its folder
      return()
    endif()
  endif()
  set(${why} "another user, who owns ${place}, as after a command with sudo. To repair that: \
sudo chown -R \"$(id -un)\" '${place}'" PARENT_SCOPE)
endfunction()

# Deletes the words beside the lock <file>. Who has a lock may write and delete them, so that is their proof.
function(_scfa_forget_holder file)
  get_filename_component(folder "${file}" DIRECTORY)
  scfa_made("${file}.holder")
  scfa_delete(kept "${folder}" "${file}.holder")
endfunction()

# Deletes the lock <file>, which nobody has and nobody can wait for.
function(scfa_delete_lock file)
  get_filename_component(folder "${file}" DIRECTORY)
  _scfa_forget_holder("${file}")
  scfa_delete(kept "${folder}" "${file}") # a lock is an empty file
endfunction()

# Notes that this process has the lock <file>, and for those who wait <who> that is. The words are in a file beside it,
# because the process would lose the lock when it closes the locked file.
function(_scfa_have_lock file who)
  _scfa_forget_holder("${file}") # of the last one, in case the new words cannot be written
  scfa_write_file(failed "${file}.holder" "${who}")
  set_property(GLOBAL APPEND PROPERTY SCFA_LOCKS "${file}")
endfunction()

# Sets <out> to the words of the other process that has the lock <file>, never to "": it may be writing them just now.
function(_scfa_lock_words out file)
  # Not file(READ), which ends this process when the other one deletes the file or keeps it closed.
  execute_process(COMMAND "${CMAKE_COMMAND}" -E cat "${file}.holder" OUTPUT_VARIABLE words ERROR_QUIET)
  if(words STREQUAL "")
    set(words "another process")
  endif()
  set(${out} "${words}" PARENT_SCOPE)
endfunction()

# Takes the lock <file> and sets <holder> to "", or else to the words of the process that has it. <who> are the words
# for this one. A lock that this process has already stays so.
function(scfa_try_lock holder file who)
  set(${holder} "" PARENT_SCOPE)
  get_property(locks GLOBAL PROPERTY SCFA_LOCKS)
  if(file IN_LIST locks)
    return()
  endif()
  scfa_lock_closed(why "${file}")
  if(why)
    set(${holder} "${why}" PARENT_SCOPE)
    return()
  endif()
  file(LOCK "${file}" GUARD PROCESS RESULT_VARIABLE busy TIMEOUT 0)
  if(busy)
    _scfa_lock_words(words "${file}")
    set(${holder} "${words}" PARENT_SCOPE)
  else()
    _scfa_have_lock("${file}" "${who}")
  endif()
endfunction()

# Sets <holder> like scfa_try_lock, but takes no lock and leaves no file behind.
function(scfa_lock_holder holder file)
  set(${holder} "" PARENT_SCOPE)
  get_property(locks GLOBAL PROPERTY SCFA_LOCKS)
  if(file IN_LIST locks OR NOT EXISTS "${file}")
    return()
  endif()
  scfa_lock_closed(why "${file}")
  if(why)
    set(${holder} "${why}" PARENT_SCOPE)
    return()
  endif()
  file(LOCK "${file}" GUARD PROCESS RESULT_VARIABLE busy TIMEOUT 0)
  if(busy)
    _scfa_lock_words(words "${file}")
    set(${holder} "${words}" PARENT_SCOPE)
  else()
    file(LOCK "${file}" RELEASE)
  endif()
endfunction()

# Takes the lock <file> as soon as the other process gives it back, however long that is.
function(scfa_wait_for_lock file who)
  file(LOCK "${file}" GUARD PROCESS)
  _scfa_have_lock("${file}" "${who}")
endfunction()

# Gives back the locks <files>... that this process has, without arguments every one.
function(scfa_release_locks)
  get_property(locks GLOBAL PROPERTY SCFA_LOCKS)
  set(files ${ARGV})
  if(NOT files)
    set(files ${locks})
  endif()
  foreach(file IN LISTS files)
    if(file IN_LIST locks)
      _scfa_forget_holder("${file}")
      file(LOCK "${file}" RELEASE)
      list(REMOVE_ITEM locks "${file}")
    endif()
  endforeach()
  set_property(GLOBAL PROPERTY SCFA_LOCKS "${locks}")
endfunction()
