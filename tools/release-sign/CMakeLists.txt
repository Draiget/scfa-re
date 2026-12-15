# scfa-release-sign (issue #648): the release workflow signs release.json with it, through the same code and key the
# game and scfa-re-setup check the signature with (src/update/ReleaseSigning.h).

add_executable(scfa_release_sign ReleaseSign.cpp)
target_link_libraries(scfa_release_sign PRIVATE scfa_update scfa_codegen)
set_target_properties(scfa_release_sign PROPERTIES OUTPUT_NAME "scfa-release-sign" FOLDER "tools")
