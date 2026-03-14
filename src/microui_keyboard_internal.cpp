#include <stdio.h>
#include "microui_keyboard_internal.h"
#include "godot_cpp/variant/vector2i.hpp"
#include "microui_core.h"
#include "microui_internal.h"
#include "microui_pointer_internal.h"

using namespace godot;

void MicroUIKeyboard_internal::_bind_methods(){}

MicroUIKeyboard_internal::MicroUIKeyboard_internal(){
    this->subviewportSize = Vector2i(500,200);
}
MicroUIKeyboard_internal::~MicroUIKeyboard_internal(){}

void MicroUIKeyboard_internal::_ready(){
    MicroUI_internal::_ready();
}

void send_key(String key){
    if (MicroUIPointer_internal::last_interaction != nullptr)
        MicroUIPointer_internal::last_interaction->inputText = key;
}

void MicroUIKeyboard_internal::_process(double delta){
    MicroUI_internal::_process(delta);
    mu_Context *ctx_ = &(this->ctx);
    
    mu_begin(ctx_);
    if (::mu_begin_window_ex(ctx_, "keyboard", (mu_Rect){0,0,500,200}, ::MU_OPT_NOCLOSE | MU_OPT_NOTITLE)){
        mu_Container *container = ::mu_get_current_container(ctx_);
        
        mu_Rect *rect = &container->rect;
        rect->w = this->subviewportSize.x;
        rect->h = this->subviewportSize.y;
        int sw = rect->w / 11;
        int swfr = rect->w / 13; //sw first row
        int sh = (rect->h-26) / 5;

        // number rows
        ::mu_layout_row(ctx_, 11, (const int[]){swfr,swfr,swfr,swfr,swfr,swfr,swfr,swfr,swfr,swfr,-1}, sh);
        if (mu_button_ex(ctx_, "1", 0, MU_OPT_ALIGNCENTER)) send_key("1");
        if (mu_button_ex(ctx_, "2", 0, MU_OPT_ALIGNCENTER)) send_key("2");
        if (mu_button_ex(ctx_, "3", 0, MU_OPT_ALIGNCENTER)) send_key("3");
        if (mu_button_ex(ctx_, "4", 0, MU_OPT_ALIGNCENTER)) send_key("4");
        if (mu_button_ex(ctx_, "5", 0, MU_OPT_ALIGNCENTER)) send_key("5");
        if (mu_button_ex(ctx_, "6", 0, MU_OPT_ALIGNCENTER)) send_key("6");
        if (mu_button_ex(ctx_, "7", 0, MU_OPT_ALIGNCENTER)) send_key("7");
        if (mu_button_ex(ctx_, "8", 0, MU_OPT_ALIGNCENTER)) send_key("8");
        if (mu_button_ex(ctx_, "9", 0, MU_OPT_ALIGNCENTER)) send_key("9");
        if (mu_button_ex(ctx_, "0", 0, MU_OPT_ALIGNCENTER)) send_key("0");
        if (mu_button_ex(ctx_, "<-", 0, MU_OPT_ALIGNCENTER)) send_key("\b");

        // "qwertyuiop" row
        ::mu_layout_row(ctx_, 10, (const int[]){sw,sw,sw,sw,sw,sw,sw,sw,sw,-1}, sh);
        if (mu_button_ex(ctx_, "q", 0, MU_OPT_ALIGNCENTER)) send_key("q");
        if (mu_button_ex(ctx_, "w", 0, MU_OPT_ALIGNCENTER)) send_key("w");
        if (mu_button_ex(ctx_, "e", 0, MU_OPT_ALIGNCENTER)) send_key("e");
        if (mu_button_ex(ctx_, "r", 0, MU_OPT_ALIGNCENTER)) send_key("r");
        if (mu_button_ex(ctx_, "t", 0, MU_OPT_ALIGNCENTER)) send_key("t");
        if (mu_button_ex(ctx_, "y", 0, MU_OPT_ALIGNCENTER)) send_key("y");
        if (mu_button_ex(ctx_, "u", 0, MU_OPT_ALIGNCENTER)) send_key("u");
        if (mu_button_ex(ctx_, "i", 0, MU_OPT_ALIGNCENTER)) send_key("i");
        if (mu_button_ex(ctx_, "o", 0, MU_OPT_ALIGNCENTER)) send_key("o");
        if (mu_button_ex(ctx_, "p", 0, MU_OPT_ALIGNCENTER)) send_key("p");

        // "asdfghjkl" row
        ::mu_layout_row(ctx_, 10, (const int[]){sw/2,sw,sw,sw,sw,sw,sw,sw,sw,sw}, sh);
        mu_draw_rect(ctx_, mu_layout_next(ctx_), ctx_->style->colors[MU_COLOR_WINDOWBG]);
        if (mu_button_ex(ctx_, "a", 0, MU_OPT_ALIGNCENTER)) send_key("a");
        if (mu_button_ex(ctx_, "s", 0, MU_OPT_ALIGNCENTER)) send_key("s");
        if (mu_button_ex(ctx_, "d", 0, MU_OPT_ALIGNCENTER)) send_key("d");
        if (mu_button_ex(ctx_, "f", 0, MU_OPT_ALIGNCENTER)) send_key("f");
        if (mu_button_ex(ctx_, "g", 0, MU_OPT_ALIGNCENTER)) send_key("g");
        if (mu_button_ex(ctx_, "h", 0, MU_OPT_ALIGNCENTER)) send_key("h");
        if (mu_button_ex(ctx_, "j", 0, MU_OPT_ALIGNCENTER)) send_key("j");
        if (mu_button_ex(ctx_, "k", 0, MU_OPT_ALIGNCENTER)) send_key("k");
        if (mu_button_ex(ctx_, "l", 0, MU_OPT_ALIGNCENTER)) send_key("l");

        // "zxcvbnm." row
        ::mu_layout_row(ctx_, 9, (const int[]){sw,sw,sw,sw,sw,sw,sw,sw,sw}, sh);
        mu_draw_rect(ctx_, mu_layout_next(ctx_), ctx_->style->colors[MU_COLOR_WINDOWBG]);
        if (mu_button_ex(ctx_, "z", 0, MU_OPT_ALIGNCENTER)) send_key("z");
        if (mu_button_ex(ctx_, "x", 0, MU_OPT_ALIGNCENTER)) send_key("x");
        if (mu_button_ex(ctx_, "c", 0, MU_OPT_ALIGNCENTER)) send_key("c");
        if (mu_button_ex(ctx_, "v", 0, MU_OPT_ALIGNCENTER)) send_key("v");
        if (mu_button_ex(ctx_, "b", 0, MU_OPT_ALIGNCENTER)) send_key("b");
        if (mu_button_ex(ctx_, "n", 0, MU_OPT_ALIGNCENTER)) send_key("n");
        if (mu_button_ex(ctx_, "m", 0, MU_OPT_ALIGNCENTER)) send_key("m");
        if (mu_button_ex(ctx_, ".", 0, MU_OPT_ALIGNCENTER)) send_key(".");

        // space bar row
        ::mu_layout_row(ctx_, 2, (const int[]){sw*2, sw*6}, sh);
        mu_draw_rect(ctx_, mu_layout_next(ctx_), ctx_->style->colors[MU_COLOR_WINDOWBG]);
        if (mu_button_ex(ctx_, "Space", 0, MU_OPT_ALIGNCENTER)) send_key(" ");
        ::mu_end_window(ctx_);
    }
    mu_end(ctx_);
}

void MicroUIKeyboard_internal::set_mouse_pos(Vector2i p){
    MicroUI_internal::set_mouse_pos(p);
}