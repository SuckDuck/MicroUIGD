#include <godot_cpp/classes/physics_direct_space_state3d.hpp>
#include <godot_cpp/classes/world3d.hpp>
#include "microui_pointer_internal.h"
#include "microui_internal.h"
#include "microui_keyboard_internal.h"

using namespace godot;

MicroUI_internal *MicroUIPointer_internal::last_interaction = nullptr;

void MicroUIPointer_internal::_bind_methods(){}

MicroUIPointer_internal::MicroUIPointer_internal(){
	this->mesh_instance = nullptr;
}

MicroUIPointer_internal::~MicroUIPointer_internal(){}

void MicroUIPointer_internal::_ready(){
	if (this->mesh == nullptr){
		this->mesh.instantiate();
	}
	
	if (!this->mesh_instance){
		this->mesh_instance = memnew(MeshInstance3D);
		this->mesh_instance->set_mesh(this->mesh);
		this->add_child(this->mesh_instance);
	}
	
	if (this->rayParams == nullptr){
		this->rayParams.instantiate();
	}
	
	if (this->material == nullptr){
		this->material.instantiate();
		material->set_shading_mode(StandardMaterial3D::SHADING_MODE_UNSHADED);
		material->set_flag(StandardMaterial3D::FLAG_DISABLE_DEPTH_TEST, false);
	}
	
	this->click_state = false;
}

void MicroUIPointer_internal::_process(double delta){
	PhysicsDirectSpaceState3D *space_state = get_world_3d()->get_direct_space_state();

	Vector3 origin = get_global_transform().origin;
	Vector3 target = to_global(to_local(origin) + Vector3(0, 0, this->rayLen*-1));

	this->mesh->clear_surfaces();
	this->is_on_menu = false;

	this->rayParams->set_from(origin);
	this->rayParams->set_to(target);

	Array exclude_list;
	this->rayParams->set_exclude(exclude_list);

	while (true){
		Dictionary result = space_state->intersect_ray(this->rayParams);

		if (result.is_empty())
			break;

		Node *collider = Object::cast_to<Node>(result["collider"]);
		if (!collider)
			break;

		Node *parent = collider->get_parent();
		MicroUIKeyboard_internal *keyboard = Object::cast_to<MicroUIKeyboard_internal>(parent);
		MicroUI_internal *ui = Object::cast_to<MicroUI_internal>(parent);

		if (ui){

			// set virtual pointer position
			Vector3 hit3D = ui->to_local(result["position"]) / ui->get_pixel_size() * Vector3(1,-1,1);
			Vector2i hit2D = Vector2i(hit3D.x, hit3D.y) + ui->subviewportSize/2;

			if (ui->is_point_in_rect(hit2D)){
				if (keyboard == nullptr)
					MicroUIPointer_internal::last_interaction = ui;

				this->is_on_menu = true;

				ui->set_mouse_pos(hit2D);
				ui->set_click_state(this->click_state);

				// render ray preview
				this->material->set_albedo(this->rayColor);
				mesh->surface_begin(Mesh::PRIMITIVE_LINES, material);
				mesh->surface_add_vertex(to_local(origin));
				mesh->surface_add_vertex(to_local(result["position"]));
				mesh->surface_end();

				break;
			}
		}

		// ignore this collider and raycast again
		exclude_list.push_back(result["rid"]);
		this->rayParams->set_exclude(exclude_list);
	}
}