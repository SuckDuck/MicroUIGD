#pragma once

#include <godot_cpp/variant/rect2i.hpp>
#include <godot_cpp/variant/color.hpp>
#include "microui_core.h"

using namespace godot;

Vector2i MuVector2Vector2i(mu_Vec2 in);
mu_Vec2 Vec2i2MuVec(Vector2i in);
Rect2i MuRect2Rect2i(mu_Rect in);
mu_Rect Rect2i2MuRect(Rect2i rect);
Color MuColor2Color(mu_Color in);
mu_Color Color2MuColor(Color in);
bool RectAlmosEqual(const Rect2i& a, const Rect2i& b, int tolerance);