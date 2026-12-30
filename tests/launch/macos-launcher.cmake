# Run the Mac app's launcher with a stand-in for the game, from outside both the app and FAF's folder.
#   cmake -DWORK=<a folder of its own> -P tests/launch/macos-launcher.cmake
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaPolicy.cmake" NO_POLICY_SCOPE)
if(NOT IS_ABSOLUTE "${WORK}")
  message(FATAL_ERROR "Give WORK the full path of a folder for the launcher test")
endif()
set(app "${WORK}/Mac app")
set(bin "${WORK}/FAF data/bin")
set(home "${WORK}/Player")
file(MAKE_DIRECTORY "${app}" "${bin}" "${home}")
set(launcher_log "${home}/Library/Logs/scfa-re/launcher.log")
file(REMOVE "${launcher_log}")
set(SCFA_APP_GAME_VERSIONS "1234,1236")
configure_file("${CMAKE_CURRENT_LIST_DIR}/../../tools/release/macos/launcher.sh" "${app}/ForgedAlliance" @ONLY)
file(WRITE "${app}/scfa_client" [=[#!/bin/bash
printf '%s\n' "$PWD" "$@"
exit 17
]=])
file(CHMOD "${app}/scfa_client" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
file(WRITE "${bin}/init.lua" "")
file(WRITE "${bin}/ForgedAlliance.exe" "")
file(WRITE "${bin}/../fa_path.lua" "GameType = \"faf\"\nGameVersion = \"1236\"\n")
set(ENV{HOME} "${home}")
# If the launcher falls through to first-time setup, never show a dialog.
file(CREATE_LINK "/usr/bin/false" "${app}/osascript" SYMBOLIC)
set(ENV{PATH} "${app}:$ENV{PATH}")
set(log "${WORK}/game log.txt")
set(args /log "${log}" /gpgnet 127.0.0.1:1234 /savereplay "a replay")
execute_process(COMMAND bash "${app}/ForgedAlliance" "${bin}/ForgedAlliance.exe" /init init.lua ${args}
  WORKING_DIRECTORY "${WORK}" RESULT_VARIABLE rc OUTPUT_VARIABLE actual)
list(JOIN args "\n" passed)
if(NOT rc EQUAL 17 OR NOT actual STREQUAL "${bin}\n/init\n${bin}/init.lua\n${passed}\n")
  message(FATAL_ERROR "FAF did not get the game's exit code, folder and arguments. Exit ${rc}, output: ${actual}")
endif()
if(EXISTS "${launcher_log}")
  message(FATAL_ERROR "A launch from FAF ran the app's own setup")
endif()

# Without the exe argument the same launcher still prepares its own init folder as it does from Finder.
file(WRITE "${home}/Games/scfa/ForgedAlliance/gamedata/units.scd" "")
file(WRITE "${home}/.faforever/bin/init_faf.lua" "")
file(WRITE "${home}/.faforever/gamedata/lua.nx2" "")
execute_process(COMMAND bash "${app}/ForgedAlliance" RESULT_VARIABLE rc)
if(NOT rc EQUAL 17 OR NOT EXISTS "${home}/Library/Caches/scfa-re/init/bin/init_faf.lua")
  message(FATAL_ERROR "Opening the app on its own did not start the game with the app's init file")
endif()

function(expect_refused mod version init reason)
  file(WRITE "${bin}/../fa_path.lua" "GameType = \"${mod}\"\nGameVersion = \"${version}\"\n")
  execute_process(COMMAND bash "${app}/ForgedAlliance" "${bin}/ForgedAlliance.exe" /init "${init}"
    RESULT_VARIABLE rc ERROR_VARIABLE error)
  if(NOT rc EQUAL 1 OR NOT error MATCHES "${reason}")
    message(FATAL_ERROR "Expected a refusal naming ${reason}, got exit ${rc}: ${error}")
  endif()
endfunction()

expect_refused(faf 1235 init.lua 1235) # Between two tested versions.
expect_refused(other 1236 init.lua other)
expect_refused(faf 1236 other.lua "/init init.lua")
