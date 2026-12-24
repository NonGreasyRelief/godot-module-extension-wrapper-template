# Your C++ in extension/src, built as a GDExtension on godot-cpp, then linked into the Godot editor or an export template.
# CMake builds the extension and godot-cpp as static libraries; SCons builds the engine with module/static_extension,
# which links them in and starts the extension. Presets (CMakePresets.json): debug, release, web-debug, web-release
cmake_minimum_required(VERSION 3.25)
project(godot_static_extension LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
find_program(SCONS scons REQUIRED)

add_subdirectory(godot-cpp)
file(GLOB_RECURSE sources CONFIGURE_DEPENDS extension/src/*.cpp)
add_library(extension STATIC ${sources})
target_link_libraries(extension PRIVATE godot-cpp)

if(EMSCRIPTEN)
	set(platform web)
	foreach(property COMPILE_OPTIONS INTERFACE_COMPILE_OPTIONS) # linked into the engine, so not a side module beside it
		get_target_property(options godot-cpp ${property})
		list(REMOVE_ITEM options -sSIDE_MODULE=1)
		set_target_properties(godot-cpp PROPERTIES ${property} "${options}")
	endforeach()
elseif(WIN32)
	set(platform windows)
	set(drivers d3d12=no accesskit=no) # each needs an SDK, from godot/misc/scripts/install_*.py: take it out once you have it
else()
	set(platform linuxbsd)
endif()

# The engine, by SCons, with the same compiler: emcc from beside em++, or MinGW if that's what CMake found
set(scons ${SCONS} platform=${platform} target=${GODOTCPP_TARGET} custom_modules=${CMAKE_SOURCE_DIR}/module compiledb=yes ${drivers}
	extension_libraries=$<TARGET_FILE:extension>,$<TARGET_FILE:godot-cpp>)
if(EMSCRIPTEN)
	cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH emscripten)
	list(PREPEND scons ${CMAKE_COMMAND} -E env --modify PATH=path_list_prepend:${emscripten})
endif()
if(MINGW)
	list(APPEND scons use_mingw=yes)
endif()
if(CMAKE_BUILD_TYPE STREQUAL Debug)
	list(APPEND scons debug_symbols=yes)
endif()
add_custom_target(engine ALL
	COMMAND ${scons}
	# one compile_commands.json for both halves, where clangd looks first
	COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/cmake/merge_compile_commands.py ${CMAKE_SOURCE_DIR}/compile_commands.json
		${CMAKE_BINARY_DIR}/compile_commands.json ${CMAKE_SOURCE_DIR}/godot/compile_commands.json
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/godot
	USES_TERMINAL VERBATIM)
add_dependencies(engine extension godot-cpp)
file(MAKE_DIRECTORY ${CMAKE_SOURCE_DIR}/build/export/${platform}) # where project/export_presets.cfg exports to

# The editor, opened on project/
if(GODOTCPP_TARGET STREQUAL editor)
	string(TOLOWER ${CMAKE_SYSTEM_PROCESSOR} arch) # as Godot names it
	string(REGEX REPLACE "^amd64$" "x86_64" arch ${arch})
	string(REGEX REPLACE "^aarch64$" "arm64" arch ${arch})
	add_custom_target(run
		COMMAND ${CMAKE_SOURCE_DIR}/godot/bin/godot.${platform}.editor.${arch}${CMAKE_EXECUTABLE_SUFFIX} --path ${CMAKE_SOURCE_DIR}/project -e
		USES_TERMINAL VERBATIM)
endif()
