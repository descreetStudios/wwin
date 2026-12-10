#include <wwin/error.hpp>

namespace wwin
{
	Error::Error(ErrorCode code, std::string message)
		: std::runtime_error(message)
		, mCode{ code }
	{
	}

	std::string_view to_string(ErrorCode code) noexcept
	{
		switch (code)
		{
		case ErrorCode::Unknown: return "unknown error";
		case ErrorCode::NotInitialized: return "not initialized";
		case ErrorCode::NoCurrentContext: return "no current context";
		case ErrorCode::InvalidEnum: return "invalid enum";
		case ErrorCode::InvalidValue: return "invalid value";
		case ErrorCode::OutOfMemory: return "out of memory";
		case ErrorCode::ApiUnavailable: return "API unavailable";
		case ErrorCode::VersionUnavailable: return "version unavailable";
		case ErrorCode::PlatformError: return "platform error";
		case ErrorCode::FormatUnavailable: return "format unavailable";
		case ErrorCode::NoWindowContext: return "no window context";
		case ErrorCode::InvalidWindow: return "invalid window";
		case ErrorCode::InvalidMonitor: return "invalid monitor";
		default: return "unknown error";
		}
	}
} // namespace wwin
