#include <wwin/monitor.hpp>

#include <cstddef>

#include <wwin/context.hpp>
#include <wwin/window.hpp>

#include "glfw.hpp"

namespace wwin
{
	[[nodiscard]] static GLFWmonitor* native(const Monitor& monitor) noexcept
	{
		return static_cast<GLFWmonitor*>(monitor.native_handle());
	}

	[[nodiscard]] static VideoMode from_glfw(const GLFWvidmode& mode) noexcept
	{
		return VideoMode{
			Size{
				static_cast<u32>(mode.width),
				static_cast<u32>(mode.height),
			},
			static_cast<u32>(mode.redBits),
			static_cast<u32>(mode.greenBits),
			static_cast<u32>(mode.blueBits),
			mode.refreshRate,
		};
	}

	Monitor::Monitor(void* handle) noexcept
		: mHandle{ handle }
	{
	}

	std::vector<Monitor> Monitor::all()
	{
		if (!initialized())
			return {};

		int count{ 0 };
		GLFWmonitor** monitors{ glfwGetMonitors(&count) };
		if (monitors == nullptr || count <= 0)
			return {};

		std::vector<Monitor> result;
		result.reserve(static_cast<std::size_t>(count));

		for (u32 i{ 0 }; i < static_cast<u32>(count); ++i)
			result.emplace_back(static_cast<void*>(monitors[i]));

		return result;
	}

	std::optional<Monitor> Monitor::primary()
	{
		if (!initialized())
			return std::nullopt;

		GLFWmonitor* monitor{ glfwGetPrimaryMonitor() };
		if (monitor == nullptr)
			return std::nullopt;

		return Monitor{ static_cast<void*>(monitor) };
	}

	std::optional<Monitor> Monitor::from_native(void* handle)
	{
		if (handle == nullptr)
			return std::nullopt;

		return Monitor{ handle };
	}

	std::optional<Monitor> Monitor::monitor_for(const Window& window)
	{
		const wwin::Point position{ window.position() };
		const wwin::Size size{ window.size() };

		const i32 centerX{
			position.x + static_cast<i32>(size.width) / 2 };
		const i32 centerY{
			position.y + static_cast<i32>(size.height) / 2 };

		for (const wwin::Monitor& monitor : wwin::Monitor::all())
		{
			const wwin::Point origin{ monitor.position() };
			const wwin::Size bounds{ monitor.video_mode().size };

			const i32 right{ origin.x + static_cast<i32>(bounds.width) };
			const i32 bottom{ origin.y + static_cast<i32>(bounds.height) };

			if (centerX >= origin.x && centerX < right &&
				centerY >= origin.y && centerY < bottom)
			{
				return monitor;
			}
		}

		return wwin::Monitor::primary();
	}

	std::string Monitor::name() const
	{
		if (!valid())
			return {};

		const char* name{ 
			glfwGetMonitorName(native(*this)) };
		return name != nullptr ? name : "";
	}

	Point Monitor::position() const
	{
		if (!valid())
			return {};

		Point point{};
		glfwGetMonitorPos(
			native(*this), &point.x, &point.y);

		return point;
	}

	Rect Monitor::work_area() const
	{
		if (!valid())
			return {};

		int x{ 0 };
		int y{ 0 };
		int width{ 0 };
		int height{ 0 };
		glfwGetMonitorWorkarea(
			native(*this), &x, &y, &width, &height);

		return Rect{ x, y,
			static_cast<u32>(width),
			static_cast<u32>(height),
		};
	}

	Size Monitor::physical_size() const
	{
		if (!valid())
			return {};

		int width{ 0 };
		int height{ 0 };
		glfwGetMonitorPhysicalSize(
			native(*this), &width, &height);

		return Size{
			static_cast<u32>(width),
			static_cast<u32>(height),
		};
	}

	Scale Monitor::content_scale() const
	{
		if (!valid())
			return {};

		Scale scale{};
		glfwGetMonitorContentScale(
			native(*this), &scale.x, &scale.y);
		return scale;
	}

	VideoMode Monitor::video_mode() const
	{
		if (!valid())
			return {};

		const GLFWvidmode* mode{ 
			glfwGetVideoMode(native(*this)) };
		if (mode == nullptr)
			return {};

		return from_glfw(*mode);
	}

	std::vector<VideoMode> Monitor::video_modes() const
	{
		if (!valid())
			return {};

		int count{ 0 };
		const GLFWvidmode* modes{ 
			glfwGetVideoModes(native(*this), &count) };
		if (modes == nullptr || count <= 0)
			return {};

		std::vector<VideoMode> result;
		result.reserve(static_cast<std::size_t>(count));

		for (i32 i{ 0 }; i < count; ++i)
			result.push_back(from_glfw(modes[i]));

		return result;
	}

	bool Monitor::set_gamma(f32 gamma) const
	{
		if (!valid())
			return false;

		glfwSetGamma(native(*this), gamma);
		return true;
	}

	GammaRamp Monitor::gamma_ramp() const
	{
		if (!valid())
			return {};

		const GLFWgammaramp* ramp{ 
			glfwGetGammaRamp(native(*this)) };
		if (ramp == nullptr)
			return {};

		GammaRamp result;
		result.red.assign(ramp->red, ramp->red + ramp->size);
		result.green.assign(ramp->green, ramp->green + ramp->size);
		result.blue.assign(ramp->blue, ramp->blue + ramp->size);
		return result;
	}

	bool Monitor::set_gamma_ramp(const GammaRamp& ramp) const
	{
		if (!valid())
			return false;

		if (ramp.red.empty() ||
			ramp.red.size() != ramp.green.size() ||
			ramp.red.size() != ramp.blue.size())
		{
			return false;
		}

		GLFWgammaramp nativeRamp{};
		nativeRamp.red = const_cast<unsigned short*>(ramp.red.data());
		nativeRamp.green = const_cast<unsigned short*>(ramp.green.data());
		nativeRamp.blue = const_cast<unsigned short*>(ramp.blue.data());
		nativeRamp.size = static_cast<unsigned int>(ramp.red.size());

		glfwSetGammaRamp(native(*this), &nativeRamp);
		return true;
	}
} // namespace wwin
