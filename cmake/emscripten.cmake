# The web presets' toolchain: Emscripten's own, from $EMSDK or from the emsdk folder on PATH
if(DEFINED ENV{EMSDK})
	set(emsdk $ENV{EMSDK})
else()
	find_program(EMSDK_PROGRAM NAMES emsdk emsdk.bat REQUIRED)
	cmake_path(GET EMSDK_PROGRAM PARENT_PATH emsdk)
endif()
include(${emsdk}/upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake)
