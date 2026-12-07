cmake_minimum_required(VERSION 4.0.0)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS true)

project(AdventOfCode2026 LANGUAGES CXX)

find_package(Boost COMPONENTS log REQUIRED)
find_package(Z3 REQUIRED)

add_compile_options(
	$<$<STREQUAL:$<CXX_COMPILER_ID>,Clang>:-fcolor-diagnostics>
	-fdiagnostics-color=always
	-Wall
	-Wextra
	-Wpedantic
	$<$<STREQUAL:$<CXX_COMPILER_ID>,Clang>:-Weverything>

	-Wno-c++98-compat
	-Wno-padded
	-Wno-global-constructors
	-Wno-exit-time-destructors	
	-Wno-unneeded-member-function
)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
	set(asan -g3 -fsanitize=address,undefined -fno-omit-frame-pointer -fno-optimize-sibling-calls)
	add_compile_options(${asan} -O0 -fstandalone-debug)
	add_link_options(${asan})
else()
	add_compile_options(-O3)
	add_definitions(-DNDEBUG)
endif()

add_library(
	utility
)

target_sources(
	utility
PUBLIC FILE_SET modules TYPE CXX_MODULES FILES
	read.cc
)

function(aoc X)
	execute_process(COMMAND "printf" "%02d" "${X}" OUTPUT_VARIABLE ZX)
	add_executable("${ZX}" "${ZX}.cc")
	target_link_libraries("${ZX}" PRIVATE Boost::log utility)
endfunction()

foreach(X RANGE 1 7)
	aoc("${X}")
endforeach()

target_include_directories(07 PRIVATE ${Z3_INCLUDE_DIR})
target_link_libraries(07 PRIVATE ${Z3_LIBRARIES})
