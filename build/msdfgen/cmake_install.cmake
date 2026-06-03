# Install script for directory: /home/dolphin/Projects/GUI/msdfgen

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/msdfgen" TYPE FILE FILES "/home/dolphin/Projects/GUI/build/msdfgen/msdfgen-config.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/msdfgen/msdfgen" TYPE FILE FILES "/home/dolphin/Projects/GUI/build/msdfgen/msdfgen-config.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "/home/dolphin/Projects/GUI/build/msdfgen/libmsdfgen-core.a")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/msdfgen/core" TYPE FILE FILES
    "/home/dolphin/Projects/GUI/msdfgen/core/Bitmap.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/Bitmap.hpp"
    "/home/dolphin/Projects/GUI/msdfgen/core/BitmapRef.hpp"
    "/home/dolphin/Projects/GUI/msdfgen/core/Contour.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/DistanceMapping.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/EdgeColor.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/EdgeHolder.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/MSDFErrorCorrection.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/Projection.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/Range.hpp"
    "/home/dolphin/Projects/GUI/msdfgen/core/SDFTransformation.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/Scanline.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/Shape.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/ShapeDistanceFinder.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/ShapeDistanceFinder.hpp"
    "/home/dolphin/Projects/GUI/msdfgen/core/SignedDistance.hpp"
    "/home/dolphin/Projects/GUI/msdfgen/core/Vector2.hpp"
    "/home/dolphin/Projects/GUI/msdfgen/core/YAxisOrientation.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/arithmetics.hpp"
    "/home/dolphin/Projects/GUI/msdfgen/core/base.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/bitmap-interpolation.hpp"
    "/home/dolphin/Projects/GUI/msdfgen/core/contour-combiners.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/convergent-curve-ordering.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/edge-coloring.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/edge-segments.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/edge-selectors.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/equation-solver.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/export-svg.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/generator-config.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/msdf-error-correction.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/pixel-conversion.hpp"
    "/home/dolphin/Projects/GUI/msdfgen/core/rasterization.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/render-sdf.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/save-bmp.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/save-fl32.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/save-rgba.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/save-tiff.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/sdf-error-estimation.h"
    "/home/dolphin/Projects/GUI/msdfgen/core/shape-description.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/msdfgen" TYPE FILE FILES "/home/dolphin/Projects/GUI/msdfgen/msdfgen.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE FILE FILES "/home/dolphin/Projects/GUI/build/msdfgen/msdfgen.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "/home/dolphin/Projects/GUI/build/msdfgen/libmsdfgen-ext.a")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/msdfgen/ext" TYPE FILE FILES
    "/home/dolphin/Projects/GUI/msdfgen/ext/import-font.h"
    "/home/dolphin/Projects/GUI/msdfgen/ext/import-svg.h"
    "/home/dolphin/Projects/GUI/msdfgen/ext/resolve-shape-geometry.h"
    "/home/dolphin/Projects/GUI/msdfgen/ext/save-png.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/msdfgen" TYPE FILE FILES "/home/dolphin/Projects/GUI/msdfgen/msdfgen-ext.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE FILE FILES "/home/dolphin/Projects/GUI/build/msdfgen/msdfgen-ext.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/msdfgen/msdfgenTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/msdfgen/msdfgenTargets.cmake"
         "/home/dolphin/Projects/GUI/build/msdfgen/CMakeFiles/Export/f8511a5791b81ba9723eae66f444d841/msdfgenTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/msdfgen/msdfgenTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/msdfgen/msdfgenTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/msdfgen" TYPE FILE FILES "/home/dolphin/Projects/GUI/build/msdfgen/CMakeFiles/Export/f8511a5791b81ba9723eae66f444d841/msdfgenTargets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/msdfgen" TYPE FILE FILES "/home/dolphin/Projects/GUI/build/msdfgen/CMakeFiles/Export/f8511a5791b81ba9723eae66f444d841/msdfgenTargets-release.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/msdfgen" TYPE FILE FILES
    "/home/dolphin/Projects/GUI/build/msdfgen/lib/cmake/msdfgen/msdfgenConfig.cmake"
    "/home/dolphin/Projects/GUI/build/msdfgen/msdfgenConfigVersion.cmake"
    )
endif()

