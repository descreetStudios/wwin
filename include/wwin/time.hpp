#pragma once

#include <wcore/types.hpp>

namespace wwin
{
	f64 time() noexcept;

	void set_time(f64 time) noexcept;

	u64 timer_frequency() noexcept;
	u64 timer_value() noexcept;
} // namespace wwin
