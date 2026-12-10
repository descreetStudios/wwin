add_executable(wwin_example
	"src/main.cpp"
)

target_link_libraries(wwin_example PRIVATE
	wwin::wwin
)

if(WIN32)
	target_link_libraries(wwin_example PRIVATE winmm)
endif()

target_compile_options(wwin_example PRIVATE
	$<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
	$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)
