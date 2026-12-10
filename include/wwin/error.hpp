#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

#include <wcore/types.hpp>

namespace wwin
{
	enum class ErrorCode : i32
	{
		Unknown = 0,

		NotInitialized = 0x00010001,
		NoCurrentContext = 0x00010002,
		InvalidEnum = 0x00010003,
		InvalidValue = 0x00010004,
		OutOfMemory = 0x00010005,
		ApiUnavailable = 0x00010006,
		VersionUnavailable = 0x00010007,
		PlatformError = 0x00010008,
		FormatUnavailable = 0x00010009,
		NoWindowContext = 0x0001000A,

		InvalidWindow = 0x00020001,
		InvalidMonitor = 0x00020002,
	};

	struct ErrorInfo
	{
		ErrorCode code{ ErrorCode::Unknown };
		std::string message;
	};

	class Error : public std::runtime_error
	{
	public:
		Error(ErrorCode code, std::string message);

		ErrorCode code() const noexcept { return mCode; }

	private:
		ErrorCode mCode{ ErrorCode::Unknown };
	};

	[[nodiscard]] std::string_view to_string(ErrorCode code) noexcept;
} // namespace wwin
