#pragma once

#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/sprite3d.hpp>
#include <godot_cpp/classes/static_body3d.hpp>
#include <godot_cpp/classes/sub_viewport.hpp>
#include <godot_cpp/classes/text_line.hpp>
#include "godot_cpp/variant/vector2i.hpp"
#include "microui_core.h"

namespace godot {

    class MicroUI_internal : public Sprite3D {
        GDCLASS(MicroUI_internal, Sprite3D)
        
        private:
        protected:
            static void _bind_methods();

        public:
            // variables
            SubViewport *main_subviewport;
            SubViewport *sub_subviewport;
            Control *main_canvas;
            Control *sub_canvas;
            TypedArray<Rect2i> all_rects;
            
            StaticBody3D *colliderContainer;
            CollisionShape3D *collider;
            mu_Context ctx;

            Ref<Font> font;
            int textSize = 16;
            Ref<Texture2D> iconsTex;
            int iconsQ;

            Ref<TextLine> textLine;
            Ref<BoxShape3D> colliderShape;

            Vector2i subviewportSize = Vector2i(2000,2000);
            float pixelSize_ = 0.01;
            Vector2i mousePosition;
            bool click[2];
            String inputText = "";

            bool is_point_in_rect(Vector2i);

            // methods
            MicroUI_internal();
            ~MicroUI_internal();

            void update_size();
            void _ready() override;
            void _process(double delta) override;

            virtual void set_mouse_pos(Vector2i p);
            void set_click_state(bool state);
    };

}