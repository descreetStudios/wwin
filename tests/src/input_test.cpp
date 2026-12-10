#include <catch2/catch_test_macros.hpp>

#include <wwin/input.hpp>

TEST_CASE("key values match GLFW", "[input]")
{
	REQUIRE(static_cast<int>(wwin::Key::Unknown) == -1);
	REQUIRE(static_cast<int>(wwin::Key::Space) == 32);
	REQUIRE(static_cast<int>(wwin::Key::A) == 65);
	REQUIRE(static_cast<int>(wwin::Key::Escape) == 256);
	REQUIRE(static_cast<int>(wwin::Key::F1) == 290);
	REQUIRE(static_cast<int>(wwin::Key::Menu) == 348);
}

TEST_CASE("modifier flags compose", "[input]")
{
	const auto modifiers = wwin::Modifier::Shift | wwin::Modifier::Control;

	REQUIRE(wwin::has_modifier(modifiers, wwin::Modifier::Shift));
	REQUIRE(wwin::has_modifier(modifiers, wwin::Modifier::Control));
	REQUIRE_FALSE(wwin::has_modifier(modifiers, wwin::Modifier::Alt));
	REQUIRE((modifiers & wwin::Modifier::Super) == wwin::Modifier::None);
}

TEST_CASE("actions and cursor modes use GLFW values", "[input]")
{
	REQUIRE(static_cast<int>(wwin::Action::Release) == 0);
	REQUIRE(static_cast<int>(wwin::Action::Press) == 1);
	REQUIRE(static_cast<int>(wwin::Action::Repeat) == 2);

	REQUIRE(static_cast<int>(wwin::CursorMode::Normal) == 0x00034001);
	REQUIRE(static_cast<int>(wwin::CursorMode::Hidden) == 0x00034002);
	REQUIRE(static_cast<int>(wwin::CursorMode::Disabled) == 0x00034003);
}
