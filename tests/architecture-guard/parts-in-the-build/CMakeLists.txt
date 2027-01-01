# scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
# Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#
# Whether the build takes the same parts from a declaration as the program, whatever stands in its comments and duties,
# compiles whatever the reader of C++ reads, and leaves no test out for its name.
# It gives whoever links the program's parts no way to its headers, either.

set(declaration "${CMAKE_CURRENT_BINARY_DIR}/architecture.module")
file(WRITE "${declaration}" [=[
module m
duty   One; two [three; four
layer  x # five; six \
use    x/c
part   x/a
duty   Seven]; eight \
use    x/b
part   x/b
]=])
architecture_guard_parts("${declaration}")
set(found "${PARTS}|${USES_x/a}|${USES_x/b}")
if(NOT found STREQUAL "x/a;x/b|x/c;x/b|x/c")
  message(FATAL_ERROR "The build takes other parts from ${declaration}: ${found}")
endif()

set(folder "${CMAKE_CURRENT_BINARY_DIR}/part")
set(sources a.c a.c++ a.c++m a.cc a.ccm a.cpp a.cppm a.cxx a.cxxm a.ixx a.m a.mm large.CPP)
set(headers a.h a.h++ a.hh a.hpp a.hxx a.inc a.inl a.ipp a.tcc a.tpp a.txx large.H)
foreach(file IN LISTS sources headers ITEMS a.txt a.hhh ah)
  file(WRITE "${folder}/${file}" "")
endforeach()
architecture_guard_code("${folder}")
set(expected "${sources};${headers}")
list(TRANSFORM expected PREPEND "${folder}/")
if(NOT "${SOURCES};${HEADERS}" STREQUAL expected)
  message(FATAL_ERROR "The build takes other files than the reader of C++: ${SOURCES};${HEADERS}")
endif()

set(folder "${CMAKE_CURRENT_BINARY_DIR}/tests")
foreach(file IN ITEMS a/OneTests.cpp a/OneTests.cc a/OneTest.cpp a/One.h Two.cpp TwoTests.cpp notes.txt)
  file(WRITE "${folder}/${file}" "")
endforeach()
architecture_guard_tests("${folder}")
set(expected Two.cpp a/OneTest.cpp a/OneTests.cc TwoTests.cpp a/OneTests.cpp)
list(TRANSFORM expected PREPEND "${folder}/")
if(NOT "${NO_TESTS};${TESTS}" STREQUAL expected)
  message(FATAL_ERROR "The build leaves out or takes other tests: ${NO_TESTS};${TESTS}")
endif()

foreach(property IN ITEMS INTERFACE_INCLUDE_DIRECTORIES INTERFACE_LINK_LIBRARIES)
  get_target_property(handed architecture_guard_parts_of_program ${property})
  if(handed)
    message(FATAL_ERROR "architecture_guard_parts_of_program hands on more than objects: ${property} is ${handed}")
  endif()
endforeach()
