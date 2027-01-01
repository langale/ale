cmake_minimum_required(VERSION 3.16)

message(STATUS "=========================")
message(STATUS "Configuring ALE library")
message(STATUS "=========================")

project(ALE VERSION "${ALE_VERSION}")
project(ALE DESCRIPTION "ALE programming language")

set(ALE_LIB_DIR ${CMAKE_CURRENT_BINARY_DIR})
message(STATUS "    BUILD_DIR:     ${BUILD_TYPE_DIR}")
message(STATUS "    ALE_LIB_DIR:   ${ALE_LIB_DIR}")
message(STATUS "    ALE_LIB_NAME:  ${ALE_LIB_NAME}")

# ******************************************************************************

set(TargetStringLibrary "${ALE_LIB_NAME}")

add_library(${TargetStringLibrary} SHARED "")

set_target_properties(${TargetStringLibrary} PROPERTIES VERSION "${ALE_MAJOR}.${ALE_MINOR}.${ALE_PATCH}")
set_target_properties(${TargetStringLibrary} PROPERTIES SOVERSION 1)
set_target_properties(${TargetStringLibrary} PROPERTIES LINKER_LANGUAGE CXX)

file(GLOB_RECURSE ALE_SOURCES CONFIGURE_DEPENDS ${ALE_DIR}/ale/*)
target_sources(${TargetStringLibrary} PRIVATE ${ALE_SOURCES})

# ******************************************************************************

configure_object(${TargetStringLibrary})
