#pragma once

#include <godot_cpp/classes/immediate_mesh.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/physics_ray_query_parameters3d.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include "microui_internal.h"

namespace godot {
    class MicroUIPointer_internal : public Node3D {
        GDCLASS(MicroUIPointer_internal, Node3D)
                
        private:
        protected:
            static void _bind_methods();

        public:
            // variables
            Ref<PhysicsRayQueryParameters3D> rayParams;
            Ref<ImmediateMesh> mesh;
            MeshInstance3D *mesh_instance;
            Ref<StandardMaterial3D> material;
            static MicroUI_internal *last_interaction;
            float rayLen = 5;
            Color rayColor;
            bool is_on_menu;
            bool click_state;
            
            
            // methods
            MicroUIPointer_internal();
            ~MicroUIPointer_internal();
            
            void _ready() override;
            void _process(double delta) override;
    };
}