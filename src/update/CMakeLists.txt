# scfa_update: what the game's launcher and scfa-re-setup (tools/setup) share to install and update the engine and
# FAF's game files (issue #648): the download that goes on after the network drops, FAF's file list and its checked
# downloads, fa_path.lua, the game's sign-in folder and FAF's servers, the release key with its signature check, and
# the rules for which release to install. Built on scfa_online (FAF's sign-in, HTTP, JSON, the sealed token store).
# Engine addition, not recovered code.

add_library(scfa_update STATIC
  FafGameFiles.cpp
  FafServers.cpp
  ReleaseSigning.cpp
  ResumableDownload.cpp
  UpdateRules.cpp
  Utf8Path.cpp)
target_include_directories(scfa_update PUBLIC "${PROJECT_SOURCE_DIR}/src")
# Monocypher: the release key's Ed25519 signature; Mbed TLS: MD5 and SHA-256 of the files.
target_link_libraries(scfa_update PUBLIC scfa_online scfa_monocypher PRIVATE scfa_mbedtls scfa_codegen)
set_target_properties(scfa_update PROPERTIES FOLDER "net")
