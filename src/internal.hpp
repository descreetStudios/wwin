#pragma once

#include <string_view>

#include <wwin/error.hpp>

namespace wwin::internal
{
	void require_initialized();
	[[noreturn]] void throw_last_error(std::string_view fallback);
} // namespace wwin::internal
