#pragma once

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/variant/vector2i.hpp>
#include "microui_keyboard_internal.h"

namespace godot {

    class MicroUIKeyboard : public Node3D {
        GDCLASS(MicroUIKeyboard, Node3D)
    
        private:
        protected:
            static void _bind_methods();
        
        public:
            MicroUIKeyboard_internal *keyboard;
            MicroUIKeyboard();
            ~MicroUIKeyboard();
            void set_font(const Ref<Font> &p_font);
            Ref<Font> get_font();
            void set_text_size(const int size);
            int get_text_size();
            void set_keyboard_size(const Vector2i size);
            Vector2i get_keyboard_size();
            void set_pixel_size(float p_value);
            float get_pixel_size();
    };

}