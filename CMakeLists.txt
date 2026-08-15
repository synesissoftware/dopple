# ######################################################################## #
# File:     /CMakeLists.txt
#
# Purpose:  Top-level CMake lists file for dopple
#
# Created:  15th August 2026
# Updated:  15th August 2026
#
# ######################################################################## #


# ##########################################################
# CMake

cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.31")

	cmake_policy(SET CMP0177 NEW)
endif()

# require out-of-source builds
file(TO_CMAKE_PATH "${CMAKE_CURRENT_BINARY_DIR}/CMakeLists.txt" LOC_PATH)
if(EXISTS "${LOC_PATH}")

	message(FATAL_ERROR "You cannot build in a source directory (or any directory with a CMakeLists.txt file). Please make a build subdirectory. Feel free to remove CMakeCache.txt and CMakeFiles.")
endif()

# directory for CMake specific extensions and source files.
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake" ${CMAKE_MODULE_PATH})


# ##########################################################
# project

# Project sources are C17 only. C++ is enabled solely so that C++
# dependencies (STLSoft, xTests, …) can be discovered and linked.
project(dopple
	DESCRIPTION "dopple is a more capable git clone, invoked as git dopple"
	HOMEPAGE_URL "https://github.com/synesissoftware/dopple"
	LANGUAGES C CXX
)

string(TOLOWER ${PROJECT_NAME} PROJECT_NAME_LOWER)
string(TOUPPER ${PROJECT_NAME} PROJECT_NAME_UPPER)

# handle version number
set(RX_PROJ_TAG "${PROJECT_NAME_UPPER}")
set(RX_WS "[ \t]")
file(READ "${CMAKE_SOURCE_DIR}/include/${PROJECT_NAME_LOWER}/${PROJECT_NAME_LOWER}.h" _header_file)
# Match DOPPLE_VER_* (or alias SISTOOL_DOPPLE_VER_*).
string(REGEX MATCH "#${RX_WS}*define${RX_WS}+(SISTOOL_)?${RX_PROJ_TAG}_VER_MAJOR${RX_WS}+([0-9]+)" MAJOR_DUMMY ${_header_file})
set(_VERSION_MAJOR ${CMAKE_MATCH_2})
string(REGEX MATCH "#${RX_WS}*define${RX_WS}+(SISTOOL_)?${RX_PROJ_TAG}_VER_MINOR${RX_WS}+([0-9]+)" MINOR_DUMMY ${_header_file})
set(_VERSION_MINOR ${CMAKE_MATCH_2})
string(REGEX MATCH "#${RX_WS}*define${RX_WS}+(SISTOOL_)?${RX_PROJ_TAG}_VER_(PATCH|REVISION)${RX_WS}+([0-9]+)" PATCH_DUMMY ${_header_file})
set(_VERSION_PATCH ${CMAKE_MATCH_3})

# set project version number here
set(PROJECT_VERSION_MAJOR ${_VERSION_MAJOR})
set(PROJECT_VERSION_MINOR ${_VERSION_MINOR})
set(PROJECT_VERSION_PATCH ${_VERSION_PATCH})
set(PROJECT_VERSION "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}")

# Default C standard is C17; override via prepare_cmake.sh --c-standard
# {99|11|17|23} (passes -DCMAKE_C_STANDARD=N) or by setting
# CMAKE_C_STANDARD on the cmake command line.
if(NOT CMAKE_C_STANDARD)

	set(CMAKE_C_STANDARD 17)
endif()
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON) # GNU extensions and POSIX standard

# CXX standard applies only to dependency artefacts linked into this project.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

if(MSVC)

	if(MSVC_VERSION GREATER_EQUAL 1914)

		add_compile_options("/Zc:__cplusplus")

		add_definitions(-D_SILENCE_CXX17_ITERATOR_BASE_CLASS_DEPRECATION_WARNING)
	endif()

	if(MSVC_VERSION LESS 1930)

		set(CMAKE_C_STANDARD 90)
		set(CMAKE_CXX_STANDARD 98)
	endif()

	if(MSVC_USE_MT)

		set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	endif(MSVC_USE_MT)
else(MSVC)

	if(MSVC_USE_MT)

		# this here just to absorb warning about not using `MSVC_USE_MT` (to
		# enable **prepare_cmake.sh** to be simple)
	endif(MSVC_USE_MT)
endif(MSVC)


# ##########################################################
# dependencies, includes, options

# ################################################
# includes - 1

include(BuildType)


# ################################################
# dependencies, features, and options


# ######################################
# options

option(BUILD_TESTING "Build tests" ON)
option(USE_UNIXEM "On Windows, use UNIXem to synthesise a Unix flavour (later cuts)" OFF)


# ######################################
# features


# ######################################
# dependencies
#
# required at 0.0.1:
# - STLSoft (located first so STLSOFT / $ENV{STLSOFT} wins over
#   find_dependency(STLSoft) from other Synesis packages);
# - CLASP;
# - Diagnosticism;
# - sistools-common-c;
#
# required at 0.0.1 when BUILD_TESTING:
# - xTests;
#
# required in a subsequent cut (not located here yet):
# - 2be;
# - collect-c;
# - cstring;
# - libgit2;
# - Pantheios;
# - Pantheios.Extras.Main (optional);
# - recls;
# - shwild;
# - tomlc17;
# - UNIXem (Windows without a native Unix flavour);
#
# deferred:
# - libCLImate;


# ############################
# STLSoft
#
# We provide flexibility here, as in:
# 1. if a CMake variable STLSOFT is provided then it is used; otherwise
# 2. if an environment variable STLSOFT is provided then it is used;
#    otherwise
# 3. if the package STLSoft (via find_package()) is found then it is used;
#    otherwise
# 4. we abort
#
# Locate STLSoft before other Synesis packages. Their exported configs
# (e.g. sistools-common-c) call find_dependency(STLSoft); resolving it
# here first keeps the operator-specified tree as the one used for
# compilation.

if(DEFINED STLSOFT)

	message("-- STLSOFT provided as CMake variable with value '${STLSOFT}'")

	set(STLSOFT_INCLUDE_DIR ${STLSOFT}/include)
elseif(DEFINED ENV{STLSOFT})

	message("-- STLSOFT provided as environment variable with value '$ENV{STLSOFT}'")

	set(STLSOFT_INCLUDE_DIR $ENV{STLSOFT}/include)
else()

	set(STLSoft_REQUIRED_VERSION_ 1.11)

	find_package(STLSoft ${STLSoft_REQUIRED_VERSION_} REQUIRED)

	message("-- CMake package STLSoft found (version ${STLSoft_VERSION}; ${STLSoft_REQUIRED_VERSION_} requested)")
endif()

if(DEFINED STLSOFT_INCLUDE_DIR)

	include_directories(${STLSOFT_INCLUDE_DIR})
endif()


# ############################
# CLASP

set(CLASP_REQUIRED_VERSION_ 0.15)

find_package(CLASP ${CLASP_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package CLASP found (version ${CLASP_VERSION}; ${CLASP_REQUIRED_VERSION_} requested)")


# ############################
# Diagnosticism

set(DIAGNOSTICISM_REQUIRED_VERSION_ 0.3)

find_package(Diagnosticism ${DIAGNOSTICISM_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package Diagnosticism found (version ${DIAGNOSTICISM_VERSION}; ${DIAGNOSTICISM_REQUIRED_VERSION_} requested)")


# ############################
# sistools-common-c

set(sistools-common-c_REQUIRED_VERSION_ 0.1)

find_package(sistools-common-c ${sistools-common-c_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package sistools-common-c found (version ${sistools-common-c_VERSION}; ${sistools-common-c_REQUIRED_VERSION_} requested)")


# ############################
# xTests

if(BUILD_TESTING)

	set(xTests_REQUIRED_VERSION_ 0.26.4)

	find_package(xTests ${xTests_REQUIRED_VERSION_} REQUIRED)

	message("-- CMake package xTests found (version ${xTests_VERSION}; ${xTests_REQUIRED_VERSION_} requested)")
endif(BUILD_TESTING)


# ################################################
# includes - 2

include(CMakePackageConfigHelpers)
if(BUILD_TESTING)

	include(CTest)
endif(BUILD_TESTING)
include(GNUInstallDirs)


# ##########################################################
# custom definitions

if(UNIX)

	set(_BUILD_AS_UNIX 1)

	message("-- Operating system Unix")
else(UNIX)

	if(WIN32)

		if(USE_UNIXEM)

			set(_BUILD_AS_UNIX 1)

			message("-- Operating system Unix (synthesised on Windows)")
		else(USE_UNIXEM)

			set(_BUILD_AS_WIN32 1)

			message("-- Operating system Windows")
		endif(USE_UNIXEM)
	else(WIN32)

		message("-- Operating system unknown")
	endif(WIN32)
endif(UNIX)


# ##########################################################
# common library

add_library(dopple STATIC
	src/lib/dopple.c
)

add_library(dopple::dopple ALIAS dopple)

set_target_properties(dopple PROPERTIES
	OUTPUT_NAME dopple
	EXPORT_NAME dopple
)

target_include_directories(dopple
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
		$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_options(dopple
	PRIVATE
		$<$<OR:$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>,$<C_COMPILER_ID:GNU>>:
			-Werror -Wall -Wextra -pedantic
		>
		$<$<C_COMPILER_ID:MSVC>:
			/WX /W4

			/wd4996
		>
)


# ##########################################################
# tests

if(BUILD_TESTING)

	message("-- enabled building of tests ...")

	set(DOPPLE_COMMON_COMPILE_OPTIONS_
		$<$<OR:$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>,$<C_COMPILER_ID:GNU>>:
			-Werror -Wall -Wextra -pedantic

			-Wno-unused-parameter
		>
		$<$<C_COMPILER_ID:MSVC>:
			/WX /W4

			/wd4996
		>
	)

	add_executable(dopple_test
		test/unit/test.unit.skeleton/entry.c
	)

	target_compile_options(dopple_test
		PRIVATE
			${DOPPLE_COMMON_COMPILE_OPTIONS_}
	)

	target_link_libraries(dopple_test
		PRIVATE
			dopple
			xTests::core
			$<$<STREQUAL:${STLSOFT_INCLUDE_DIR},>:STLSoft::STLSoft>
	)

	add_test(NAME dopple_test COMMAND dopple_test)
else(BUILD_TESTING)

	message("-- disabled building of tests - define BUILD_TESTING to enable")
endif(BUILD_TESTING)


# ##########################################################
# tools

set(DOPPLE_CLI_COMPILE_OPTIONS_
	$<$<OR:$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>,$<C_COMPILER_ID:GNU>>:
		-Werror -Wall -Wextra -pedantic

		-Wno-unused-parameter
	>
	$<$<C_COMPILER_ID:MSVC>:
		/WX /W4

		/wd4996
	>
)


# ############################
# git-dopple

add_executable(git-dopple
	src/git-dopple/main.c
)

target_compile_options(git-dopple
	PRIVATE
		${DOPPLE_CLI_COMPILE_OPTIONS_}
)

target_link_libraries(git-dopple
	PRIVATE
		dopple
		sistools-common-c::core
		CLASP::core
		Diagnosticism::core
		$<$<STREQUAL:${STLSOFT_INCLUDE_DIR},>:STLSoft::STLSoft>
)

if(BUILD_TESTING)

	add_test(NAME git-dopple-help COMMAND git-dopple --help)
	add_test(NAME git-dopple-version COMMAND git-dopple --version)
endif(BUILD_TESTING)


# ##########################################################
# install

install(TARGETS dopple
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(TARGETS git-dopple
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY ${CMAKE_SOURCE_DIR}/include/dopple
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
	FILES_MATCHING PATTERN "*.h"
)

install(FILES
	doc/git-dopple.1
	DESTINATION ${CMAKE_INSTALL_MANDIR}/man1
)


# ##########################################################
# completion

message(NOTICE "Generating CMake build scripts for ${PROJECT_NAME} ${PROJECT_VERSION}, for C${CMAKE_C_STANDARD} (C++${CMAKE_CXX_STANDARD} for dependencies)")


# ############################## end of file ############################# #

