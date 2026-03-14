#include <godot_cpp/classes/font.hpp>
#include "microui_keyboard.h"

using namespace godot;

void MicroUIKeyboard::_bind_methods(){
    
    // @export font
	ClassDB::bind_method(D_METHOD("set_font", "p_font"), &MicroUIKeyboard::set_font);
    ClassDB::bind_method(D_METHOD("get_font"), &MicroUIKeyboard::get_font);
    ADD_PROPERTY(
		PropertyInfo(
			Variant::OBJECT, 
			"font", 
			PROPERTY_HINT_RESOURCE_TYPE, 
			"Font" ),
        "set_font",
		"get_font"
	);

    
    // @export text_size
	ClassDB::bind_method(D_METHOD("set_text_size", "size"), &MicroUIKeyboard::set_text_size);
    ClassDB::bind_method(D_METHOD("get_text_size"), &MicroUIKeyboard::get_text_size);
	ADD_PROPERTY(
		PropertyInfo(
			Variant::INT,
			"text_size",
			PROPERTY_HINT_RANGE,
			"1,100,1"
		),
		"set_text_size",
		"get_text_size"
	);

    
    // @export keyboard_size
    ClassDB::bind_method(D_METHOD("set_keyboard_size", "size"), &MicroUIKeyboard::set_keyboard_size);
    ClassDB::bind_method(D_METHOD("get_keyboard_size"), &MicroUIKeyboard::get_keyboard_size);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::VECTOR2I,
            "keyboard_size"
        ),
        "set_keyboard_size",
        "get_keyboard_size"
    );

	// @export pixelSize_
	ClassDB::bind_method(D_METHOD("set_pixel_size", "p_value"), &MicroUIKeyboard::set_pixel_size);
	ClassDB::bind_method(D_METHOD("get_pixel_size"), &MicroUIKeyboard::get_pixel_size);	
	ADD_PROPERTY(
		PropertyInfo(
			Variant::FLOAT,
			"pixel_size"
		),
		"set_pixel_size",
		"get_pixel_size"
	);

}

MicroUIKeyboard::MicroUIKeyboard(){
    this->keyboard = memnew(MicroUIKeyboard_internal);
	this->add_child(this->keyboard);
}

MicroUIKeyboard::~MicroUIKeyboard(){
}

void MicroUIKeyboard::set_font(const Ref<Font> &p_font){
	this->keyboard->font = p_font;
}

Ref<Font> MicroUIKeyboard::get_font(){
	return this->keyboard->font;
}

void MicroUIKeyboard::set_text_size(const int size){
	this->keyboard->textSize = size;
}

int MicroUIKeyboard::get_text_size(){
	return this->keyboard->textSize;
}

void MicroUIKeyboard::set_keyboard_size(const Vector2i size){
    this->keyboard->subviewportSize = size;
}

Vector2i MicroUIKeyboard::get_keyboard_size(){
    return this->keyboard->subviewportSize;
}

void MicroUIKeyboard::set_pixel_size(float p_value){
	this->keyboard->pixelSize_ = p_value;
}

float MicroUIKeyboard::get_pixel_size(){
	return this->keyboard->pixelSize_;
}
