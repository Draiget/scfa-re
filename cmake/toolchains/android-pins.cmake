# Added in our engine implementation (Android port): the NDK the Android builds
# are made with.
#
# The Android toolchains (android-arm64.cmake, android-x64.cmake, the
# android-*-release presets) compile the simulation with the NDK's clang
# against bionic. The NDK release is pinned, as linux-clang-pins.cmake pins
# the Linux toolchain, so every build of a commit is the same binary;
# android-common.cmake refuses another release unless
# SCFA_ANDROID_ALLOW_UNPINNED_NDK is ON.
#
#   The release is the row ANDROID ndk of cmake/settings/tools.cmake. `sdkmanager "ndk;<release>"` installs it. Its
#   libc++ is linked statically (ANDROID_STL=c++_static).
#
# API level 26 (Android 8.0): the programs call no bionic function newer than
# that. A higher level would let the code call the ones it goes without now
# (platform/posix/Backtrace.h, SystemPosix.cpp's thread affinity,
# remote/net/Handshake.cpp's random bytes).

include("${CMAKE_CURRENT_LIST_DIR}/../ScfaTools.cmake")
scfa_tool_of(SCFA_ANDROID_PINNED_NDK_REVISION ANDROID ndk RELEASE)
set(SCFA_ANDROID_API_LEVEL 26)
