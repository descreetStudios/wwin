#include <catch2/catch_test_macros.hpp>

#include <wcore/log.hpp>

#include <wwin/context.hpp>
#include <wwin/error.hpp>
#include <wwin/window.hpp>

#include <utility>

#if defined(_WIN32)
#include <windows.h>
#endif

struct ContextGuard
{

	~ContextGuard()
	{
		wwin::shutdown();
	}
};

static wwin::WindowConfig hidden_config()
{
	wwin::WindowConfig config;
	config.size = { 320, 240 };
	config.title = "wwin test window";
	config.visible = false;
	config.resizable = false;
	return config;
}

TEST_CASE("window config has sensible defaults", "[window]")
{
	const wwin::WindowConfig config{};

	REQUIRE(config.size == wwin::Size{ 1280, 720 });
	REQUIRE(config.title == "wwin");
	REQUIRE(config.resizable);
	REQUIRE(config.visible);
	REQUIRE(config.decorated);
	REQUIRE(config.focused);
	REQUIRE(config.clientApi == wwin::ClientApi::None);
	REQUIRE_FALSE(config.fullscreen);
	REQUIRE_FALSE(config.monitor.has_value());
}

TEST_CASE("window creation requires initialization", "[window]")
{
	const wcore::log::LogSilencer silencer;

	REQUIRE_FALSE(wwin::Window::try_create(hidden_config()).has_value());
}

TEST_CASE("zero sized windows are rejected", "[window]")
{
	const wcore::log::LogSilencer silencer;

	if (!wwin::initialize())
		SKIP("GLFW could not be initialized on this machine");

	ContextGuard guard{};

	wwin::WindowConfig config{ hidden_config() };
	config.size = { 0, 0 };

	REQUIRE_FALSE(wwin::Window::try_create(config).has_value());
}

TEST_CASE("fullscreen windows require a valid monitor", "[window]")
{
	const wcore::log::LogSilencer silencer;

	if (!wwin::initialize())
		SKIP("GLFW could not be initialized on this machine");

	ContextGuard guard{};

	wwin::WindowConfig config{ hidden_config() };
	config.fullscreen = true;
	config.monitor = wwin::Monitor{};

	REQUIRE_THROWS_AS(wwin::Window::create(config), wwin::Error);
}

TEST_CASE("windows can be created and moved", "[window]")
{
	if (!wwin::initialize())
		SKIP("GLFW could not be initialized on this machine");

	ContextGuard guard{};

	auto created = wwin::Window::try_create(hidden_config());
	if (!created)
		SKIP("window creation is not available on this machine");

	wwin::Window window{ std::move(*created) };

	REQUIRE(window.valid());
	REQUIRE(static_cast<bool>(window));
	REQUIRE(window.native_handle() != nullptr);
	REQUIRE(window.title() == "wwin test window");
	REQUIRE(window.size() == wwin::Size{ 320, 240 });
	REQUIRE(window.framebuffer_size().width > 0);
	REQUIRE(window.framebuffer_size().height > 0);
	REQUIRE_FALSE(window.should_close());
	REQUIRE_FALSE(window.is_fullscreen());

	window.set_should_close();
	REQUIRE(window.should_close());
	window.set_should_close(false);

	window.set_title("wwin renamed window");
	REQUIRE(window.title() == "wwin renamed window");

	window.set_size({ 400, 300 });
	REQUIRE(window.size().width > 0);
	REQUIRE(window.size().height > 0);

	int userValue{ 42 };
	window.set_user_pointer(&userValue);
	REQUIRE(window.user_pointer() == &userValue);

	wwin::WindowEvents events;
	events.close = [](wwin::Window&) {};
	window.set_events(std::move(events));

	wwin::Window moved{ std::move(window) };
	REQUIRE_FALSE(window.valid());
	REQUIRE(window.native_handle() == nullptr);
	REQUIRE_THROWS_AS(window.size(), wwin::Error);
	REQUIRE(moved.valid());
	REQUIRE(moved.user_pointer() == &userValue);
}

#if defined(_WIN32)
TEST_CASE("windows expose their win32 handles", "[window]")
{
	if (!wwin::initialize())
		SKIP("GLFW could not be initialized on this machine");

	ContextGuard guard{};

	auto created = wwin::Window::try_create(hidden_config());
	if (!created)
		SKIP("window creation is not available on this machine");

	wwin::Window window{ std::move(*created) };

	REQUIRE(window.window_system() == wwin::WindowSystem::Win32);

	auto hwnd = static_cast<HWND>(window.native_handle());
	REQUIRE(hwnd != nullptr);
	REQUIRE(IsWindow(hwnd));

	auto instance = static_cast<HINSTANCE>(window.instance());
	REQUIRE(instance != nullptr);

	REQUIRE(window.display() == nullptr);
	REQUIRE(window.layer() == nullptr);

	wwin::Window moved{ std::move(window) };
	REQUIRE(moved.native_handle() != nullptr);
	REQUIRE(window.native_handle() == nullptr);
	REQUIRE(window.instance() == nullptr);
	REQUIRE(window.window_system() == wwin::WindowSystem::Unknown);
}
#endif

TEST_CASE("window input settings can be queried", "[window]")
{
	if (!wwin::initialize())
		SKIP("GLFW could not be initialized on this machine");

	ContextGuard guard{};

	auto window = wwin::Window::try_create(hidden_config());
	if (!window)
		SKIP("window creation is not available on this machine");

	REQUIRE_FALSE(window->key_pressed(wwin::Key::Unknown));
	REQUIRE_FALSE(window->key_pressed(static_cast<wwin::Key>(9999)));
	REQUIRE_FALSE(window->mouse_button_pressed(
		static_cast<wwin::MouseButton>(99)));

	window->set_cursor_mode(wwin::CursorMode::Hidden);
	REQUIRE(window->cursor_mode() == wwin::CursorMode::Hidden);
	window->set_cursor_mode(wwin::CursorMode::Normal);

	window->set_sticky_keys(true);
	REQUIRE(window->sticky_keys());
	window->set_sticky_keys(false);
	REQUIRE_FALSE(window->sticky_keys());

	window->set_sticky_mouse_buttons(true);
	REQUIRE(window->sticky_mouse_buttons());
	window->set_sticky_mouse_buttons(false);
	REQUIRE_FALSE(window->sticky_mouse_buttons());
}
