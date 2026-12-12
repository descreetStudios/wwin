#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include <wcore/types.hpp>

#include <wwin/geometry.hpp>
#include <wwin/input.hpp>
#include <wwin/monitor.hpp>

namespace wwin
{
	namespace internal
	{
		struct WindowCallbacks;
		struct WindowAccess;
	}

	enum class WindowSystem : u8
	{
		Unknown,
		Win32,
		X11,
		Wayland,
		Android,
		MacOS,
	};

	enum class ClientApi : i32
	{
		None = 0,
		OpenGL = 0x00030001,
		OpenGLES = 0x00030002,
	};

	enum class ContextProfile : i32
	{
		Any = 0,
		Core = 0x00032001,
		Compat = 0x00032002,
	};

	enum class ContextRobustness : i32
	{
		None = 0,
		NoResetNotification = 0x00031001,
		LoseContextOnReset = 0x00031002,
	};

	struct ContextConfig
	{
		u32 versionMajor{ 1 };
		u32 versionMinor{ 0 };
		ContextProfile profile{ ContextProfile::Any };
		ContextRobustness robustness{ ContextRobustness::None };
		bool forwardCompatible{ false };
		bool debug{ false };
		bool noError{ false };
	};

	struct WindowConfig
	{
		Size size{ 1280, 720 };
		std::string title{ "wwin" };

		bool resizable{ true };
		bool visible{ true };
		bool decorated{ true };
		bool focused{ true };
		bool autoIconify{ true };
		bool floating{ false };
		bool maximized{ false };
		bool centerCursor{ true };
		bool transparent{ false };
		bool focusOnShow{ true };
		bool mousePassthrough{ false };
		bool scaleToMonitor{ false };

		bool srgb{ false };
		bool doubleBuffer{ true };
		bool stereo{ false };
		u32 depthBits{ 24 };
		u32 stencilBits{ 8 };
		i32 samples{ 0 };
		i32 refreshRate{ -1 };

		ClientApi clientApi{ ClientApi::None };
		ContextConfig context{};

		// Create the window fullscreen on `monitor`, or on the primary
		// monitor when `monitor` is not set.
		bool fullscreen{ false };
		std::optional<Monitor> monitor{};
	};

	class Window;

	struct WindowEvents
	{
		std::function<void(Window&, Point)> move;
		std::function<void(Window&, Size)> resize;
		std::function<void(Window&)> close;
		std::function<void(Window&)> refresh;
		std::function<void(Window&, bool)> focus;
		std::function<void(Window&, bool)> iconify;
		std::function<void(Window&, bool)> maximize;
		std::function<void(Window&, Size)> framebufferResize;
		std::function<void(Window&, Scale)> contentScale;
		std::function<void(Window&, std::string_view)> drop;
		std::function<void(Window&, f64, f64)> scroll;
		std::function<void(Window&, f64, f64)> cursorMove;
		std::function<void(Window&, bool)> cursorEnter;
		std::function<void(Window&, MouseButton, Action, Modifier)> mouseButton;
		std::function<void(Window&, Key, i32, Action, Modifier)> key;
		std::function<void(Window&, u32)> character;
		std::function<void(Window&, u32, Modifier)> characterMods;
	};

	class Window
	{
	public:
		Window() = delete;
		Window(Window&& other) noexcept;
		Window& operator=(Window&& other) noexcept;
		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;
		~Window();

		static Window create(const WindowConfig& config = {});
		static std::optional<Window> try_create(
			const WindowConfig& config = {}) noexcept;

		bool valid() const noexcept { return mHandle != nullptr; }
		explicit operator bool() const noexcept { return valid(); }

		[[nodiscard]] WindowSystem window_system() const noexcept;

		// The platform native window: HWND on Win32, Window (XID) on
		// X11, wl_surface* on Wayland, ANativeWindow* on Android and
		// NSWindow* on macOS.
		[[nodiscard]] void* native_handle() const noexcept;

		// The Win32 module instance (HINSTANCE),
		// or nullptr elsewhere.
		[[nodiscard]] void* instance() const noexcept;

		// The X11 Display* or Wayland wl_display*,
		// or nullptr elsewhere.
		[[nodiscard]] void* display() const noexcept;

		// The macOS CAMetalLayer* backing the window,
		// or nullptr elsewhere.
		[[nodiscard]] void* layer() const noexcept;

		[[nodiscard]] void* user_pointer()
			const noexcept { return mUserPointer; }
		void set_user_pointer(void* pointer) noexcept;

		void set_events(WindowEvents events);

		[[nodiscard]] bool should_close() const;
		void set_should_close(bool close = true) const;

		// This function is a no-op when ClientApi::None is used.
		void swap_buffers() const;
		void make_context_current() const;

		[[nodiscard]] std::string_view title() const;
		void set_title(std::string_view title);

		[[nodiscard]] Size size() const;
		void set_size(Size size) const;
		[[nodiscard]] Size framebuffer_size() const;
		[[nodiscard]] Scale content_scale() const;

		[[nodiscard]] Point position() const;
		void set_position(Point position) const;

		[[nodiscard]] f32 opacity() const;
		void set_opacity(f32 opacity) const;

		void show() const;
		void hide() const;
		void focus() const;
		void iconify() const;
		void restore() const;
		void maximize() const;
		void request_attention() const;

		bool is_visible() const;
		bool is_iconified() const;
		bool is_maximized() const;
		bool is_focused() const;
		bool is_hovered() const;
		bool is_resizable() const;
		bool is_decorated() const;
		bool is_floating() const;

		void set_resizable(bool resizable) const;
		void set_decorated(bool decorated) const;
		void set_floating(bool floating) const;
		void set_auto_iconify(bool autoIconify) const;
		void set_focus_on_show(bool focusOnShow) const;
		void set_mouse_passthrough(bool passthrough) const;

		void set_size_limits(u32 minWidth, u32 minHeight,
			u32 maxWidth = 0, u32 maxHeight = 0) const;
		void set_aspect_ratio(u32 numerator, u32 denominator) const;

		[[nodiscard]] std::optional<Monitor> monitor() const;
		bool is_fullscreen() const;
		void set_fullscreen(const Monitor& monitor, i32 refreshRate = -1) const;
		void set_windowed(Point position, Size size) const;

		[[nodiscard]] Point cursor_position() const;
		void set_cursor_position(Point position) const;
		[[nodiscard]] CursorMode cursor_mode() const;
		void set_cursor_mode(CursorMode mode) const;

		void set_raw_mouse_motion(bool enabled) const;
		[[nodiscard]] bool raw_mouse_motion() const;
		void set_sticky_keys(bool enabled) const;
		[[nodiscard]] bool sticky_keys() const;
		void set_sticky_mouse_buttons(bool enabled) const;
		[[nodiscard]] bool sticky_mouse_buttons() const;

		[[nodiscard]] bool key_pressed(Key key) const;
		[[nodiscard]] bool mouse_button_pressed(MouseButton button) const;

		[[nodiscard]] std::string clipboard_string() const;
		void set_clipboard_string(std::string_view value) const;

	private:
		friend struct internal::WindowCallbacks;
		friend struct internal::WindowAccess;

		explicit Window(void* handle) noexcept;

		void destroy() noexcept;

		void* mHandle{ nullptr };
		WindowEvents mEvents;
		std::string mTitle;
		void* mUserPointer{ nullptr };
	};
} // namespace wwin
