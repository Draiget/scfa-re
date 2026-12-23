# Where the Android NDK is and which release it is: for the toolchains (android-common.cmake) and for
# `scfa check`, which says before a build that it is missing.

cmake_policy(VERSION 3.25) # `cmake -P` has no project that says so, and functions keep the policies of their file

include("${CMAKE_CURRENT_LIST_DIR}/android-pins.cmake")

# Sets <out> to the folder of the pinned release under an SDK, else to that of ANDROID_NDK_ROOT or ANDROID_NDK_HOME,
# which often name another release, e.g. on CI runners. "" without any.
function(scfa_find_android_ndk out)
  set(folders "")
  # The last three are Android Studio's default SDK locations on Windows, macOS and Linux.
  foreach(sdk IN ITEMS "ANDROID_HOME" "ANDROID_SDK_ROOT" "LOCALAPPDATA:/Android/Sdk" "HOME:/Library/Android/sdk"
      "HOME:/Android/Sdk")
    string(REGEX MATCH "^([A-Z_]+):?(.*)$" sdk "${sdk}")
    if(DEFINED ENV{${CMAKE_MATCH_1}})
      list(APPEND folders "$ENV{${CMAKE_MATCH_1}}${CMAKE_MATCH_2}/ndk/${SCFA_ANDROID_PINNED_NDK_REVISION}")
    endif()
  endforeach()
  foreach(folder IN LISTS folders ITEMS "$ENV{ANDROID_NDK_ROOT}" "$ENV{ANDROID_NDK_HOME}")
    if(folder AND EXISTS "${folder}/build/cmake/android.toolchain.cmake")
      set(${out} "${folder}" PARENT_SCOPE)
      return()
    endif()
  endforeach()
  set(${out} "" PARENT_SCOPE)
endfunction()

# Sets <out> to the revision of the NDK in <folder>.
function(scfa_android_ndk_revision out folder)
  file(STRINGS "${folder}/source.properties" revision REGEX "^Pkg\\.Revision")
  string(REGEX REPLACE "^Pkg\\.Revision *= *" "" revision "${revision}")
  set(${out} "${revision}" PARENT_SCOPE)
endfunction()
