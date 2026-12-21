# Header-only GLI package for the NSBridge OHOS build.
# NSBRIDGE_DEPS_ROOT is supplied by scripts/configure-engine.ps1.
if(NOT DEFINED NSBRIDGE_DEPS_ROOT)
    message(FATAL_ERROR "NSBRIDGE_DEPS_ROOT is not set. Use scripts/configure-engine.ps1 or pass -DNSBRIDGE_DEPS_ROOT=<workspace>.")
endif()

set(_nsbridge_gli_include "${NSBRIDGE_DEPS_ROOT}/gli-g-truc")
if(NOT EXISTS "${_nsbridge_gli_include}/gli/gli.hpp")
    message(FATAL_ERROR "GLI headers were not found under ${_nsbridge_gli_include}. Expected the g-truc GLI headers.")
endif()

if(NOT TARGET gli)
    add_library(gli INTERFACE IMPORTED)
    set_target_properties(gli PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${_nsbridge_gli_include}"
        INTERFACE_LINK_LIBRARIES "glm::glm"
    )
endif()
if(NOT TARGET gli::gli)
    add_library(gli::gli INTERFACE IMPORTED)
    set_target_properties(gli::gli PROPERTIES
        INTERFACE_LINK_LIBRARIES "gli"
    )
endif()

unset(_nsbridge_gli_include)
