# Your extension, linked into the editor and export templates. CMake passes its static libraries as extension_libraries
def can_build(env, platform):
    return True


def configure(env):
    pass


def get_opts(platform):
    return [("extension_libraries", "The extension's static libraries, comma-separated: CMake passes them", "")]
