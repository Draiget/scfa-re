# scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
# Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#
# Which files are the software x87 math (legacy/math/X87Soft.h), how they are compiled, and what keeps it so. It is the
# one place for these settings: each has a row with its measurement in
# https://github.com/Draiget/scfa-re/blob/master/docs/X87_MATH.md#compiler-settings
#
#   SCFA_X87_SOFT_SOURCES        the software routines.
#   SCFA_X87_TESTING_SOURCES     what the tests and tools add to them: fa::x87::testing.
#   scfa_x87_codegen_options()   sets the options, once, for every target of the directory that compiles these files.
#   scfa_x87_codegen_guards()    adds their tests, and the same checks to the builds of the simulation and the engine.

set(SCFA_X87_SOFT_SOURCES
  "${PROJECT_SOURCE_DIR}/src/legacy/math/x87/X87SoftAngles.cpp"
  "${PROJECT_SOURCE_DIR}/src/legacy/math/x87/X87SoftArithmetic.cpp"
  "${PROJECT_SOURCE_DIR}/src/legacy/math/x87/X87SoftLogExp.cpp"
  "${PROJECT_SOURCE_DIR}/src/legacy/math/x87/X87SoftTrig.cpp")
set(SCFA_X87_TESTING_SOURCES "${PROJECT_SOURCE_DIR}/tests/x87_soft/X87SoftTesting.cpp")

# GUARDED(speed): every option below, and that they are the source file's own.
#   Why: a source file's options follow the target's and the directory's, so they win whatever the build sets, and
#     each target that compiles the files gets the same: the game, its tests and the comparison with an Intel CPU.
#   Evidence: https://github.com/Draiget/scfa-re/blob/master/docs/X87_MATH.md#compiler-settings
#   Guard: x87_compile_commands names each option in its own list and reads the final command of every target:
#     https://github.com/Draiget/scfa-re/blob/master/cmake/ScfaCheckX87Commands.cmake
#   To change it: compare the bits (scfa_x87_soft_digest, scfa_x87_fast_proof) and the time of every routine, then
#     update this file, the doc entry and the guard together.
# No -mcpu, -mtune or -march here: link-time optimization inlines a function only into one with the same processor
# options, so an own one would keep every routine a call. They belong to all files (cmake/ScfaCodegen.cmake).
function(scfa_x87_codegen_options)
  set(_options
    # The highest level that keeps IEEE arithmetic. On its own no faster than -O2 on an Apple M4.
    $<$<NOT:$<CONFIG:Debug>>:-O3>
    # A profiler can tell the kernels inlined into a routine apart. The code is the same byte for byte.
    $<$<CONFIG:Release>:-gline-tables-only>
    # No routine reads errno, so a square root needs no call beside its instruction. Other files keep errno.
    -fno-math-errno
    # A routine and a loop start on a boundary the processor fetches whole. No difference measured on an Apple M4.
    -falign-functions=64
    -falign-loops=32
    # No difference measured: the fast paths have no loops. For the exact model's, on compilers that unroll less.
    -funroll-loops
    # Calls between the routines stay direct. No difference in the code of an executable.
    -fvisibility=hidden
    # Security options of a distribution's or the NDK's defaults, which cost a store and a compare per call. The files
    # handle numbers only: they have no buffer that input could overrun.
    -fno-stack-protector
    -ftrivial-auto-var-init=uninitialized
    # The exact model in few functions, in the cold section. A smaller value is slower, a larger one no faster.
    -mllvm -inline-threshold=5000)
  if(SCFA_ARCH_ARM64)
    # Shared instruction sequences would become calls inside the fast paths. No difference at -O3 today.
    list(APPEND _options -mno-outline)
  endif()
  if(NOT APPLE AND NOT WIN32)
    # ELF: a function of the files is never replaced by another library's of that name, so it can be inlined.
    list(APPEND _options -fno-semantic-interposition)
    if(NOT SCFA_ARCH_ARM64)
      # x86-64: the compiler runtime is called through its address, without a jump in between.
      list(APPEND _options -fno-plt)
    endif()
  endif()
  # For cmake/ScfaCheckX87Commands.cmake, which allows these files no other option than those above and
  # cmake/ScfaCodegen.cmake's. Not for a multi-configuration generator: the file would differ between configurations.
  get_property(_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
  if(NOT _multi_config)
    file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/codegen-x87.txt" CONTENT "$<JOIN:${_options},\n>\n")
  endif()
  set(_sources ${SCFA_X87_SOFT_SOURCES} ${SCFA_X87_TESTING_SOURCES})
  set_property(SOURCE ${_sources} APPEND PROPERTY COMPILE_OPTIONS ${_options})
  # A precompiled header is built with the target's options and is refused by a file with others.
  set_property(SOURCE ${_sources} PROPERTY SKIP_PRECOMPILE_HEADERS ON)
endfunction()

function(scfa_x87_codegen_guards)
  if(APPLE)
    set(_platform Apple)
  elseif(ANDROID)
    set(_platform Android)
  else()
    set(_platform Linux)
  endif()
  if(SCFA_ARCH_ARM64)
    set(_arch arm64)
  else()
    set(_arch x86_64)
  endif()

  # The options of every command that compiles the kernels.
  get_property(_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
  set(_commands "${CMAKE_COMMAND}" "-DROOT=${PROJECT_SOURCE_DIR}" "-DBUILD=${CMAKE_BINARY_DIR}"
    "-DPLATFORM=${_platform}" "-DARCH=${_arch}" "-DCONFIG=$<CONFIG>" "-DMULTI_CONFIG=${_multi_config}"
    -P "${PROJECT_SOURCE_DIR}/cmake/ScfaCheckX87Commands.cmake")
  add_test(NAME x87_compile_commands COMMAND ${_commands})
  # Which files may include which, and the marks in the sources.
  set(_layers "${CMAKE_COMMAND}" "-DROOT=${PROJECT_SOURCE_DIR}"
    -P "${PROJECT_SOURCE_DIR}/cmake/ScfaCheckX87Layers.cmake")
  add_test(NAME x87_layers COMMAND ${_layers})
  # Before the simulation and the software compile, so every program that contains one is checked, whichever is built.
  add_custom_target(scfa_x87_settings_gate COMMAND ${_commands} COMMAND ${_layers}
    COMMENT "Checking the settings of the software x87"
    VERBATIM)
  add_dependencies(scfa_sim scfa_x87_settings_gate)
  add_dependencies(scfa_x87_soft scfa_x87_settings_gate)

  # Each header of legacy/math/x87 compiles alone, so a file includes what it uses and no order of includes matters.
  scfa_glob_pattern(_root "${PROJECT_SOURCE_DIR}")
  file(GLOB _headers CONFIGURE_DEPENDS RELATIVE "${PROJECT_SOURCE_DIR}/src" "${_root}/src/legacy/math/x87/*/*.h")
  foreach(_header IN LISTS _headers)
    string(REGEX REPLACE "^legacy/math/x87/(.*)\\.h$" "${CMAKE_BINARY_DIR}/x87_headers/\\1.cpp" _alone "${_header}")
    file(CONFIGURE OUTPUT "${_alone}" CONTENT "#include \"${_header}\"\n")
    target_sources(scfa_x87_fast_tests PRIVATE "${_alone}")
  endforeach()

  # The machine code. Only an optimized build has the shape, and only ARM64 always has the fast paths.
  set(_shape "")
  # Not for a multi-configuration generator, whose Debug objects have no shape.
  string(TOUPPER "${CMAKE_BUILD_TYPE}" _config)
  get_directory_property(_directory_options COMPILE_OPTIONS)
  if(SCFA_ARCH_ARM64 AND CMAKE_OBJDUMP AND NOT _multi_config AND NOT _config STREQUAL "DEBUG"
      AND NOT "${CMAKE_CXX_FLAGS} ${CMAKE_CXX_FLAGS_${_config}} ${_directory_options}" MATCHES
        "-fsanitize|-f(cs-)?profile-generate|-fprofile-instr|-fcoverage")
    set(_shape "${CMAKE_COMMAND}" "-DOBJDUMP=${CMAKE_OBJDUMP}" "-DNM=${CMAKE_NM}" "-DAPPLE_NAMES=$<BOOL:${APPLE}>"
      "-DCOMPILER=${CMAKE_CXX_COMPILER}" "-DTARGET=${CMAKE_CXX_COMPILER_TARGET}")
    set(_shape_script -P "${PROJECT_SOURCE_DIR}/cmake/ScfaCheckX87Shape.cmake")
    set(_shape_arguments
      "-DOBJECTS=$<JOIN:$<TARGET_OBJECTS:scfa_x87_soft>,|>" ${_shape_script})
    add_test(NAME x87_codegen_shape COMMAND ${_shape} ${_shape_arguments})
    add_custom_target(scfa_x87_codegen_gate COMMAND ${_shape} ${_shape_arguments}
      DEPENDS scfa_x87_soft
      COMMAND_EXPAND_LISTS
      COMMENT "Checking the machine code of the software x87"
      VERBATIM)
    add_dependencies(headless scfa_x87_codegen_gate)
    if(TARGET scfa_client)
      add_dependencies(scfa_client scfa_x87_codegen_gate)
    endif()
  endif()

  # The routines where the compiler sees their bodies and constant operands, as with link-time optimization.
  set(_visible "${PROJECT_SOURCE_DIR}/tests/x87_soft/X87VisibleTests.cpp")
  add_executable(scfa_x87_visible_tests EXCLUDE_FROM_ALL "${_visible}")
  target_compile_definitions(scfa_x87_visible_tests PRIVATE SCFA_X87_VISIBLE_SOURCE=1)
  set(_targets scfa_x87_visible_tests)
  # The same through the linker, where it can.
  include(CheckCXXSourceCompiles)
  set(CMAKE_REQUIRED_FLAGS "-flto=thin")
  set(CMAKE_REQUIRED_LINK_OPTIONS "-flto=thin")
  check_cxx_source_compiles("int main() { return 0; }" SCFA_X87_LINKS_THINLTO)
  if(SCFA_X87_LINKS_THINLTO)
    add_executable(scfa_x87_thinlto_tests EXCLUDE_FROM_ALL "${_visible}"
      ${SCFA_X87_SOFT_SOURCES} ${SCFA_X87_TESTING_SOURCES})
    target_compile_options(scfa_x87_thinlto_tests PRIVATE -flto=thin)
    target_link_options(scfa_x87_thinlto_tests PRIVATE -flto=thin)
    list(APPEND _targets scfa_x87_thinlto_tests)
    if(_shape)
      # The bitcode of the routines keeps the shape in the machine code the linker makes of it.
      add_test(NAME x87_codegen_shape_thinlto COMMAND ${_shape}
        "-DOBJECTS=$<JOIN:$<FILTER:$<TARGET_OBJECTS:scfa_x87_thinlto_tests>,INCLUDE,legacy/math/x87/>,|>"
        ${_shape_script})
      list(APPEND _names x87_codegen_shape_thinlto)
    endif()
  endif()
  foreach(_target IN LISTS _targets)
    target_include_directories(${_target} PRIVATE "${PROJECT_SOURCE_DIR}/src")
    target_compile_options(${_target} PRIVATE "SHELL:-include platform/PlatformDefines.h")
    target_link_libraries(${_target} PRIVATE scfa_codegen gtest_main)
    string(REGEX REPLACE "^scfa_(.*)_tests$" "\\1" _name ${_target})
    add_test(NAME ${_name} COMMAND ${_target})
    set_target_properties(${_target} PROPERTIES FOLDER "Tests/Sim")
    list(APPEND _names ${_name})
  endforeach()

  if(_shape)
    list(APPEND _names x87_codegen_shape)
  endif()
  set_tests_properties(x87_compile_commands x87_layers ${_names} PROPERTIES LABELS "Sim")
endfunction()
