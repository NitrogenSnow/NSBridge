# Create gitinfo.cpp
set(GIT_PRE_CONFIGURE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/gitinfo/gitinfo.cpp.in")
set(GIT_POST_CONFIGURE_FILE "${CMAKE_CURRENT_BINARY_DIR}/gitinfo.cpp")

if(OHOS)
    # GeneralsX @build OHOS port 20/12/2026 The upstream git_watcher adds an
    # always-run target that executes `git status --porcelain` on every build.
    # This checkout is a partial clone, so that status check triggers a lazy
    # fetch from GitHub. Use fixed configure-time gitinfo values for OHOS
    # instead and do not create the check_git target.
    set(GIT_HEAD_SHA1 "unknown")
    set(GIT_HEAD_SHORT_SHA1 "unknown")
    set(GIT_COMMIT_DATE_ISO8601 "1970-01-01 00:00:00 +0000")
    set(GIT_AUTHOR_NAME "unknown")
    set(GIT_TAG "")
    set(GIT_COMMIT_TSTAMP 0)
    set(GIT_IS_DIRTY false)
    set(GIT_RETRIEVED_STATE false)
    set(GIT_REV_LIST_COUNT 0)
    configure_file("${GIT_PRE_CONFIGURE_FILE}" "${GIT_POST_CONFIGURE_FILE}" @ONLY)
else()
    include(gitinfo/git_watcher.cmake)
endif()

# Create resources library
add_library(resources STATIC)

target_sources(resources PRIVATE
    "${CMAKE_CURRENT_BINARY_DIR}/gitinfo.cpp"
    gitinfo/gitinfo.h
)

target_include_directories(resources PUBLIC
    gitinfo
)

# Add resources (optional)
if (MSVC_IDE)
    target_sources(resources PRIVATE
        visualstudio/asciistring.natvis
        visualstudio/stllist.natvis
        visualstudio/stlvector.natvis
        visualstudio/unicodestring.natvis
    )
endif()
