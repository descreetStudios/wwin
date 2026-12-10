#pragma once

#include <wcore/types.hpp>

namespace wwin
{
	[[nodiscard]] f64 time() noexcept;

	void set_time(f64 time) noexcept;

	[[nodiscard]] u64 timer_frequency() noexcept;
	[[nodiscard]] u64 timer_value() noexcept;
} // namespace wwin
