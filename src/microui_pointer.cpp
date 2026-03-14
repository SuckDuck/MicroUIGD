#include "microui_pointer.h"

using namespace godot;

void MicroUIPointer::_bind_methods(){
	ClassDB::bind_method(D_METHOD("set_color", "color"), &MicroUIPointer::set_color);
    ClassDB::bind_method(D_METHOD("get_color"), &MicroUIPointer::get_color);
    ADD_PROPERTY(
        PropertyInfo(
            Variant::COLOR,
            "color" ),
        "set_color",
        "get_color"
    );

    // @export ray_len
	ClassDB::bind_method(D_METHOD("set_len", "p_value"), &MicroUIPointer::set_len);
    ClassDB::bind_method(D_METHOD("get_len"), &MicroUIPointer::get_len);	
	ADD_PROPERTY(
		PropertyInfo(
			Variant::FLOAT,
			"len"
		),
		"set_len",
		"get_len"
	);
	
	ClassDB::bind_method(
        D_METHOD("set_click_state", "state"),
        &MicroUIPointer::set_click_state
    );

	ClassDB::bind_method(
		D_METHOD("get_is_on_menu"),
		&MicroUIPointer::get_is_on_menu
	);
}

MicroUIPointer::MicroUIPointer(){
	this->microuiPointer = memnew(MicroUIPointer_internal);
	this->add_child(this->microuiPointer);
}

MicroUIPointer::~MicroUIPointer(){}

void MicroUIPointer::set_click_state(bool state){
	if (!this->microuiPointer->is_on_menu) return;
	this->microuiPointer->click_state = state;
}

void MicroUIPointer::set_color(const Color &p_color){
	this->microuiPointer->rayColor = p_color;
}

Color MicroUIPointer::get_color(){
	return this->microuiPointer->rayColor;
}

void MicroUIPointer::set_len(float len){
    this->microuiPointer->rayLen = len;
}

float MicroUIPointer::get_len(){
    return this->microuiPointer->rayLen;
}

bool MicroUIPointer::get_is_on_menu(){
	return this->microuiPointer->is_on_menu;
}