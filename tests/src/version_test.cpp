#include <catch2/catch_test_macros.hpp>

#include <wwin/version.hpp>

#include <string>

TEST_CASE("version matches the CMake project version", "[version]")
{
	REQUIRE(wwin::CurrentVersion.major == WWIN_EXPECTED_VERSION_MAJOR);
	REQUIRE(wwin::CurrentVersion.minor == WWIN_EXPECTED_VERSION_MINOR);
	REQUIRE(wwin::CurrentVersion.patch == WWIN_EXPECTED_VERSION_PATCH);

	REQUIRE(std::string{ wwin::version_string() } == WWIN_EXPECTED_VERSION);
	REQUIRE(wwin::to_string(wwin::CurrentVersion) == WWIN_EXPECTED_VERSION);
	REQUIRE(wwin::version() == wwin::CurrentVersion);
}

TEST_CASE("version string is stable", "[version]")
{
	REQUIRE(wwin::version_str() != nullptr);
	REQUIRE(std::string{ wwin::version_string() } ==
		std::string{ wwin::CurrentVersionString });
}
