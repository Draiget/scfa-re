# Map formats (docs/mapformat/), included by tests/CMakeLists.txt (Windows) and cmake/FafPosix.cmake (Linux, macOS).
# The container reader, chunk decoders and the Classic bridge are standard C++ only, so each test is built from the
# sources it exercises and not from the engine. The expected text of the golden maps is read relative to this folder,
# which is the working directory; the maps themselves are binary and not in git, so the fixture mapformat_golden_maps
# writes them with tools/mapformat/make_golden.py into the build folder first.
set(_mapformat_test_dir ${CMAKE_CURRENT_LIST_DIR})

function(faf_mapformat_test name)
  set(_target faf_mapformat_${name}_tests)
  set(_sources)
  foreach(_file ${ARGN})
    list(APPEND _sources ${PROJECT_SOURCE_DIR}/src/moho/sim/mapformat/${_file})
  endforeach()
  add_executable(${_target} EXCLUDE_FROM_ALL ${_mapformat_test_dir}/${name}Tests.cpp ${_sources})
  target_include_directories(${_target} PRIVATE ${PROJECT_SOURCE_DIR}/src)
  target_compile_features(${_target} PRIVATE cxx_std_20)
  target_link_libraries(${_target} PRIVATE gtest_main)
  set_target_properties(${_target} PROPERTIES FOLDER "Tests/MapFormat")
  if(MSVC)
    target_compile_options(${_target} PRIVATE /EHsc)
  endif()
  add_test(NAME mapformat_${name} COMMAND ${_target} WORKING_DIRECTORY ${_mapformat_test_dir})
  set_tests_properties(mapformat_${name} PROPERTIES LABELS "MapFormat")
endfunction()

faf_mapformat_test(Smoke Hash.cpp)
faf_mapformat_test(Inflate Inflate.cpp)
faf_mapformat_test(Container Hash.cpp Inflate.cpp MapFormat.cpp MapContainer.cpp MapDump.cpp World3DChunks.cpp)
faf_mapformat_test(SimChunks Hash.cpp SimChunks.cpp)
faf_mapformat_test(RenderChunks Hash.cpp RenderChunks.cpp)
faf_mapformat_test(World3DChunks Hash.cpp World3DChunks.cpp)
faf_mapformat_test(World3DSim Hash.cpp SimChunks.cpp)
faf_mapformat_test(Scatter Hash.cpp Scatter.cpp)
faf_mapformat_test(Golden Hash.cpp Inflate.cpp MapFormat.cpp MapContainer.cpp MapDump.cpp SimChunks.cpp RenderChunks.cpp
  World3DChunks.cpp Scatter.cpp)
faf_mapformat_test(ClassicExport Hash.cpp Inflate.cpp MapFormat.cpp MapContainer.cpp SimChunks.cpp RenderChunks.cpp
  ExtendedMap.cpp ClassicExport.cpp)

# The Python the build already found for its other Python tests (cmake/FafPosix.cmake: SCFA_PYTHON3), else CMake's.
set(_mapformat_python "")
if(SCFA_PYTHON3)
  set(_mapformat_python ${SCFA_PYTHON3})
else()
  find_package(Python3 3.8 COMPONENTS Interpreter QUIET)
  if(Python3_Interpreter_FOUND)
    set(_mapformat_python ${Python3_EXECUTABLE})
  endif()
endif()
set(_mapformat_golden_dir ${PROJECT_BINARY_DIR}/tests/mapformat/golden)
if(_mapformat_python)
  add_test(NAME mapformat_golden_maps
    COMMAND ${_mapformat_python} ${PROJECT_SOURCE_DIR}/tools/mapformat/make_golden.py --out ${_mapformat_golden_dir})
  add_test(NAME mapformat_reference COMMAND ${_mapformat_python} ${_mapformat_test_dir}/test_reference.py
    WORKING_DIRECTORY ${_mapformat_test_dir})
  set_tests_properties(mapformat_golden_maps PROPERTIES FIXTURES_SETUP mapformat_golden LABELS "MapFormat")
  set_tests_properties(mapformat_Golden mapformat_ClassicExport mapformat_reference PROPERTIES
    FIXTURES_REQUIRED mapformat_golden ENVIRONMENT "MAPFORMAT_GOLDEN_DIR=${_mapformat_golden_dir}" LABELS "MapFormat")
else()
  # Without Python there are no golden maps: the two tests that read them can't run.
  message(STATUS "Python 3 not found: mapformat_Golden and mapformat_ClassicExport are disabled")
  set_tests_properties(mapformat_Golden mapformat_ClassicExport PROPERTIES DISABLED TRUE)
endif()
