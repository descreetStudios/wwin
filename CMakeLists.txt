cmake_minimum_required(VERSION 3.25)
project(wwin VERSION 0.1.0 LANGUAGES CXX)

# Options
option(WWIN_BUILD_TESTS "Build wwin tests" ${PROJECT_IS_TOP_LEVEL})
option(WWIN_BUILD_EXAMPLE "Build the wwin example" ${PROJECT_IS_TOP_LEVEL})

if(PROJECT_IS_TOP_LEVEL)
	set(CMAKE_CXX_EXTENSIONS OFF)
	set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()

# Dependencies
include(cmake/dependencies.cmake)

# Library
add_library(wwin STATIC)
add_library(wwin::wwin ALIAS wwin)

target_sources(wwin PRIVATE
	"src/version.cpp"
	"src/error.cpp"
	"src/time.cpp"
	"src/monitor.cpp"
	"src/context.cpp"
	"src/window.cpp"
)

# Version
configure_file(
	cmake/version.hpp.in
	${CMAKE_CURRENT_BINARY_DIR}/include/wwin/version.generated.hpp
	@ONLY)

# Target
target_include_directories(wwin
	PUBLIC
		${CMAKE_CURRENT_SOURCE_DIR}/include
		${CMAKE_CURRENT_BINARY_DIR}/include
	PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(wwin
	PUBLIC
		wcore::wcore
	PRIVATE
		glfw
)

target_compile_definitions(wwin PRIVATE
	GLFW_INCLUDE_NONE)
target_compile_definitions(wwin PUBLIC
	$<$<CONFIG:Debug>:WWIN_DEBUG=1>)

if(WIN32)
	target_compile_definitions(wwin PUBLIC NOMINMAX)
endif()

target_compile_features(wwin PUBLIC cxx_std_20)

target_compile_options(wwin PRIVATE
	$<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
	$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)

# For Linux/macOS shared modules
set_target_properties(wwin
	PROPERTIES POSITION_INDEPENDENT_CODE ON)

# Tests
if(WWIN_BUILD_TESTS)
	enable_testing()
	add_subdirectory(tests)
endif()

# Example
if(WWIN_BUILD_EXAMPLE)
	add_subdirectory(example)
endif()