# A program with a sanitizer starts with the build's own compiler and names a planted fault: the libraries of the sanitizers
# are fetched with LLVM (cmake/ScfaBringTools.cmake, https://github.com/Draiget/scfa-re/issues/1220). ctest runs it as
# `sanitizers_start` on macOS:
#
#   cmake -DCOMPILER=<clang> -DSDK=<the macOS SDK> -DWORK=<a folder of its own> -P tests/launch/sanitizers.cmake
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaPolicy.cmake" NO_POLICY_SCOPE)

function(expect name option says)
  file(WRITE "${WORK}/${name}.c" "${ARGN}")
  set(program "${WORK}/${name}")
  execute_process(COMMAND "${COMPILER}" --no-default-config -isysroot "${SDK}" -g -O0 -pthread ${option} "${program}.c"
    -o "${program}" RESULT_VARIABLE status OUTPUT_VARIABLE said ERROR_VARIABLE said)
  if(NOT status EQUAL 0)
    message(SEND_ERROR "${name} is not built with ${option}:\n${said}")
    return()
  endif()
  execute_process(COMMAND "${program}" RESULT_VARIABLE status OUTPUT_VARIABLE said ERROR_VARIABLE said TIMEOUT 60)
  if(status EQUAL 0 OR NOT said MATCHES "${says}")
    message(SEND_ERROR "${name} does not name the planted fault (${says}). It ended with ${status} and said:\n${said}")
  endif()
endfunction()

expect(memory -fsanitize=address "AddressSanitizer: heap-use-after-free" [[
#include <stdlib.h>
int main(void) {
  volatile int* place = malloc(sizeof(int));
  free((void*)place);
  return *place;
}
]])
expect(races -fsanitize=thread "ThreadSanitizer: data race" [[
#include <pthread.h>
int shared;
void* add(void* none) {
  for (int i = 0; i < 100000; ++i) ++shared;
  return none;
}
int main(void) {
  pthread_t one;
  pthread_t two;
  pthread_create(&one, 0, add, 0);
  pthread_create(&two, 0, add, 0);
  pthread_join(one, 0);
  pthread_join(two, 0);
  return 0;
}
]])
