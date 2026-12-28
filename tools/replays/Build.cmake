# Builds scfa_replays (README.md) for who starts it by hand, and for the jobs at GitHub, from any folder:
#
#   cmake -P tools/replays/Build.cmake
#   build/replays-tool/scfa_replays --help
#
# It takes half a minute the first time, and does nothing when no source of the program changed. It needs CMake, Ninja
# and a C++ compiler. `scfa test <how> replays` and `scfa profile` do this by themselves.

# Engine addition: https://github.com/Draiget/scfa-re/issues/908
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaPolicy.cmake" NO_POLICY_SCOPE)
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaSmallTool.cmake")

get_filename_component(ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
scfa_small_tool(program scfa_replays tools/replays "${ROOT}/build/replays-tool")
message(STATUS "${program}")
