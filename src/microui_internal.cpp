#include "godot_cpp/classes/control.hpp"
#include "godot_cpp/classes/font.hpp"
#include "godot_cpp/classes/rendering_server.hpp"
#include "godot_cpp/classes/viewport_texture.hpp"

#include "microui_internal.h"
#include "microui_core.h"
#include "utils.h"
#include <cstdio>

using namespace godot;

int text_width(void *instance_p, const char *str, int len){
	MicroUI_internal *_this = (MicroUI_internal*) instance_p;
	if (_this->font.is_null()) 
		return 0;

	const String s = String::utf8(str, len);
	Vector2 size = _this->font->get_string_size(s, (HorizontalAlignment)0, -1, _this->textSize);
	return (int) size.x;
}

int text_height(void *instance_p){
	MicroUI_internal *_this = (MicroUI_internal*) instance_p;
	return _this->textSize + 6;
}

void MicroUI_internal::_bind_methods(){}

MicroUI_internal::MicroUI_internal(){
	main_subviewport  = nullptr;
	sub_subviewport   = nullptr;
	main_canvas       = nullptr;
	sub_canvas        = nullptr;
	colliderContainer = nullptr;
	collider          = nullptr;
	
	// Micro ui init
	mu_init(&(this->ctx));
	ctx.style->font = (void*) this;
	this->ctx.text_width = text_width;
	this->ctx.text_height = text_height;
		
}

MicroUI_internal::~MicroUI_internal(){}

bool MicroUI_internal::is_point_in_rect(Vector2i point) {
    if (this->click[0] == true) return true;
	Vector2 p = point;

    for (int i = 0; i < this->all_rects.size(); i++) {
        Rect2 rect = this->all_rects[i];
        if (rect.has_point(p)) {
            return true;
        }
    }

    return false;
}

void MicroUI_internal::update_size(){
	if (this->subviewportSize == this->main_subviewport->get_size() && this->pixelSize_ == this->get_pixel_size()){
    	return;
	}

	this->set_pixel_size(this->pixelSize_);
    if (this->main_subviewport) this->main_subviewport->set_size(this->subviewportSize);
    if (this->sub_subviewport) this->sub_subviewport->set_size(this->subviewportSize);

    if (this->colliderShape.is_valid()) {
        Vector2 screen_space_size = this->subviewportSize;
        float pixel_size = 1.0f;
        if (this->is_inside_tree()) 
            pixel_size = this->get_pixel_size();
        
        screen_space_size.x *= pixel_size;
        screen_space_size.y *= pixel_size;
        this->colliderShape->set_size( Vector3(screen_space_size.x, screen_space_size.y, 0.01));
    }

    if (this->collider)
        this->collider->set_position(Vector3(0,0,0));
}

void MicroUI_internal::_ready(){
	// Create nodes and setup scene
	if (!this->sub_subviewport){
		this->sub_subviewport = memnew(SubViewport);
		this->sub_subviewport->set_update_mode(SubViewport::UPDATE_ALWAYS);
		this->add_child(this->sub_subviewport);
	}

	if (!this->main_subviewport){
		this->main_subviewport = memnew(SubViewport);
		this->add_child(this->main_subviewport);
	}

	if (!this->sub_canvas){
		this->sub_canvas = memnew(Control);
		this->sub_subviewport->add_child(this->sub_canvas);	
	}
	
	if (!this->main_canvas){
		this->main_canvas = memnew(Control);
		this->main_subviewport->set_update_mode(SubViewport::UPDATE_ALWAYS);
		this->main_subviewport->add_child(this->main_canvas);
	}

	if (!this->colliderContainer){
		this->colliderContainer = memnew(StaticBody3D);
		this->add_child(this->colliderContainer);
	}

	if (!this->collider){
		this->collider = memnew(CollisionShape3D);
		this->colliderContainer->add_child(this->collider);
	}
	
	// Create resources
	if (this->textLine == nullptr){
		this->textLine.instantiate();
		this->textLine->set_direction(TextServer::DIRECTION_AUTO);
		this->colliderShape.instantiate();
	}

	// setup resources
	this->main_subviewport->set_transparent_background(true);
	this->sub_subviewport->set_transparent_background(true);
	this->set_texture(main_subviewport->get_texture());
	this->set_centered(true);
	this->set_draw_flag(FLAG_TRANSPARENT, true);
	this->set_alpha_cut_mode(SpriteBase3D::ALPHA_CUT_DISCARD);
	this->collider->set_shape(this->colliderShape);
}

void MicroUI_internal::_process(double delta){
	this->update_size();
	mu_Context *_ctx = &(this->ctx);

	// UI Input
	mu_input_mousemove(_ctx, this->mousePosition.x, this->mousePosition.y);
	if (this->click[0] && !this->click[1]){
		mu_input_mousedown(_ctx, this->mousePosition.x,this->mousePosition.y,MU_MOUSE_LEFT);
		this->click[1] = true;
	}

	if (!this->click[0] && this->click[1]){
		mu_input_mouseup(_ctx, this->mousePosition.x,this->mousePosition.y,MU_MOUSE_LEFT);
		this->click[1] = false;
	}

	if (this->inputText != ""){
		if (this->inputText == "\b"){
			mu_input_keydown(_ctx, MU_KEY_BACKSPACE);
			mu_input_keyup(_ctx, MU_KEY_BACKSPACE);
		}
			
		else mu_input_text(_ctx, this->inputText.utf8().get_data());
		this->inputText = "";
	}
	
	//mu_input_scroll(&v->ctx, 0, GetMouseWheelMove()*SCROLL_SPEED*-1);

	// Draw UI
	RID main_ci = this->main_canvas->get_canvas_item();
	RID sub_ci = this->sub_canvas->get_canvas_item();
	RenderingServer *rs = RenderingServer::get_singleton();
	rs->canvas_item_clear(main_ci);
	rs->canvas_item_clear(sub_ci);

	mu_Command *cmd = NULL;
	Rect2i clip = Rect2i(0,0,0x1000000,0x1000000);
	Vector2i subcanvas_layout_offset;
	int max_x;
	this->all_rects.clear();
	while (mu_next_command(_ctx, &cmd)){
		
		if (cmd->type == MU_COMMAND_TEXT){
			if (this->font != nullptr && clip.size.x > 0 && clip.size.y > 0){ //render visible text only
				Vector2 text_s = this->font->get_string_size(cmd->text.str);
				Rect2i src = Rect2i(subcanvas_layout_offset,Vector2i(text_s.x, text_s.y));
				Vector2i dst = MuVector2Vector2i(cmd->text.pos);
				Rect2i dst_rect = Rect2i(dst, src.size);
				Rect2i visible = dst_rect.intersection(clip);
				
				// RENDER NON CLIPPED TEXT
				if (RectAlmosEqual(dst_rect, visible, 2)){
					this->textLine->clear();
					this->textLine->add_string(cmd->text.str, this->font, this->textSize);
					this->textLine->draw( main_ci, dst, MuColor2Color(cmd->text.color));
				}

				// RENDER CLIPPED TEXT
				else if (visible.size.x > 0 && visible.size.y > 0){
					Vector2i offset = visible.position - dst_rect.position;
					Rect2i src_visible;
					src_visible.position = src.position + offset;
					src_visible.size = visible.size;

					this->textLine->clear();
					this->textLine->add_string(cmd->text.str, this->font, this->textSize);
					this->textLine->draw( sub_ci, subcanvas_layout_offset, MuColor2Color(cmd->text.color));

					rs->canvas_item_add_texture_rect_region(
						main_ci,
						Rect2(visible.position, visible.size),
						this->sub_subviewport->get_texture()->get_rid(),
						Rect2(src_visible.position, src_visible.size),
						Color(1,1,1)						
					);
				
					// MOVE THE OFFSET
					if (text_s.x > max_x) max_x = text_s.x;
					subcanvas_layout_offset.y += text_s.y;
					if (subcanvas_layout_offset.y >= this->subviewportSize.y){
						subcanvas_layout_offset.y = 0;
						subcanvas_layout_offset.x += max_x;
						max_x = 0;
					}
				} 
			}
		}
		
		if (cmd->type == MU_COMMAND_RECT){
			Rect2i rect = MuRect2Rect2i(cmd->rect.rect);

			bool inside_existing = false;
			for (int i = 0; i < this->all_rects.size(); i++) {
				Rect2 existing = this->all_rects[i];
				if (existing.encloses(rect)) {
					inside_existing = true;
					break;
				}
			}

			if (!inside_existing) 
				this->all_rects.push_front(rect);
			
			rs->canvas_item_add_rect(
				main_ci, 
				rect, 
				MuColor2Color(cmd->rect.color)
			);
		}

		if (cmd->type == MU_COMMAND_ICON){
			if (this->iconsTex != nullptr && cmd->icon.id < this->iconsQ && clip.size.x > 0 && clip.size.y > 0){
				int iconsW = this->iconsTex->get_width() / this->iconsQ;
				Rect2i src = Rect2i(iconsW * (cmd->icon.id - 1), 0, iconsW, this->iconsTex->get_height());
				Rect2i dst_rect = MuRect2Rect2i(cmd->icon.rect);
				Rect2i visible = dst_rect.intersection(clip);

				// RENDER NON CLIPPED ICON
				if (RectAlmosEqual(dst_rect, visible, 2)){
					rs->canvas_item_add_texture_rect_region(
						main_ci,
						MuRect2Rect2i(cmd->icon.rect),
						this->iconsTex->get_rid(),
						src,
						Color(1,1,1,1)
					);
				}
				// RENDER CLIPPED ICON
				else if (visible.size.x > 0 && visible.size.y > 0){
					Vector2i offset = visible.position - dst_rect.position;

					// Calculates the scaling factor between the on-screen size and the original texture size
					float scale_x = (float)src.size.x / dst_rect.size.x;
					float scale_y = (float)src.size.y / dst_rect.size.y;

					Rect2i src_visible;
					src_visible.position = src.position + Vector2i(offset.x * scale_x, offset.y * scale_y);
					src_visible.size = Vector2i(visible.size.x * scale_x, visible.size.y * scale_y);

					rs->canvas_item_add_texture_rect_region(
						main_ci,
						Rect2(visible.position, visible.size),
						this->iconsTex->get_rid(),
						Rect2(src_visible.position, src_visible.size),
						Color(1,1,1)
					);
				}
			}
		}

		if (cmd->type == MU_COMMAND_CLIP){
			clip = MuRect2Rect2i(cmd->clip.rect);
		}

	}
}

void MicroUI_internal::set_mouse_pos(Vector2i p){
	this->mousePosition = p;
}

void MicroUI_internal::set_click_state(bool state){
	this->click[0] = state;
}