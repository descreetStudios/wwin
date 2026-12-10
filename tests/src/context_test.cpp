#include <catch2/catch_test_macros.hpp>

#include <wwin/time.hpp>
#include <wwin/context.hpp>

#include <string>

struct ContextGuard
{
	~ContextGuard()
	{
		wwin::shutdown();
	}
};

TEST_CASE("initialization is idempotent", "[context]")
{
	if (!wwin::initialize())
		SKIP("GLFW could not be initialized on this machine");

	ContextGuard guard{};

	REQUIRE(wwin::initialized());
	REQUIRE(wwin::initialize());
	REQUIRE(wwin::initialized());

	const wwin::RuntimeVersion version{ wwin::runtime_version() };
	REQUIRE(version.major >= 3);
	REQUIRE_FALSE(wwin::runtime_version_string().empty());
}

TEST_CASE("shutdown clears the initialized state", "[context]")
{
	if (!wwin::initialize())
		SKIP("GLFW could not be initialized on this machine");

	wwin::shutdown();

	REQUIRE_FALSE(wwin::initialized());
}

TEST_CASE("timers are available after initialization", "[context][time]")
{
	if (!wwin::initialize())
		SKIP("GLFW could not be initialized on this machine");

	ContextGuard guard{};

	REQUIRE(wwin::timer_frequency() > 0);
	REQUIRE(wwin::timer_value() > 0);
	REQUIRE(wwin::time() >= 0.0);
}

TEST_CASE("last error can be cleared", "[context][error]")
{
	wwin::clear_last_error();
	REQUIRE_FALSE(wwin::last_error().has_value());
}

TEST_CASE("events are safe to pump before initialization", "[context]")
{
	wwin::poll_events();
	wwin::wait_events(0.0);
	wwin::post_empty_event();
}
