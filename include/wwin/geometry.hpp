#pragma once

#include <compare>

#include <wcore/types.hpp>

namespace wwin
{
	struct Point
	{
		i32 x{ 0 };
		i32 y{ 0 };

		constexpr auto operator<=>(const Point&) const = default;
	};

	struct Size
	{
		u32 width{ 0 };
		u32 height{ 0 };

		constexpr auto operator<=>(const Size&) const = default;
	};

	struct Rect
	{
		i32 x{ 0 };
		i32 y{ 0 };
		u32 width{ 0 };
		u32 height{ 0 };

		constexpr auto operator<=>(const Rect&) const = default;
	};

	struct Scale
	{
		f32 x{ 1.0f };
		f32 y{ 1.0f };

		constexpr auto operator<=>(const Scale&) const = default;
	};
}
