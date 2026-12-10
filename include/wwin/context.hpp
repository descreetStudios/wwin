#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>

#include <wcore/types.hpp>

#include <wwin/error.hpp>

namespace wwin
{
	struct InitHints
	{
		bool joystickHatButtons{ true };
		bool cocoaChdirResources{ true };
		bool cocoaMenuBar{ true };
	};

	struct RuntimeVersion
	{
		i32 major{ 0 };
		i32 minor{ 0 };
		i32 revision{ 0 };

		constexpr auto operator<=>(const RuntimeVersion&) const = default;
	};

	bool initialize(const InitHints& hints = {});
	void shutdown() noexcept;

	bool initialized() noexcept;

	[[nodiscard]] RuntimeVersion runtime_version() noexcept;
	[[nodiscard]] std::string runtime_version_string();

	using ErrorCallback = std::function<void(const ErrorInfo&)>;

	void set_error_callback(ErrorCallback callback);

	[[nodiscard]] std::optional<ErrorInfo> last_error();
	void clear_last_error();

	void poll_events() noexcept;
	void wait_events() noexcept;
	void wait_events(f64 timeout) noexcept;
	void post_empty_event() noexcept;
} // namespace wwin
