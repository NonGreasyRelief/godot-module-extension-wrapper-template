"""merge_compile_commands.py <out> <in>...: one compile_commands.json from CMake's and SCons', skipping any not made yet."""
import json, os, sys

entries = []
for path in sys.argv[2:]:
    if os.path.exists(path):
        with open(path, encoding="utf-8") as file:
            entries += json.load(file)
with open(sys.argv[1], "w", encoding="utf-8") as file:
    json.dump(entries, file, indent=1)
