cmake_minimum_required(VERSION 3.16)

message(STATUS "=========================")
message(STATUS "Configuring ALE library")
message(STATUS "=========================")

# project declaration
project(ALE VERSION "${ALE_MAJOR}.${ALE_MINOR}.${ALE_PATCH}")
project(ALE DESCRIPTION "ALE programming language")

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

message(STATUS "Target library ${ALE_LIB_NAME}")
set(TargetStringLibrary "${ALE_LIB_NAME}")

# ******************************************************************************

# declare library
add_library(${TargetStringLibrary} SHARED "")

# define library's properties
set_target_properties(${TargetStringLibrary} PROPERTIES VERSION "${ALE_MAJOR}.${ALE_MINOR}.${ALE_PATCH}")
set_target_properties(${TargetStringLibrary} PROPERTIES SOVERSION 1)
set_target_properties(${TargetStringLibrary} PROPERTIES LINKER_LANGUAGE CXX)

# ******************************************************************************

file(GLOB_RECURSE ALE_SOURCES ${ALE_DIR}/ale/*)
target_sources(${TargetStringLibrary} PRIVATE ${ALE_SOURCES})

# ******************************************************************************

configure_object(${TargetStringLibrary})
