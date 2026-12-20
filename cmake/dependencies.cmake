include(FetchContent)

# wcore
if(NOT TARGET wcore::wcore)
	FetchContent_Declare(wcore
		GIT_REPOSITORY https://github.com/descreetStudios/wcore.git
		GIT_TAG v1.0.4
		GIT_SHALLOW TRUE)

	FetchContent_MakeAvailable(wcore)
endif()

# glfw
if(NOT TARGET glfw)
	set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
	set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
	set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
	set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
	# Wayland is opt-in: it requires wayland-scanner and the Wayland
	# development packages, so the X11 backend is the default on Linux.
	set(GLFW_BUILD_WAYLAND ${WWIN_BUILD_WAYLAND} CACHE BOOL "" FORCE)

	FetchContent_Declare(glfw
		GIT_REPOSITORY https://github.com/glfw/glfw.git
		GIT_TAG 3.5.1
		GIT_SHALLOW TRUE)

	FetchContent_MakeAvailable(glfw)
endif()
