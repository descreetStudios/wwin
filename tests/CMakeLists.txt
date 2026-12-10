include(FetchContent)

# Catch2
FetchContent_Declare(Catch2
	GIT_REPOSITORY https://github.com/catchorg/Catch2.git
	GIT_TAG v3.16.1
	GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

# Catch2 defaults to C++14 while the tests use C++20. Its std::string_view
# support (CATCH_CONFIG_CPP17_STRING_VIEW) is auto-detected from the language
# standard, so the library and the tests must agree. Without this, the test
# translation unit declares StringMaker<std::string_view> but the Catch2
# library is built without its definition, causing an unresolved symbol.
target_compile_features(Catch2 PUBLIC cxx_std_17)

if(NOT COMMAND catch_discover_tests)
	set(_wwin_catch_extras "")
	if(DEFINED Catch2_SOURCE_DIR)
		set(_wwin_catch_extras "${Catch2_SOURCE_DIR}/extras")
	elseif(DEFINED catch2_SOURCE_DIR)
		set(_wwin_catch_extras "${catch2_SOURCE_DIR}/extras")
	endif()

	if(_wwin_catch_extras AND EXISTS "${_wwin_catch_extras}/Catch.cmake")
		list(APPEND CMAKE_MODULE_PATH "${_wwin_catch_extras}")
	endif()

	include(Catch)
endif()

# Target
add_executable(wwin_tests
	"src/smoke_test.cpp"
	"src/version_test.cpp"
	"src/input_test.cpp"
	"src/monitor_test.cpp"
	"src/context_test.cpp"
	"src/window_test.cpp"
)

target_compile_definitions(wwin_tests PRIVATE
	WWIN_EXPECTED_VERSION="${PROJECT_VERSION}"
	WWIN_EXPECTED_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
	WWIN_EXPECTED_VERSION_MINOR=${PROJECT_VERSION_MINOR}
	WWIN_EXPECTED_VERSION_PATCH=${PROJECT_VERSION_PATCH}
)

target_link_libraries(wwin_tests PRIVATE
	Catch2::Catch2WithMain
	wwin::wwin
)

catch_discover_tests(wwin_tests DISCOVERY_MODE PRE_TEST)
