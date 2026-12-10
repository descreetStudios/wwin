#include <catch2/catch_test_macros.hpp>

#include <wwin/monitor.hpp>
#include <wwin/context.hpp>

#include <string>

struct ContextGuard
{
	~ContextGuard()
	{
		wwin::shutdown();
	}
};

TEST_CASE("a default monitor is invalid", "[monitor]")
{
	const wwin::Monitor monitor{};

	REQUIRE_FALSE(monitor.valid());
	REQUIRE(monitor.native_handle() == nullptr);
	REQUIRE(monitor.name().empty());
	REQUIRE(monitor.video_mode().size == wwin::Size{});
	REQUIRE_FALSE(monitor.set_gamma(1.0f));
	REQUIRE(monitor.video_modes().empty());
	REQUIRE(monitor.gamma_ramp().red.empty());
	REQUIRE_FALSE(monitor.set_gamma_ramp({}));
}

TEST_CASE("monitor queries are empty before initialization", "[monitor]")
{
	REQUIRE(wwin::Monitor::all().empty());
	REQUIRE_FALSE(wwin::Monitor::primary().has_value());
	REQUIRE_FALSE(wwin::Monitor::from_native(nullptr).has_value());
}

TEST_CASE("the primary monitor can be queried", "[monitor]")
{
	if (!wwin::initialize())
		SKIP("GLFW could not be initialized on this machine");

	ContextGuard guard{};

	const auto primary = wwin::Monitor::primary();
	if (!primary)
		SKIP("no monitor is available on this machine");

	REQUIRE(primary->valid());
	REQUIRE(primary->native_handle() != nullptr);
	REQUIRE_FALSE(primary->name().empty());
	REQUIRE(primary->content_scale().x > 0.0f);
	REQUIRE(primary->content_scale().y > 0.0f);
	REQUIRE(primary->video_mode().size.width > 0);
	REQUIRE(primary->video_mode().size.height > 0);
	REQUIRE_FALSE(primary->video_modes().empty());
	REQUIRE_FALSE(wwin::Monitor::all().empty());

	const std::string name{ primary->name() };
	REQUIRE_FALSE(name.empty());
}
