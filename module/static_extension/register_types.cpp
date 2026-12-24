// Starts the extension, linked into this engine, as the GDExtension it is: the same code a library would hold
#include "register_types.h"

#include "core/extension/gdextension_manager.h"

extern "C" GDExtensionBool extension_init(GDExtensionInterfaceGetProcAddress get_proc_address, GDExtensionClassLibraryPtr library, GDExtensionInitialization *initialization);

// At the servers level: the GDExtension interface is ready by then, and the extension is told of every level from here on
void initialize_static_extension_module(ModuleInitializationLevel level) {
	if (level == MODULE_INITIALIZATION_LEVEL_SERVERS) {
		static const GDExtensionInitializationFunction init = extension_init;
		GDExtensionManager::get_singleton()->load_extension_from_function("libgodot://extension", &init); // the engine's name for one linked in
	}
}

void uninitialize_static_extension_module(ModuleInitializationLevel) {}
