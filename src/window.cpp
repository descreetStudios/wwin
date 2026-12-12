#include <wwin/window.hpp>

#include <algorithm>
#include <exception>
#include <limits>
#include <utility>

#include <wcore/log.hpp>

#include <wwin/context.hpp>
#include <wwin/error.hpp>

#include "glfw_native.hpp"
#include "internal.hpp"

namespace wwin
{
	[[nodiscard]] static int to_glfw(bool value) noexcept
	{
		return value ? GLFW_TRUE : GLFW_FALSE;
	}

	[[nodiscard]] static int to_limit(u32 value) noexcept
	{
		if (value == 0)
			return GLFW_DONT_CARE;

		const auto maximum = static_cast<u32>(
			std::numeric_limits<int>::max());
		return value > maximum 
			? std::numeric_limits<int>::max() 
			: static_cast<int>(value);
	}

	struct internal::WindowAccess
	{
		[[nodiscard]] static void* glfw_window(
			const Window& window) noexcept
		{
			return window.mHandle;
		}
	};

	[[nodiscard]] static GLFWwindow* checked(const Window& window)
	{
		GLFWwindow* handle{ static_cast<GLFWwindow*>(
			internal::WindowAccess::glfw_window(window)) };

		if (handle == nullptr)
		{
			throw Error{ ErrorCode::InvalidWindow,
				"window is not valid" };
		}

		return handle;
	}

	struct internal::WindowCallbacks
	{
		[[nodiscard]] static Window* from(GLFWwindow* handle) noexcept
		{
			return static_cast<Window*>(glfwGetWindowUserPointer(handle));
		}

		static void on_move(GLFWwindow* handle, int x, int y)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.move)
				window->mEvents.move(*window, Point{ x, y });
		}

		static void on_resize(GLFWwindow* handle, int width, int height)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.resize)
			{
				window->mEvents.resize(*window, Size{
					static_cast<u32>(width),
					static_cast<u32>(height),
				});
			}
		}

		static void on_close(GLFWwindow* handle)
		{
			glfwSetWindowShouldClose(handle, GLFW_TRUE);

			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.close)
				window->mEvents.close(*window);
		}

		static void on_refresh(GLFWwindow* handle)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.refresh)
				window->mEvents.refresh(*window);
		}

		static void on_focus(GLFWwindow* handle, int focused)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.focus)
				window->mEvents.focus(*window, focused == GLFW_TRUE);
		}

		static void on_iconify(GLFWwindow* handle, int iconified)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.iconify)
				window->mEvents.iconify(*window, iconified == GLFW_TRUE);
		}

		static void on_maximize(GLFWwindow* handle, int maximized)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.maximize)
				window->mEvents.maximize(*window, maximized == GLFW_TRUE);
		}

		static void on_framebuffer_resize(GLFWwindow* handle, int width, int height)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.framebufferResize)
			{
				window->mEvents.framebufferResize(*window, Size{
					static_cast<u32>(width),
					static_cast<u32>(height),
				});
			}
		}

		static void on_content_scale(GLFWwindow* handle, float xscale, float yscale)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.contentScale)
			{
				window->mEvents.contentScale(
					*window, Scale{ xscale, yscale, });
			}
		}

		static void on_drop(GLFWwindow* handle, int count, const char** paths)
		{
			Window* window{ from(handle) };
			if (window == nullptr || !window->mEvents.drop)
				return;

			for (i32 i{ 0 }; i < count; ++i)
			{
				const char* path{ paths != nullptr ? paths[i] : nullptr };
				window->mEvents.drop(*window, path != nullptr ? path : "");
			}
		}

		static void on_scroll(GLFWwindow* handle, double xoffset, double yoffset)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.scroll)
				window->mEvents.scroll(*window, xoffset, yoffset);
		}

		static void on_cursor_move(GLFWwindow* handle, double x, double y)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.cursorMove)
				window->mEvents.cursorMove(*window, x, y);
		}

		static void on_cursor_enter(GLFWwindow* handle, int entered)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.cursorEnter)
				window->mEvents.cursorEnter(*window, entered == GLFW_TRUE);
		}

		static void on_mouse_button(GLFWwindow* handle,
			int button, int action, int mods)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.mouseButton)
			{
				window->mEvents.mouseButton(*window,
					static_cast<MouseButton>(button),
					static_cast<Action>(action),
					static_cast<Modifier>(static_cast<u32>(mods)));
			}
		}

		static void on_key(GLFWwindow* handle, int key,
			int scancode, int action, int mods)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.key)
			{
				window->mEvents.key( *window,
					static_cast<Key>(key), scancode,
					static_cast<Action>(action),
					static_cast<Modifier>(static_cast<u32>(mods)));
			}
		}

		static void on_character(GLFWwindow* handle, unsigned codepoint)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.character)
				window->mEvents.character(*window, codepoint);
		}

		static void on_character_mods(
			GLFWwindow* handle, unsigned codepoint, int mods)
		{
			Window* window{ from(handle) };
			if (window != nullptr && window->mEvents.characterMods)
			{
				window->mEvents.characterMods(*window, codepoint,
					static_cast<Modifier>(static_cast<u32>(mods)));
			}
		}
	};

	Window::Window(void* handle) noexcept
		: mHandle{ handle }
	{
	}

	Window::Window(Window&& other) noexcept
		: mHandle{ other.mHandle }
		, mEvents{ std::move(other.mEvents) }
		, mTitle{ std::move(other.mTitle) }
		, mUserPointer{ other.mUserPointer }
	{
		other.mHandle = nullptr;
		other.mUserPointer = nullptr;

		if (mHandle != nullptr && initialized())
		{
			glfwSetWindowUserPointer(
				static_cast<GLFWwindow*>(mHandle), this);
		}
	}

	Window& Window::operator=(Window&& other) noexcept
	{
		if (this == &other)
			return *this;

		destroy();

		mHandle = other.mHandle;
		mEvents = std::move(other.mEvents);
		mTitle = std::move(other.mTitle);
		mUserPointer = other.mUserPointer;
		other.mHandle = nullptr;
		other.mUserPointer = nullptr;

		if (mHandle != nullptr && initialized())
		{
			glfwSetWindowUserPointer(
				static_cast<GLFWwindow*>(mHandle), this);
		}

		return *this;
	}

	Window::~Window()
	{
		destroy();
	}

	void Window::destroy() noexcept
	{
		GLFWwindow* handle{ static_cast<GLFWwindow*>(mHandle) };
		mHandle = nullptr;

		if (handle == nullptr || !initialized())
			return;

		if (glfwGetWindowUserPointer(handle) == this)
			glfwSetWindowUserPointer(handle, nullptr);

		glfwDestroyWindow(handle);
	}

	Window Window::create(const WindowConfig& config)
	{
		internal::require_initialized();

		if (config.size.width == 0 || config.size.height == 0)
		{
			throw Error{
				ErrorCode::InvalidValue,
				"window size must be greater than zero",
			};
		}

		if (config.monitor && !config.monitor->valid())
		{
			throw Error{
				ErrorCode::InvalidMonitor,
				"fullscreen window requires a valid monitor",
			};
		}

		std::optional<Monitor> target{};
		if (config.fullscreen)
		{
			target = config.monitor ? config.monitor : Monitor::primary();
			if (!target || !target->valid())
			{
				throw Error{
					ErrorCode::InvalidMonitor,
					"fullscreen window requires a valid monitor",
				};
			}
		}

		glfwDefaultWindowHints();

		glfwWindowHint(GLFW_RESIZABLE, to_glfw(config.resizable));
		glfwWindowHint(GLFW_VISIBLE, to_glfw(config.visible));
		glfwWindowHint(GLFW_DECORATED, to_glfw(config.decorated));
		glfwWindowHint(GLFW_FOCUSED, to_glfw(config.focused));
		glfwWindowHint(GLFW_AUTO_ICONIFY, to_glfw(config.autoIconify));
		glfwWindowHint(GLFW_FLOATING, to_glfw(config.floating));
		glfwWindowHint(GLFW_MAXIMIZED, to_glfw(config.maximized));
		glfwWindowHint(GLFW_CENTER_CURSOR, to_glfw(config.centerCursor));
		glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, to_glfw(config.transparent));
		glfwWindowHint(GLFW_FOCUS_ON_SHOW, to_glfw(config.focusOnShow));
		glfwWindowHint(GLFW_MOUSE_PASSTHROUGH, to_glfw(config.mousePassthrough));
		glfwWindowHint(GLFW_SCALE_TO_MONITOR, to_glfw(config.scaleToMonitor));

		glfwWindowHint(GLFW_SRGB_CAPABLE, to_glfw(config.srgb));
		glfwWindowHint(GLFW_DOUBLEBUFFER, to_glfw(config.doubleBuffer));
		glfwWindowHint(GLFW_STEREO, to_glfw(config.stereo));
		glfwWindowHint(GLFW_DEPTH_BITS, static_cast<int>(config.depthBits));
		glfwWindowHint(GLFW_STENCIL_BITS, static_cast<int>(config.stencilBits));
		glfwWindowHint(GLFW_SAMPLES, config.samples);
		glfwWindowHint(GLFW_REFRESH_RATE, config.refreshRate);

		glfwWindowHint(GLFW_CLIENT_API, static_cast<int>(config.clientApi));
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,
			static_cast<int>(config.context.versionMajor));
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,
			static_cast<int>(config.context.versionMinor));
		glfwWindowHint(GLFW_OPENGL_PROFILE,
			static_cast<int>(config.context.profile));
		glfwWindowHint(GLFW_CONTEXT_ROBUSTNESS,
			static_cast<int>(config.context.robustness));
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT,
			to_glfw(config.context.forwardCompatible));
		glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT,
			to_glfw(config.context.debug));
		glfwWindowHint(GLFW_CONTEXT_NO_ERROR,
			to_glfw(config.context.noError));

		GLFWmonitor* monitor{ target 
			? static_cast<GLFWmonitor*>(target->native_handle())
			: nullptr };

		GLFWwindow* handle{ glfwCreateWindow(
			static_cast<int>(config.size.width),
			static_cast<int>(config.size.height),
			config.title.c_str(), monitor, nullptr) };

		if (handle == nullptr)
			internal::throw_last_error("failed to create window");

		Window window{ static_cast<void*>(handle) };
		window.mTitle = config.title;

		glfwSetWindowUserPointer(handle, &window);

		glfwSetWindowPosCallback(handle, internal::WindowCallbacks::on_move);
		glfwSetWindowSizeCallback(handle, internal::WindowCallbacks::on_resize);
		glfwSetWindowCloseCallback(handle, internal::WindowCallbacks::on_close);
		glfwSetWindowRefreshCallback(handle, internal::WindowCallbacks::on_refresh);
		glfwSetWindowFocusCallback(handle, internal::WindowCallbacks::on_focus);
		glfwSetWindowIconifyCallback(handle, internal::WindowCallbacks::on_iconify);
		glfwSetWindowMaximizeCallback(handle, internal::WindowCallbacks::on_maximize);
		glfwSetFramebufferSizeCallback(
			handle, internal::WindowCallbacks::on_framebuffer_resize);
		glfwSetWindowContentScaleCallback(
			handle, internal::WindowCallbacks::on_content_scale);
		glfwSetDropCallback(handle, internal::WindowCallbacks::on_drop);
		glfwSetScrollCallback(handle, internal::WindowCallbacks::on_scroll);
		glfwSetCursorPosCallback(handle, internal::WindowCallbacks::on_cursor_move);
		glfwSetCursorEnterCallback(handle, internal::WindowCallbacks::on_cursor_enter);
		glfwSetMouseButtonCallback(handle, internal::WindowCallbacks::on_mouse_button);
		glfwSetKeyCallback(handle, internal::WindowCallbacks::on_key);
		glfwSetCharCallback(handle, internal::WindowCallbacks::on_character);
		glfwSetCharModsCallback(handle, internal::WindowCallbacks::on_character_mods);

		return window;
	}

	std::optional<Window> Window::try_create(const WindowConfig& config) noexcept
	{
		try { return create(config); }
		catch (const std::exception& error)
		{
			WCORE_ERROR("wwin: failed to create window: {}", error.what());
		}
		catch (...)
		{
			WCORE_ERROR("wwin: failed to create window: unknown error");
		}

		return std::nullopt;
	}

	WindowSystem Window::window_system() const noexcept
	{
		if (mHandle == nullptr)
			return WindowSystem::Unknown;

#if defined(_WIN32)
		return WindowSystem::Win32;
#elif defined(__APPLE__)
		return WindowSystem::MacOS;
#elif defined(__ANDROID__)
		return WindowSystem::Android;
#else
		switch (glfwGetPlatform())
		{
		case GLFW_PLATFORM_WIN32:
			return WindowSystem::Win32;
		case GLFW_PLATFORM_COCOA:
			return WindowSystem::MacOS;
		case GLFW_PLATFORM_X11:
			return WindowSystem::X11;
		case GLFW_PLATFORM_WAYLAND:
			return WindowSystem::Wayland;
		default:
			return WindowSystem::Unknown;
		}
#endif
	}

	void* Window::native_handle() const noexcept
	{
		if (mHandle == nullptr)
			return nullptr;

		GLFWwindow* handle{ static_cast<GLFWwindow*>(mHandle) };

#if defined(_WIN32)
		return static_cast<void*>(glfwGetWin32Window(handle));
#elif defined(__APPLE__)
		return static_cast<void*>(glfwGetCocoaWindow(handle));
#elif defined(__ANDROID__)
		return static_cast<void*>(glfwGetAndroidWindow(handle));
#else
		switch (glfwGetPlatform())
		{
#if defined(WWIN_USE_X11)
		case GLFW_PLATFORM_X11:
			return reinterpret_cast<void*>(
				static_cast<std::uintptr_t>(glfwGetX11Window(handle)));
#endif
#if defined(WWIN_USE_WAYLAND)
		case GLFW_PLATFORM_WAYLAND:
			return static_cast<void*>(glfwGetWaylandWindow(handle));
#endif
		default:
			return nullptr;
		}
#endif
	}

	void* Window::instance() const noexcept
	{
#if defined(_WIN32)
		return mHandle != nullptr
			? static_cast<void*>(GetModuleHandleW(nullptr))
			: nullptr;
#else
		return nullptr;
#endif
	}

	void* Window::display() const noexcept
	{
		if (mHandle == nullptr)
			return nullptr;

#if defined(WWIN_USE_X11) || defined(WWIN_USE_WAYLAND)
		switch (window_system())
		{
#if defined(WWIN_USE_X11)
		case WindowSystem::X11:
			return static_cast<void*>(glfwGetX11Display());
#endif
#if defined(WWIN_USE_WAYLAND)
		case WindowSystem::Wayland:
			return static_cast<void*>(glfwGetWaylandDisplay());
#endif
		default:
			return nullptr;
		}
#else
		return nullptr;
#endif
	}

#if !defined(__APPLE__)
	void* Window::layer() const noexcept
	{
		return nullptr;
	}
#endif

	void Window::set_user_pointer(void* pointer) noexcept
	{
		if (mHandle != nullptr)
			mUserPointer = pointer;
	}

	void Window::set_events(WindowEvents events)
	{
		(void)checked(*this);
		mEvents = std::move(events);
	}

	bool Window::should_close() const
	{
		return glfwWindowShouldClose(checked(*this)) == GLFW_TRUE;
	}

	void Window::set_should_close(bool close) const
	{
		glfwSetWindowShouldClose(checked(*this), to_glfw(close));
	}

	void Window::swap_buffers() const
	{
		glfwSwapBuffers(checked(*this));
	}

	void Window::make_context_current() const
	{
		glfwMakeContextCurrent(checked(*this));
	}

	std::string_view Window::title() const
	{
		(void)checked(*this);
		return mTitle;
	}

	void Window::set_title(std::string_view title)
	{
		GLFWwindow* handle{ checked(*this) };
		mTitle = std::string{ title };
		glfwSetWindowTitle(handle, mTitle.c_str());
	}

	Size Window::size() const
	{
		int width{ 0 };
		int height{ 0 };
		glfwGetWindowSize(checked(*this), &width, &height);

		return Size{
			static_cast<u32>(width),
			static_cast<u32>(height),
		};
	}

	void Window::set_size(Size size) const
	{
		glfwSetWindowSize(checked(*this),
			static_cast<int>(size.width),
			static_cast<int>(size.height));
	}

	Size Window::framebuffer_size() const
	{
		int width{ 0 };
		int height{ 0 };
		glfwGetFramebufferSize(checked(*this), &width, &height);

		return Size{
			static_cast<u32>(width),
			static_cast<u32>(height),
		};
	}

	Scale Window::content_scale() const
	{
		Scale scale{};
		glfwGetWindowContentScale(checked(*this), &scale.x, &scale.y);
		return scale;
	}

	Point Window::position() const
	{
		Point point{};
		glfwGetWindowPos(checked(*this), &point.x, &point.y);
		return point;
	}

	void Window::set_position(Point position) const
	{
		glfwSetWindowPos(checked(*this), position.x, position.y);
	}

	f32 Window::opacity() const
	{
		return glfwGetWindowOpacity(checked(*this));
	}

	void Window::set_opacity(f32 opacity) const
	{
		glfwSetWindowOpacity(checked(*this),
			std::clamp(opacity, 0.0f, 1.0f));
	}

	void Window::show() const
	{
		glfwShowWindow(checked(*this));
	}

	void Window::hide() const
	{
		glfwHideWindow(checked(*this));
	}

	void Window::focus() const
	{
		glfwFocusWindow(checked(*this));
	}

	void Window::iconify() const
	{
		glfwIconifyWindow(checked(*this));
	}

	void Window::restore() const
	{
		glfwRestoreWindow(checked(*this));
	}

	void Window::maximize() const
	{
		glfwMaximizeWindow(checked(*this));
	}

	void Window::request_attention() const
	{
		glfwRequestWindowAttention(checked(*this));
	}

	bool Window::is_visible() const
	{
		return glfwGetWindowAttrib(checked(*this),
			GLFW_VISIBLE) == GLFW_TRUE;
	}

	bool Window::is_iconified() const
	{
		return glfwGetWindowAttrib(checked(*this),
			GLFW_ICONIFIED) == GLFW_TRUE;
	}

	bool Window::is_maximized() const
	{
		return glfwGetWindowAttrib(checked(*this),
			GLFW_MAXIMIZED) == GLFW_TRUE;
	}

	bool Window::is_focused() const
	{
		return glfwGetWindowAttrib(checked(*this),
			GLFW_FOCUSED) == GLFW_TRUE;
	}

	bool Window::is_hovered() const
	{
		return glfwGetWindowAttrib(checked(*this),
			GLFW_HOVERED) == GLFW_TRUE;
	}

	bool Window::is_resizable() const
	{
		return glfwGetWindowAttrib(checked(*this),
			GLFW_RESIZABLE) == GLFW_TRUE;
	}

	bool Window::is_decorated() const
	{
		return glfwGetWindowAttrib(checked(*this),
			GLFW_DECORATED) == GLFW_TRUE;
	}

	bool Window::is_floating() const
	{
		return glfwGetWindowAttrib(checked(*this),
			GLFW_FLOATING) == GLFW_TRUE;
	}

	void Window::set_resizable(bool resizable) const
	{
		glfwSetWindowAttrib(checked(*this),
			GLFW_RESIZABLE, to_glfw(resizable));
	}

	void Window::set_decorated(bool decorated) const
	{
		glfwSetWindowAttrib(checked(*this),
			GLFW_DECORATED, to_glfw(decorated));
	}

	void Window::set_floating(bool floating) const
	{
		glfwSetWindowAttrib(checked(*this),
			GLFW_FLOATING, to_glfw(floating));
	}

	void Window::set_auto_iconify(bool autoIconify) const
	{
		glfwSetWindowAttrib(checked(*this),
			GLFW_AUTO_ICONIFY, to_glfw(autoIconify));
	}

	void Window::set_focus_on_show(bool focusOnShow) const
	{
		glfwSetWindowAttrib(checked(*this),
			GLFW_FOCUS_ON_SHOW, to_glfw(focusOnShow));
	}

	void Window::set_mouse_passthrough(bool passthrough) const
	{
		glfwSetWindowAttrib(checked(*this),
			GLFW_MOUSE_PASSTHROUGH, to_glfw(passthrough));
	}

	void Window::set_size_limits(u32 minWidth, u32 minHeight,
		u32 maxWidth, u32 maxHeight) const
	{
		glfwSetWindowSizeLimits(checked(*this),
			to_limit(minWidth), to_limit(minHeight),
			to_limit(maxWidth), to_limit(maxHeight));
	}

	void Window::set_aspect_ratio(u32 numerator, u32 denominator) const
	{
		if (numerator == 0 || denominator == 0)
		{
			glfwSetWindowAspectRatio(checked(*this),
				GLFW_DONT_CARE, GLFW_DONT_CARE);
			return;
		}

		glfwSetWindowAspectRatio(
			checked(*this), static_cast<int>(numerator),
			static_cast<int>(denominator));
	}

	std::optional<Monitor> Window::monitor() const
	{
		GLFWmonitor* monitor{ glfwGetWindowMonitor(checked(*this)) };
		if (monitor == nullptr)
			return std::nullopt;

		return Monitor{ static_cast<void*>(monitor) };
	}

	bool Window::is_fullscreen() const
	{
		return glfwGetWindowMonitor(checked(*this)) != nullptr;
	}

	void Window::set_fullscreen(const Monitor& monitor, i32 refreshRate) const
	{
		if (!monitor.valid())
		{
			throw Error{
				ErrorCode::InvalidMonitor,
				"fullscreen window requires a valid monitor",
			};
		}

		const VideoMode mode{ monitor.video_mode() };
		if (mode.size.width == 0 || mode.size.height == 0)
		{
			throw Error{
				ErrorCode::InvalidMonitor,
				"monitor has no current video mode",
			};
		}

		const int rate{ refreshRate >= 0 ? refreshRate
			: (mode.refreshRate > 0 ? 
				mode.refreshRate : GLFW_DONT_CARE) };

		glfwSetWindowMonitor(checked(*this),
			static_cast<GLFWmonitor*>(monitor.native_handle()),
			0, 0, static_cast<int>(mode.size.width),
			static_cast<int>(mode.size.height), rate);
	}

	void Window::set_windowed(Point position, Size size) const
	{
		glfwSetWindowMonitor(checked(*this), nullptr,
			position.x, position.y,
			static_cast<int>(size.width),
			static_cast<int>(size.height),
			GLFW_DONT_CARE);
	}

	Point Window::cursor_position() const
	{
		double x{ 0.0 };
		double y{ 0.0 };
		glfwGetCursorPos(checked(*this), &x, &y);
		return Point{ static_cast<i32>(x), static_cast<i32>(y) };
	}

	void Window::set_cursor_position(Point position) const
	{
		glfwSetCursorPos(checked(*this), position.x, position.y);
	}

	CursorMode Window::cursor_mode() const
	{
		return static_cast<CursorMode>(
			glfwGetInputMode(checked(*this), GLFW_CURSOR));
	}

	void Window::set_cursor_mode(CursorMode mode) const
	{
		glfwSetInputMode(checked(*this),
			GLFW_CURSOR, static_cast<int>(mode));
	}

	void Window::set_raw_mouse_motion(bool enabled) const
	{
		glfwSetInputMode(checked(*this),
			GLFW_RAW_MOUSE_MOTION, to_glfw(enabled));
	}

	bool Window::raw_mouse_motion() const
	{
		return glfwGetInputMode(checked(*this),
			GLFW_RAW_MOUSE_MOTION) == GLFW_TRUE;
	}

	void Window::set_sticky_keys(bool enabled) const
	{
		glfwSetInputMode(checked(*this),
			GLFW_STICKY_KEYS, to_glfw(enabled));
	}

	bool Window::sticky_keys() const
	{
		return glfwGetInputMode(checked(*this),
			GLFW_STICKY_KEYS) == GLFW_TRUE;
	}

	void Window::set_sticky_mouse_buttons(bool enabled) const
	{
		glfwSetInputMode(checked(*this),
			GLFW_STICKY_MOUSE_BUTTONS, to_glfw(enabled));
	}

	bool Window::sticky_mouse_buttons() const
	{
		return glfwGetInputMode(checked(*this),
			GLFW_STICKY_MOUSE_BUTTONS) == GLFW_TRUE;
	}

	bool Window::key_pressed(Key key) const
	{
		const int value{ static_cast<int>(key) };
		if (value < 0 || value > static_cast<int>(Key::Menu))
			return false;

		return glfwGetKey(checked(*this), value) == GLFW_PRESS;
	}

	bool Window::mouse_button_pressed(MouseButton button) const
	{
		const int value{ static_cast<int>(button) };
		if (value < static_cast<int>(MouseButton::Left) ||
			value > static_cast<int>(MouseButton::Button8))
		{
			return false;
		}

		return glfwGetMouseButton(checked(*this), value) == GLFW_PRESS;
	}

	std::string Window::clipboard_string() const
	{
		const char* text{ glfwGetClipboardString(checked(*this)) };
		return text != nullptr ? text : "";
	}

	void Window::set_clipboard_string(std::string_view value) const
	{
		const std::string text{ value };
		glfwSetClipboardString(checked(*this), text.c_str());
	}
} // namespace wwin