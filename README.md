# Godot Module-Extension wrapper Template

Write C++ as a GDExtension and compile it straight into Godot: into the editor and into the export templates. No library sits beside the game and there is no `.gdextension` file. GDScript uses your classes as if they were the engine's own.

| Folder | What |
|---|---|
| `godot/` | Godot's source, a submodule, pinned to 4.8-stable |
| `godot-cpp/` | the C++ bindings, a submodule, pinned to 10.0.1-stable, which matches it |
| `extension/src/` | your C++: `Example`, and `register_types.cpp`, which registers your classes |
| `module/static_extension/` | a small engine module that links the extension in and starts it, as the engine would start one from a library |
| `project/` | a GDScript project whose `main.gd` extends `Example` |
| `cmake/` | the web toolchain, and the script that merges the compile commands |

## Getting started

### 1. Install the tools

- Git
- CMake 3.25 or later
- Ninja
- Python 3
- SCons: `pip install scons`
- A C++ compiler:
  - **Windows:** MinGW. Install [MSYS2](https://www.msys2.org), run `pacman -S mingw-w64-x86_64-toolchain` in its shell, and add `C:\msys64\mingw64\bin` to PATH.
  - **Linux:** GCC or Clang, plus the packages in [Godot's Linux build guide](https://docs.godotengine.org/en/latest/engine_details/development/compiling/compiling_for_linuxbsd.html).
- For web builds only: [emsdk](https://emscripten.org/docs/getting_started/downloads.html), on PATH or set in `EMSDK`

### 2. Clone it with its submodules

To start your own project, press **Use this template** on GitHub and clone the repo it makes, with your URL in place of this one.

```
git clone --recurse-submodules --shallow-submodules https://github.com/NonGreasyRelief/godot-module-extension-wrapper-template.git
cd godot-module-extension-wrapper-template
```

If you cloned without the submodules, `godot/` and `godot-cpp/` are empty. Fill them from the repo's root:

```
git submodule update --init --recursive --depth 1
```

### 3. Build the editor and open the sample

```
cmake --workflow --preset debug
cmake --build build/debug --target run
```

The first build compiles the whole engine, so it takes a while and several GB of disk. Press F5 in the editor: the output panel prints a greeting from C++.

Your own code goes in `extension/src/`. Register each new class in `register_types.cpp`, then run the first command again.

## How it builds

CMake builds `extension/src` and godot-cpp as static libraries. It then runs SCons on `godot/` with `custom_modules=module` and passes it those two libraries. Each build writes `compile_commands.json` at the root, covering your code, the module and the engine, where clangd finds it.

## Presets

| Preset | Builds | Then |
|---|---|---|
| `debug` | the editor, with your code in it and debug symbols | `cmake --build build/debug --target run` opens `project/` in it |
| `release` | the export template for this OS | export from the editor, with the Windows or Linux preset |
| `web-debug`, `web-release` | the web export templates | export with the Web preset |

```
cmake --workflow --preset debug
```

The binaries land in `godot/bin/`. `project/export_presets.cfg` points at them by relative path, and exports go to `build/export/<platform>/`. A Windows or Linux export is one file, with the game packed inside. The first build compiles the whole engine; after that, a change to your code rebuilds it and relinks the engine.

A web export with threads must be served cross-origin isolated: `godot/platform/web/serve.py` does that.

## Kate

`.kateproject` gives the build plugin `debug`, `release`, `web debug`, `web release` and `clean` targets. `clean` deletes `build/`, exports included, and the merged compile commands. It leaves the engine's objects in `godot/`, because rebuilding them takes the longest. To clear those too, run `scons -c` in `godot/`.

For the debugger it adds `attach (pid)` to Kate's `gdb` and `lldb-dap` profiles. Start the editor with the `debug` target's run command, pick a profile, and give it the editor's process id. On Windows, LLDB ends the process when it detaches, even from its own command line; gdb leaves it running.

## Moving to another Godot

Check out the new version in `godot/` and the godot-cpp commit that matches it in `godot-cpp/`. Then set `GODOTCPP_API_VERSION` in `CMakePresets.json` to that version.

## License

MIT, in `LICENSE`. Godot and godot-cpp keep their own licenses.
