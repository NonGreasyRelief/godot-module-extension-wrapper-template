#pragma once
// The engine includes this to start the module. Both functions are in register_types.cpp
#include "modules/register_module_types.h"

void initialize_static_extension_module(ModuleInitializationLevel level);
void uninitialize_static_extension_module(ModuleInitializationLevel level);
