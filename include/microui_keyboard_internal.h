#pragma once

#include "godot_cpp/variant/vector2i.hpp"
#include "microui_internal.h"

namespace godot {

    class MicroUIKeyboard_internal : public MicroUI_internal {
        GDCLASS(MicroUIKeyboard_internal, MicroUI_internal)

        private:
        protected:
            static void _bind_methods();

        public:
            MicroUIKeyboard_internal();
            ~MicroUIKeyboard_internal();
            void set_mouse_pos(Vector2i p) override;
            void _ready() override;
            void _process(double delta) override;
    };

}