# scfa_write_file(<failed> <file> <text>) gives <file> this text and sets <failed> to 0, or it leaves the file as it is
# and sets <failed> to something else. Nobody ever reads half of the text.
#
# For files that a build can do without. file(WRITE) ends the process that cannot open the file, and of a full disk it
# says nothing: the file is empty then. So another process writes, with this file as its script, and reads it again.

# Engine addition: https://github.com/Draiget/scfa-re/issues/641
cmake_policy(VERSION 3.25) # `cmake -P` has no project that says so, and functions keep the policies of their file
if(NOT CMAKE_SCRIPT_MODE_FILE STREQUAL CMAKE_CURRENT_LIST_FILE)
  function(scfa_write_file failed file text)
    execute_process(COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_CURRENT_FUNCTION_LIST_FILE}" -- "${file}" "${text}"
      RESULT_VARIABLE result OUTPUT_QUIET ERROR_QUIET)
    set(${failed} "${result}" PARENT_SCOPE)
  endfunction()
  return()
endif()

set(file "${CMAKE_ARGV4}")
set(text "${CMAKE_ARGV5}")
string(RANDOM LENGTH 8 random)
string(REGEX REPLACE "[^/]+$" ".\\0.${random}" made "${file}")
file(WRITE "${made}" "${text}")
file(READ "${made}" have)
if(NOT have STREQUAL text)
  file(REMOVE "${made}")
  message(FATAL_ERROR "The disk of ${file} is full")
endif()
file(RENAME "${made}" "${file}")
