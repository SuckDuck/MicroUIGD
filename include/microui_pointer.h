#pragma once

#include <godot_cpp/classes/node3d.hpp>
#include "microui_pointer_internal.h"

namespace godot {

    class MicroUIPointer : public Node3D {
        GDCLASS(MicroUIPointer, Node3D)
        
        private:
        protected:
            static void _bind_methods();
        
        public:
            MicroUIPointer_internal *microuiPointer;

            MicroUIPointer();
            ~MicroUIPointer();

            void set_click_state(bool state);
            void set_color(const Color &p_color);
            Color get_color();
            void set_len(float len);
            float get_len();
            bool get_is_on_menu();
    };
}