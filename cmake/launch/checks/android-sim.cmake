# The simulation's arithmetic built for Android. Its programs run on a Linux with the same processor.
scfa_check_only_on_github("the build for x64 runs there after a merge, not for a pull request" "build/android-x64-release/")
scfa_check_needs(ANDROID)
scfa_check_configure(android-arm64-release -DSCFA_ANDROID_STATIC_EXECUTABLES=ON)
scfa_check_build(android-arm64-release)
scfa_check_run(cmake "-DBUILD=${SCFA_CHECK_BUILD}" -P cmake/ScfaPgoShare.cmake)
scfa_check_needs(SYSTEM linux MACHINE arm64)
scfa_check_run("${SCFA_CHECK_BUILD}/scfa-linux-toolchain-check")
scfa_check_run("${SCFA_CHECK_BUILD}/scfa_sim_math_tests" "${SCFA_ROOT}/tests/sim_math/golden.txt"
  --known "${SCFA_ROOT}/tests/sim_math/known_android-arm64.txt")
scfa_check_run("${SCFA_CHECK_BUILD}/scfa_x87_soft_tests")
scfa_check_run("${SCFA_CHECK_BUILD}/scfa_jobstream_tests" --gtest_repeat=20)
