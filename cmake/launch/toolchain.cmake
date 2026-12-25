# Runs a toolchain file outside a build, for `health`: cmake -DTOOLCHAIN=<file> -P cmake/launch/toolchain.cmake
# A build includes it after the version of CMakeLists.txt; a script has to say one itself.
include("${CMAKE_CURRENT_LIST_DIR}/../ScfaPolicy.cmake" NO_POLICY_SCOPE)
include("${TOOLCHAIN}")
get_property(other GLOBAL PROPERTY SCFA_OTHER_THAN_RELEASED)
list(REMOVE_DUPLICATES other)
foreach(line IN LISTS other)
  message(STATUS "differs: ${line}") # cmake/launch/commands/health.cmake reads it
endforeach()
