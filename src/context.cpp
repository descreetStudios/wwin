#include <wwin/context.hpp>

#include <mutex>
#include <utility>

#include <wcore/log.hpp>

#include "glfw.hpp"
#include "internal.hpp"

namespace wwin
{
	static std::mutex gErrorMutex;
	static std::optional<ErrorInfo> gLastError;
	static ErrorCallback gErrorCallback;
	static bool gInitialized{ false };

	static void error_callback(int code, const char* description)
	{
		ErrorInfo info{ static_cast<ErrorCode>(code),
			description != nullptr ? description : "" };

		ErrorCallback callback;
		{
			std::lock_guard lock{ gErrorMutex };
			gLastError = info;
			callback = gErrorCallback;
		}

		WCORE_ERROR("wwin: GLFW error 0x{:X}: {}",
			code, info.message);

		if (callback)
		{
			try { callback(info); }
			catch (...)
			{
				WCORE_ERROR("wwin: error callback threw an exception");
			}
		}
	}

	bool initialize(const InitHints& hints)
	{
		if (gInitialized)
			return true;

		glfwSetErrorCallback(error_callback);
		clear_last_error();

		glfwInitHint(GLFW_JOYSTICK_HAT_BUTTONS,
			hints.joystickHatButtons ? GLFW_TRUE : GLFW_FALSE);
		glfwInitHint(GLFW_COCOA_CHDIR_RESOURCES,
			hints.cocoaChdirResources ? GLFW_TRUE : GLFW_FALSE);
		glfwInitHint(GLFW_COCOA_MENUBAR,
			hints.cocoaMenuBar ? GLFW_TRUE : GLFW_FALSE);

		if (glfwInit() != GLFW_TRUE)
		{
			gInitialized = false;
			return false;
		}

		gInitialized = true;
		return true;
	}

	void shutdown() noexcept
	{
		if (!gInitialized)
			return;

		glfwTerminate();
		gInitialized = false;
	}

	bool initialized() noexcept
	{
		return gInitialized;
	}

	RuntimeVersion runtime_version() noexcept
	{
		RuntimeVersion version{};
		glfwGetVersion(&version.major,
			&version.minor, &version.revision);
		return version;
	}

	std::string runtime_version_string()
	{
		const RuntimeVersion version{ runtime_version() };
		return std::to_string(version.major) + '.' +
			std::to_string(version.minor) + '.' +
			std::to_string(version.revision);
	}

	void set_error_callback(ErrorCallback callback)
	{
		{
			std::lock_guard lock{ gErrorMutex };
			gErrorCallback = std::move(callback);
		}

		glfwSetErrorCallback(error_callback);
	}

	std::optional<ErrorInfo> last_error()
	{
		std::lock_guard lock{ gErrorMutex };
		return gLastError;
	}

	void clear_last_error()
	{
		std::lock_guard lock{ gErrorMutex };
		gLastError.reset();
	}

	void poll_events() noexcept
	{
		if (!gInitialized)
			return;

		glfwPollEvents();
	}

	void wait_events() noexcept
	{
		if (!gInitialized)
			return;

		glfwWaitEvents();
	}

	void wait_events(f64 timeout) noexcept
	{
		if (!gInitialized)
			return;

		glfwWaitEventsTimeout(
			timeout < 0.0 ? 0.0 : timeout);
	}

	void post_empty_event() noexcept
	{
		if (!gInitialized)
			return;

		glfwPostEmptyEvent();
	}

	namespace internal
	{
		void require_initialized()
		{
			if (!gInitialized)
			{
				throw Error{
					ErrorCode::NotInitialized,
					"wwin::initialize() must be called before using windows",
				};
			}
		}

		void throw_last_error(std::string_view fallback)
		{
			if (std::optional<ErrorInfo> error = last_error())
				throw Error{ error->code, std::move(error->message) };

			throw Error{ ErrorCode::PlatformError,
				std::string{ fallback } };
		}
	} // namespace wwin::internal
} // namespace wwin
