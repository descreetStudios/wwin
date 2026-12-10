#include <string>
#include <utility>
#include <optional>

#if defined(_WIN32)
#include <windows.h>
#endif

#include <wcore/version.hpp>
#include <wcore/log.hpp>

#include <wwin/version.hpp>
#include <wwin/time.hpp>
#include <wwin/context.hpp>
#include <wwin/monitor.hpp>
#include <wwin/window.hpp>

// ------------------------------------------------------------
// Configuration
// ------------------------------------------------------------

static constexpr wwin::Size WindowSize{ 1280, 720 };
static constexpr char WindowTitle[]{ "wwin example" };
static constexpr f64 TargetFrameTime{ 1.0 / 60.0 };

// ------------------------------------------------------------
// Application
// ------------------------------------------------------------

struct TimerResolution
{
#if defined(_WIN32)
	TimerResolution() noexcept
	{
		timeBeginPeriod(1);
	}

	~TimerResolution() noexcept
	{
		timeEndPeriod(1);
	}
#endif
};

int main()
{
	[[maybe_unused]] const TimerResolution timerResolution;

	if (!wcore::log::init())
	{
		WCORE_ERROR("failed to initialize wcore logger");
		return 1;
	}

	WCORE_INFO("wwin example initialized!");
	WCORE_INFO("wcore version: {}", wcore::version_str());
	WCORE_INFO("wwin version: {}", wwin::version_str());

	if (!wwin::initialize())
	{
		WCORE_ERROR("failed to initialize wwin");
		wcore::log::shutdown();
		return 1;
	}

	// Window lifetime scope
	{
		wwin::WindowConfig config;
		config.size = WindowSize;
		config.title = WindowTitle;
		config.clientApi = wwin::ClientApi::None;

		wwin::Point windowedPosition{ 100, 100 };
		wwin::Size windowedSize{ WindowSize };

		auto window = wwin::Window::try_create(config);
		if (!window)
		{
			WCORE_ERROR("failed to create the example window");
			wwin::shutdown();
			wcore::log::shutdown();
			return 1;
		}

		// ------------------------------------------------------------
		// Events
		// ------------------------------------------------------------

		wwin::WindowEvents events;

		events.close = [](wwin::Window&)
			{
				WCORE_INFO("window close requested");
			};

		events.resize = [](wwin::Window&, wwin::Size size)
			{
				if (size.width == 0 || size.height == 0)
					return;
				WCORE_INFO("window resized to {}x{}",
					size.width, size.height);
			};

		events.framebufferResize = [](wwin::Window&, wwin::Size size)
			{
				if (size.width == 0 || size.height == 0)
					return;
				WCORE_INFO("framebuffer resized to {}x{}",
					size.width, size.height);
			};

		events.key = [&windowedPosition, &windowedSize](
			wwin::Window& target, wwin::Key key, i32,
			wwin::Action action, wwin::Modifier)
			{
				if (action != wwin::Action::Press)
					return;

				if (key == wwin::Key::Escape)
				{
					target.set_should_close();
					return;
				}

				if (key == wwin::Key::F11)
				{
					if (target.is_fullscreen())
					{
						target.set_windowed(windowedPosition, windowedSize);
						WCORE_INFO("left fullscreen (F11)");
						return;
					}

					const auto monitor = wwin::Monitor::monitor_for(target);
					if (!monitor)
					{
						WCORE_WARN("cannot enter fullscreen: no monitor found");
						return;
					}

					windowedPosition = target.position();
					windowedSize = target.size();
					target.set_fullscreen(*monitor);
					WCORE_INFO("entered fullscreen on {} (F11)", monitor->name());
				}
			};

		window->set_events(std::move(events));

		WCORE_INFO("window created: {}x{}",
			WindowSize.width, WindowSize.height);

		// ------------------------------------------------------------
		// Loop
		// ------------------------------------------------------------

		f64 lastTime{ wwin::time() };
		u32 frames{ 0 };

		while (!window->should_close())
		{
			const f64 frameStart{ wwin::time() };

			wwin::poll_events();

			++frames;
			const f64 now{ wwin::time() };
			if (now - lastTime >= 1.0)
			{
				const f64 elapsed{ now - lastTime };
				const u32 fps{ static_cast<u32>(frames / elapsed + 0.5) };

				window->set_title(WindowTitle + std::string{ " - " } +
					std::to_string(fps) + " fps");

				frames = 0;
				lastTime = now;
			}

			const f64 target{ frameStart + TargetFrameTime };
			const f64 remaining{ target - wwin::time() };
			if (remaining > 0.0)
				wwin::wait_events(remaining);

			while (wwin::time() < target)
				wwin::poll_events();
		}

		WCORE_INFO("window closed");
	} // Window lifetime scope

	// ------------------------------------------------------------
	// Shutdown
	// ------------------------------------------------------------

	wwin::shutdown();
	WCORE_INFO("wwin example shut down");
	wcore::log::shutdown();
}
