# ######################################################################## #
# File:     /CMakeLists.txt
#
# Purpose:  Top-level CMake lists file for dopple
#
# Created:  15th August 2026
# Updated:  16th August 2026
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
option(USE_UNIXEM "On Windows, use UNIXem to synthesise a Unix flavour" OFF)


# ######################################
# features


# ######################################
# dependencies
#
# required:
# - STLSoft (located first so STLSOFT / $ENV{STLSOFT} wins over
#   find_dependency(STLSoft) from other Synesis packages);
# - 2be;
# - b64 (transitive of Pantheios until pantheios-config gains
#   find_dependency(b64); drop the explicit find when that lands);
# - CLASP;
# - collect-c;
# - cstring;
# - Diagnosticism (PRIVATE on git-dopple only; do not PUBLIC-link on libdopple);
# - libgit2;
# - Pantheios;
# - Pantheios.Extras.Main;
# - recls;
# - shwild;
# - sistools-common-c;
# - tomlc17;
# - UNIXem (Windows without a native Unix flavour; USE_UNIXEM);
#
# required when BUILD_TESTING:
# - xTests;
#
# deferred:
# - libCLImate;
# - woad (colour; not ready yet — will be by the time that cut lands);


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
# 2be

set(TWOBE_REQUIRED_VERSION_ 0.1)

find_package(2be ${TWOBE_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package 2be found (version ${2be_VERSION}; ${TWOBE_REQUIRED_VERSION_} requested)")


# ############################
# b64
#
# Pantheios.core's exported interface links b64::core, but pantheios-config
# does not find_dependency(b64). Find it here first. TODO: drop this once
# the organisational package-interop fix lands (see TODO.md).

set(b64_REQUIRED_VERSION_ 1.5)

find_package(b64 ${b64_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package b64 found (version ${b64_VERSION}; ${b64_REQUIRED_VERSION_} requested)")


# ############################
# CLASP

set(CLASP_REQUIRED_VERSION_ 0.15)

find_package(CLASP ${CLASP_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package CLASP found (version ${CLASP_VERSION}; ${CLASP_REQUIRED_VERSION_} requested)")


# ############################
# collect-c

set(COLLECT_C_REQUIRED_VERSION_ 0.1)

find_package(collect-c ${COLLECT_C_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package collect-c found (version ${collect-c_VERSION}; ${COLLECT_C_REQUIRED_VERSION_} requested)")


# ############################
# cstring

set(cstring_REQUIRED_VERSION_ 4.0)

find_package(cstring ${cstring_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package cstring found (version ${cstring_VERSION}; ${cstring_REQUIRED_VERSION_} requested)")


# ############################
# Diagnosticism

set(DIAGNOSTICISM_REQUIRED_VERSION_ 0.3)

find_package(Diagnosticism ${DIAGNOSTICISM_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package Diagnosticism found (version ${DIAGNOSTICISM_VERSION}; ${DIAGNOSTICISM_REQUIRED_VERSION_} requested)")


# ############################
# libgit2

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBGIT2 REQUIRED IMPORTED_TARGET libgit2)

message("-- pkg-config package libgit2 found (version ${LIBGIT2_VERSION})")


# ############################
# Pantheios

set(PANTHEIOS_REQUIRED_VERSION_ 1.0)

find_package(pantheios ${PANTHEIOS_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package pantheios found (version ${pantheios_VERSION}; ${PANTHEIOS_REQUIRED_VERSION_} requested)")


# ############################
# Pantheios.Extras.Main

find_package(pantheios.extras.main REQUIRED)

message("-- CMake package pantheios.extras.main found (version ${pantheios.extras.main_VERSION})")


# ############################
# recls

set(recls_REQUIRED_VERSION_ 1.9)

find_package(recls ${recls_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package recls found (version ${recls_VERSION}; ${recls_REQUIRED_VERSION_} requested)")


# ############################
# shwild

set(shwild_REQUIRED_VERSION_ 0.12)

find_package(shwild ${shwild_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package shwild found (version ${shwild_VERSION}; ${shwild_REQUIRED_VERSION_} requested)")


# ############################
# sistools-common-c

set(sistools-common-c_REQUIRED_VERSION_ 0.1)

find_package(sistools-common-c ${sistools-common-c_REQUIRED_VERSION_} REQUIRED)

message("-- CMake package sistools-common-c found (version ${sistools-common-c_VERSION}; ${sistools-common-c_REQUIRED_VERSION_} requested)")


# ############################
# tomlc17
#
# Installed as headers + static lib (pkg-config: libtomlc17); no CMake
# package yet.

find_path(TOMLC17_INCLUDE_DIR
	NAMES tomlc17.h
)
find_library(TOMLC17_LIBRARY
	NAMES tomlc17
)

if(NOT TOMLC17_INCLUDE_DIR OR NOT TOMLC17_LIBRARY)

	message(FATAL_ERROR "tomlc17 not found (need tomlc17.h and libtomlc17). Install tomlc17 or set TOMLC17_INCLUDE_DIR / TOMLC17_LIBRARY.")
else()

	message("-- tomlc17 found (include '${TOMLC17_INCLUDE_DIR}'; library '${TOMLC17_LIBRARY}')")
endif()


# ############################
# UNIXem

if((USE_UNIXEM) AND (WIN32))

	set(UNIXem_REQUIRED_VERSION_ 1.12.7)

	find_package(UNIXem ${UNIXem_REQUIRED_VERSION_} REQUIRED)

	message("-- CMake package UNIXem found (version ${UNIXem_VERSION}; ${UNIXem_REQUIRED_VERSION_} requested)")
endif()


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
	src/lib/config.c
	src/lib/dopple.c
	src/lib/internal.c
	src/lib/remote.c
	src/lib/uri.c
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
	PRIVATE
		${TOMLC17_INCLUDE_DIR}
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

target_link_libraries(dopple
	PUBLIC
		2be::core
		collect-c::core
		cstring::core
		PkgConfig::LIBGIT2
		recls::core
		shwild::core
		${TOMLC17_LIBRARY}
		$<$<STREQUAL:${STLSOFT_INCLUDE_DIR},>:STLSoft::STLSoft>
		$<$<AND:$<BOOL:${WIN32}>,$<BOOL:${USE_UNIXEM}>>:UNIXem>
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

	# ##########################################
	# dopple_test

	message("-- enabled building of unit tests ...")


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

	# ##########################################
	# dopple_test.unit.config.translate

	add_executable(dopple_test.unit.config.translate
		test/unit/test.unit.config.translate/entry.c
	)

	target_compile_options(dopple_test.unit.config.translate
		PRIVATE
			${DOPPLE_COMMON_COMPILE_OPTIONS_}
	)

	target_link_libraries(dopple_test.unit.config.translate
		PRIVATE
			dopple
			xTests::core
			$<$<STREQUAL:${STLSOFT_INCLUDE_DIR},>:STLSoft::STLSoft>
	)

	add_test(NAME dopple_test.unit.config.translate COMMAND dopple_test.unit.config.translate)

	# ##########################################
	# dopple_test.unit.rc.tostring

	add_executable(dopple_test.unit.rc.tostring
		test/unit/test.unit.rc.tostring/entry.c
	)

	target_compile_options(dopple_test.unit.rc.tostring
		PRIVATE
			${DOPPLE_COMMON_COMPILE_OPTIONS_}
	)

	target_link_libraries(dopple_test.unit.rc.tostring
		PRIVATE
			dopple
			xTests::core
			$<$<STREQUAL:${STLSOFT_INCLUDE_DIR},>:STLSoft::STLSoft>
	)

	add_test(NAME dopple_test.unit.rc.tostring COMMAND dopple_test.unit.rc.tostring)

	# ##########################################
	# dopple_test.unit.remote.infer

	add_executable(dopple_test.unit.remote.infer
		test/unit/test.unit.remote.infer/entry.c
	)

	target_compile_options(dopple_test.unit.remote.infer
		PRIVATE
			${DOPPLE_COMMON_COMPILE_OPTIONS_}
	)

	target_link_libraries(dopple_test.unit.remote.infer
		PRIVATE
			dopple
			xTests::core
			$<$<STREQUAL:${STLSOFT_INCLUDE_DIR},>:STLSoft::STLSoft>
	)

	add_test(NAME dopple_test.unit.remote.infer COMMAND dopple_test.unit.remote.infer)

	# ##########################################
	# dopple_test.unit.uri.infer

	add_executable(dopple_test.unit.uri.infer
		test/unit/test.unit.uri.infer/entry.c
	)

	target_compile_options(dopple_test.unit.uri.infer
		PRIVATE
			${DOPPLE_COMMON_COMPILE_OPTIONS_}
	)

	target_link_libraries(dopple_test.unit.uri.infer
		PRIVATE
			dopple
			xTests::core
			$<$<STREQUAL:${STLSOFT_INCLUDE_DIR},>:STLSoft::STLSoft>
	)

	add_test(NAME dopple_test.unit.uri.infer COMMAND dopple_test.unit.uri.infer)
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
	src/git-dopple/diagnostics.c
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
		# GNU ld (and MinGW) is single-pass for static archives: list
		# dependents before providers. Pantheios.core references
		# pantheios_be_*; those symbols live in be.*/bec.*.
		Pantheios.Extras.Main
		Pantheios::Pantheios.core
		Pantheios::Pantheios.be.AnsiConsole
		Pantheios::Pantheios.bec.AnsiConsole
		Pantheios::Pantheios.fe.simple
		Pantheios::Pantheios.util
		$<$<STREQUAL:${STLSOFT_INCLUDE_DIR},>:STLSoft::STLSoft>
		$<$<AND:$<BOOL:${WIN32}>,$<BOOL:${USE_UNIXEM}>>:UNIXem>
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

