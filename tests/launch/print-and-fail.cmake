# Prints the file that the last argument names and ends with an error: short-output.cmake's program that fails.
math(EXPR last "${CMAKE_ARGC} - 1")
execute_process(COMMAND "${CMAKE_COMMAND}" -E cat "${CMAKE_ARGV${last}}")
cmake_language(EXIT 8)
