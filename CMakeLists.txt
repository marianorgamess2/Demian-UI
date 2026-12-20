cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

if ("${CMAKE_SYSTEM_NAME}" STREQUAL "iOS" OR IOS)
    set(CMAKE_OSX_ARCHITECTURES "arm64")
else()
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
endif()

project(DemianUI VERSION 0.1.0)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK. Set GEODE_SDK to the SDK directory.")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)
setup_geode_mod(${PROJECT_NAME})

# Geode 5.11.2 / GD 2.2081 iOS bindings use FMOD C types in
# GeneratedSource.cpp without including their declarations. Force-include
# the SDK FMOD wrapper for GeodeBindings only (not the mod's own sources).
if (APPLE AND CMAKE_SYSTEM_NAME STREQUAL "iOS")
    if (TARGET GeodeBindings)
        target_compile_options(GeodeBindings PRIVATE -include Geode/fmod/fmod.hpp)
    else()
        message(FATAL_ERROR "Expected GeodeBindings target for the iOS FMOD header workaround.")
    endif()
endif()
