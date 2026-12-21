# Header-only GLM package for the NSBridge OHOS build.
# NSBRIDGE_DEPS_ROOT is supplied by scripts/configure-engine.ps1.
if(NOT DEFINED NSBRIDGE_DEPS_ROOT)
    message(FATAL_ERROR "NSBRIDGE_DEPS_ROOT is not set. Use scripts/configure-engine.ps1 or pass -DNSBRIDGE_DEPS_ROOT=<workspace>.")
endif()

set(_nsbridge_glm_include "${NSBRIDGE_DEPS_ROOT}/glm")
if(NOT EXISTS "${_nsbridge_glm_include}/glm/glm.hpp")
    message(FATAL_ERROR "GLM headers were not found under ${_nsbridge_glm_include}. Expected a GLM 1.0.1 checkout.")
endif()

if(NOT TARGET glm::glm)
    add_library(glm::glm INTERFACE IMPORTED)
    set_target_properties(glm::glm PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${_nsbridge_glm_include}"
    )
endif()
if(NOT TARGET glm)
    add_library(glm INTERFACE IMPORTED)
    set_target_properties(glm PROPERTIES
        INTERFACE_LINK_LIBRARIES "glm::glm"
    )
endif()

unset(_nsbridge_glm_include)
