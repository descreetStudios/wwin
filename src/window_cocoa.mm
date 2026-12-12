#include <wwin/window.hpp>

#include "glfw_native.hpp"

#import <QuartzCore/QuartzCore.h>

namespace wwin
{
	void* Window::layer() const noexcept
	{
		if (mHandle == nullptr)
			return nullptr;

		id view{ glfwGetCocoaView(
			static_cast<GLFWwindow*>(mHandle)) };
		if (view == nil)
			return nullptr;

		NSView* nsView{ (NSView*)view };
		if (nsView.layer != nil)
			return static_cast<void*>(nsView.layer);

		CAMetalLayer* layer{ [CAMetalLayer layer] };
		layer.contentsScale = nsView.window.backingScaleFactor;

		nsView.layer = layer;
		nsView.wantsLayer = YES;

		return static_cast<void*>(layer);
	}
} // namespace wwin
