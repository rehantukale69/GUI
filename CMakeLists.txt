cmake_minimum_required(VERSION 3.16)
project(MyRenderer)

# =========================
# C++ Standard
# =========================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# =========================
# msdfgen options (must be before add_subdirectory)
# =========================
set(MSDFGEN_CORE_ONLY        OFF CACHE BOOL "" FORCE)
set(MSDFGEN_USE_SKIA         OFF CACHE BOOL "" FORCE)
set(MSDFGEN_USE_VCPKG        OFF CACHE BOOL "" FORCE)
set(MSDFGEN_BUILD_STANDALONE OFF CACHE BOOL "" FORCE)
set(MSDFGEN_INSTALL          ON  CACHE BOOL "" FORCE)

# =========================
# Dependencies
# =========================
find_package(OpenGL REQUIRED)
add_subdirectory(msdfgen)

# Strip duplicate macro definitions that clash with msdfgen-config.h
foreach(_target msdfgen-core msdfgen-ext)
    get_target_property(_defs ${_target} COMPILE_DEFINITIONS)
    if(_defs)
        list(REMOVE_ITEM _defs MSDFGEN_EXTENSIONS MSDFGEN_USE_TINYXML2 MSDFGEN_USE_LIBPNG)
        set_target_properties(${_target} PROPERTIES COMPILE_DEFINITIONS "${_defs}")
    endif()
endforeach()

# =========================
# Source Files
# =========================
file(GLOB SRC_FILES "*.cpp")

# =========================
# Executable
# =========================
add_executable(main
    ${SRC_FILES}
    glad.c
)

# =========================
# Include Directories
# =========================
target_include_directories(main PRIVATE
    include
    /usr/include/freetype2
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_BINARY_DIR}
)

# =========================
# Link Libraries
# =========================
target_link_libraries(main PRIVATE
    msdfgen::msdfgen-ext
    glfw
    GLEW
    OpenGL::GL
    X11
    pthread
    Xrandr
    dl
    freetype
    m
)