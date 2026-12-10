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

		[[nodiscard]] static std::vector<Monitor> all();
		[[nodiscard]] static std::optional<Monitor> primary();
		[[nodiscard]] static std::optional<Monitor>
			from_native(void* handle);
		[[nodiscard]] static std::optional<Monitor>
			monitor_for(const Window& window);

		[[nodiscard]] bool valid() const
			noexcept { return mHandle != nullptr; }
		[[nodiscard]] void* native_handle()
			const noexcept { return mHandle; }

		[[nodiscard]] std::string name() const;
		[[nodiscard]] Point position() const;
		[[nodiscard]] Rect work_area() const;
		[[nodiscard]] Size physical_size() const;
		[[nodiscard]] Scale content_scale() const;

		[[nodiscard]] VideoMode video_mode() const;
		[[nodiscard]] std::vector<VideoMode> video_modes() const;

		bool set_gamma(f32 gamma) const;
		[[nodiscard]] GammaRamp gamma_ramp() const;
		bool set_gamma_ramp(const GammaRamp& ramp) const;

		friend bool operator==(const Monitor&,
			const Monitor&) noexcept = default;

	private:
		void* mHandle{ nullptr };
	};
} // namespace wwin
