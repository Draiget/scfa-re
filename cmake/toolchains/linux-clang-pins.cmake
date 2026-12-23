# Added in our engine implementation (dedicated-server plan WPL.1): the Linux toolchain
# the simulation's cross-platform parity is checked with.
#
# The Linux build (linux-clang-x64.cmake, the linux-clang-x64-release preset)
# compiles the simulation for the headless server and the client. Its results
# must equal the Windows builds' bit for bit, so the compiler and C++ library
# that produce them are pinned, as docker/deps.lock.json pins the Windows
# dependency baselines. linux-clang-x64.cmake refuses to configure with another
# clang or glibc release unless SCFA_LINUX_ALLOW_UNPINNED_TOOLCHAIN is ON (for
# trying a new compiler; such a build is not a parity build).
#
# One toolchain for every Linux build (the server, the parity and sanitizer
# runs, the downloadable client), installed by tools/linux/toolchain.sh and
# tools/linux/Dockerfile. The versions are the rows LINUX llvm, image and glibc of cmake/settings/tools.cmake.
#
#   LLVM      clang, lld, libc++, libc++abi and libunwind from https://apt.llvm.org/. libc++ and libc++abi are linked
#             statically, so a program runs where neither is installed. llvm-ar and llvm-ranlib are for ThinLTO, the
#             profile runtime for `scfa profile`, the sanitizer runtime for the linux-clang-x64-asan preset
#   the rest  CMake and Ninja of their own releases, as Ubuntu's are older; Python 3, binutils and make (FFmpeg's
#             build) are Ubuntu's

include("${CMAKE_CURRENT_LIST_DIR}/../ScfaTools.cmake")
scfa_tool_of(SCFA_LINUX_PINNED_CLANG_VERSION LINUX llvm RELEASE)
scfa_tool_of(SCFA_LINUX_PINNED_GLIBC_VERSION LINUX glibc RELEASE)
string(REGEX MATCH "^[0-9]+" _scfa_llvm_major "${SCFA_LINUX_PINNED_CLANG_VERSION}")
set(SCFA_LINUX_PINNED_LLVM_ROOT "/usr/lib/llvm-${_scfa_llvm_major}")
