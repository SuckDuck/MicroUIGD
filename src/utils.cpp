#include <godot_cpp/variant/vector2.hpp>
#include "utils.h"

using namespace godot;

Vector2i MuVector2Vector2i(mu_Vec2 in){
    return Vector2i(in.x, in.y);
}

mu_Vec2 Vec2i2MuVec(Vector2i in){
	return (mu_Vec2){in.x, in.y};
}

Rect2i MuRect2Rect2i(mu_Rect in){
	return Rect2i(
		Vector2(in.x, in.y),
		Vector2(in.w, in.h)
	);
}

mu_Rect Rect2i2MuRect(Rect2i rect){
	return (mu_Rect){
		rect.position.x,
		rect.position.y,
		rect.size.width,
		rect.size.height
	};
}

Color MuColor2Color(mu_Color in){
	return Color(
		in.r / 255.0f,
		in.g / 255.0f,
		in.b / 255.0f,
		in.a / 255.0f
	);
}

mu_Color Color2MuColor(Color in){
	return (mu_Color){
		(uint8_t)(in.r * 255.0f),
		(uint8_t)(in.g * 255.0f),
		(uint8_t)(in.b * 255.0f),
		(uint8_t)(in.a * 255.0f)
	};
}

bool RectAlmosEqual(const Rect2i& a, const Rect2i& b, int tolerance) {
    return (
        abs(a.position.x - b.position.x) <= tolerance &&
        abs(a.position.y - b.position.y) <= tolerance &&
        abs(a.size.x - b.size.x) <= tolerance &&
        abs(a.size.y - b.size.y) <= tolerance
    );
}
