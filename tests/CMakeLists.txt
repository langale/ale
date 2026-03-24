cmake_minimum_required(VERSION 3.16)

message(STATUS "=========================")
message(STATUS "Configuring tests for ALE")
message(STATUS "=========================")

project(ALETESTS VERSION "${ALE_MAJOR}.${ALE_MINOR}.${ALE_PATCH}")
project(ALETESTS DESCRIPTION "Tests for ALE's lexer, parser, and other")

include(CTest)

message(STATUS "Library: ${ALE_LIB_DIR}/lib${ALE_LIB_NAME}.so")

# ******************************************************************************
# Custom functions

function(configure_test_executable executable)
	add_dependencies(${executable} ${ALE_LIB_NAME})

	# doctest
	target_link_libraries(${executable} doctest::doctest)

	# ALE
	target_link_libraries(${executable}	${ALE_LIB_DIR}/lib${ALE_LIB_NAME}.so)

	# configure executable normally
	configure_executable(${executable})

endfunction(configure_test_executable)

# ******************************************************************************
# Libraries

# doctest
find_package(doctest REQUIRED)

# ******************************************************************************
# Subdirectories

#add_subdirectory(lexer)
add_subdirectory(parser)
