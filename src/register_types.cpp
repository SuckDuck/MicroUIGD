#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>
#include "register_types.hpp"
#include "microui.h"
#include "microui_keyboard.h"
#include "microui_keyboard_internal.h"
#include "microui_pointer.h"
#include "microui_internal.h"
#include "microui_pointer_internal.h"

using namespace godot;

void initialize_example_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE)
        return;
	
    ClassDB::register_class<MicroUI>();
    ClassDB::register_class<MicroUIPointer>();
    ClassDB::register_class<MicroUIKeyboard>();

    ClassDB::register_internal_class<MicroUI_internal>();
    ClassDB::register_internal_class<MicroUIPointer_internal>();
    ClassDB::register_internal_class<MicroUIKeyboard_internal>();

}

void uninitialize_example_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE)
		return;
	
}

extern "C" {
    // Initialization.
    GDExtensionBool GDE_EXPORT microuigd_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
        godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

        init_obj.register_initializer(initialize_example_module);
        init_obj.register_terminator(uninitialize_example_module);
        init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

        return init_obj.init();
    }
}