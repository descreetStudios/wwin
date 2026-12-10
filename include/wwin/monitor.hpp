#pragma once

#include <compare>
#include <optional>
#include <string>
#include <vector>

#include <wcore/types.hpp>

#include <wwin/geometry.hpp>

namespace wwin
{
	class Window;

	struct VideoMode
	{
		Size size{};
		u32 redBits{ 8 };
		u32 greenBits{ 8 };
		u32 blueBits{ 8 };
		i32 refreshRate{ 0 };

		constexpr auto operator<=>(const VideoMode&) const = default;
	};

	struct GammaRamp
	{
		std::vector<u16> red;
		std::vector<u16> green;
		std::vector<u16> blue;
	};

	class Monitor
	{
	public:
		Monitor() noexcept = default;
		explicit Monitor(void* handle) noexcept;

		static std::vector<Monitor> all();
		static std::optional<Monitor> primary();
		static std::optional<Monitor> from_native(void* handle);
		static std::optional<Monitor> monitor_for(const Window& window);

		bool valid() const noexcept { return mHandle != nullptr; }
		void* native_handle() const noexcept { return mHandle; }

		std::string name() const;
		Point position() const;
		Rect work_area() const;
		Size physical_size() const;
		Scale content_scale() const;

		VideoMode video_mode() const;
		std::vector<VideoMode> video_modes() const;

		bool set_gamma(f32 gamma) const;
		GammaRamp gamma_ramp() const;
		bool set_gamma_ramp(const GammaRamp& ramp) const;

		friend bool operator==(const Monitor&, const Monitor&) noexcept = default;

	private:
		void* mHandle{ nullptr };
	};
} // namespace wwin
