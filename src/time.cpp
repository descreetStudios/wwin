#include <wwin/time.hpp>

#include "glfw.hpp"

namespace wwin
{
	f64 time() noexcept
	{
		return glfwGetTime();
	}

	void set_time(f64 time) noexcept
	{
		glfwSetTime(time);
	}

	u64 timer_frequency() noexcept
	{
		return glfwGetTimerFrequency();
	}

	u64 timer_value() noexcept
	{
		return glfwGetTimerValue();
	}
} // namespace wwin
