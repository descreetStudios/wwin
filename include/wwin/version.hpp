#pragma once

#include <iosfwd>
#include <string>
#include <string_view>

#include <wcore/types.hpp>

#include <wwin/version.generated.hpp>

namespace wwin
{
	struct Version
	{
		u32 major{ 0 };
		u32 minor{ 0 };
		u32 patch{ 0 };

		constexpr auto operator<=>(const Version&) const = default;
	};

	inline constexpr Version CurrentVersion{
		WWIN_VERSION_MAJOR,
		WWIN_VERSION_MINOR,
		WWIN_VERSION_PATCH,
	};
	inline constexpr std::string_view CurrentVersionString{
		WWIN_VERSION_STRING };

	[[nodiscard]] Version version() noexcept;
	[[nodiscard]] const char* version_str() noexcept;
	[[nodiscard]] std::string_view version_string() noexcept;

	[[nodiscard]] std::string to_string(const Version& v);
	std::ostream& operator<<(std::ostream& os, const Version& v);
} // namespace wwin
