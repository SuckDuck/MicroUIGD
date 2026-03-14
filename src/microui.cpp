#include "microui.h"
#include "utils.h"

using namespace godot;

void MicroUI::_bind_methods(){
	
	// options
	BIND_ENUM_CONSTANT(MU_OPT_ALIGNCENTER);
	BIND_ENUM_CONSTANT(MU_OPT_ALIGNRIGHT);
	BIND_ENUM_CONSTANT(MU_OPT_NOINTERACT);
	BIND_ENUM_CONSTANT(MU_OPT_NOFRAME);
	BIND_ENUM_CONSTANT(MU_OPT_NORESIZE);
	BIND_ENUM_CONSTANT(MU_OPT_NOSCROLL);
	BIND_ENUM_CONSTANT(MU_OPT_NOCLOSE);
	BIND_ENUM_CONSTANT(MU_OPT_NOTITLE);
	BIND_ENUM_CONSTANT(MU_OPT_HOLDFOCUS);
	BIND_ENUM_CONSTANT(MU_OPT_AUTOSIZE);
	BIND_ENUM_CONSTANT(MU_OPT_POPUP);
	BIND_ENUM_CONSTANT(MU_OPT_CLOSED);
	BIND_ENUM_CONSTANT(MU_OPT_EXPANDED);

	// colors_id
	BIND_ENUM_CONSTANT(MU_COLOR_TEXT);
	BIND_ENUM_CONSTANT(MU_COLOR_BORDER);
	BIND_ENUM_CONSTANT(MU_COLOR_WINDOWBG);
	BIND_ENUM_CONSTANT(MU_COLOR_TITLEBG);
	BIND_ENUM_CONSTANT(MU_COLOR_TITLETEXT);
	BIND_ENUM_CONSTANT(MU_COLOR_PANELBG);
	BIND_ENUM_CONSTANT(MU_COLOR_BUTTON);
	BIND_ENUM_CONSTANT(MU_COLOR_BUTTONHOVER);
	BIND_ENUM_CONSTANT(MU_COLOR_BUTTONFOCUS);
	BIND_ENUM_CONSTANT(MU_COLOR_BASE);
	BIND_ENUM_CONSTANT(MU_COLOR_BASEHOVER);
	BIND_ENUM_CONSTANT(MU_COLOR_BASEFOCUS);
	BIND_ENUM_CONSTANT(MU_COLOR_SCROLLBASE);
	BIND_ENUM_CONSTANT(MU_COLOR_SCROLLTHUMB);
	BIND_ENUM_CONSTANT(MU_COLOR_MAX);
	
	// @export font
	ClassDB::bind_method(D_METHOD("set_font", "p_font"), &MicroUI::set_font);
    ClassDB::bind_method(D_METHOD("get_font"), &MicroUI::get_font);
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
	ClassDB::bind_method(D_METHOD("set_text_size", "size"), &MicroUI::set_text_size);
    ClassDB::bind_method(D_METHOD("get_text_size"), &MicroUI::get_text_size);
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


	// @export icons
	ClassDB::bind_method(D_METHOD("set_icons_tex", "p_icons"), &MicroUI::set_icons_tex);
    ClassDB::bind_method(D_METHOD("get_icons_tex"), &MicroUI::get_icons_tex);
    ADD_PROPERTY(
		PropertyInfo(
			Variant::OBJECT, 
			"icons", 
			PROPERTY_HINT_RESOURCE_TYPE, 
			"Texture" ),
        "set_icons_tex",
		"get_icons_tex"
	);

	// @export iconsQ
	ClassDB::bind_method(D_METHOD("set_iconsQ", "p_value"), &MicroUI::set_iconsQ);
    ClassDB::bind_method(D_METHOD("get_iconsQ"), &MicroUI::get_iconsQ);
	ADD_PROPERTY(
		PropertyInfo(
			Variant::INT,
			"iconsQ",
			PROPERTY_HINT_RANGE,
			"1,100,1"
		),
		"set_iconsQ",
		"get_iconsQ"
	);

	// @export pixelSize_
	ClassDB::bind_method(D_METHOD("set_pixel_size", "p_value"), &MicroUI::set_pixel_size);
    ClassDB::bind_method(D_METHOD("get_pixel_size"), &MicroUI::get_pixel_size);	
	ADD_PROPERTY(
		PropertyInfo(
			Variant::FLOAT,
			"pixel_size"
		),
		"set_pixel_size",
		"get_pixel_size"
	);

	// public api
	ClassDB::bind_method(
		D_METHOD("mu_begin"),
		&MicroUI::mu_begin
	);

	ClassDB::bind_method(
		D_METHOD("mu_end"),
		&MicroUI::mu_end
	);

	ClassDB::bind_method(
		D_METHOD("mu_draw_rect", "rect", "color"),
		&MicroUI::mu_draw_rect
	);

	ClassDB::bind_method(
		D_METHOD("mu_draw_control_text", "s", "rect", "colorId", "opt"),
		&MicroUI::mu_draw_control_text,
		DEFVAL(MU_OPT_ALIGNCENTER)
	);

	ClassDB::bind_method(
		D_METHOD("mu_layout_row", "widths", "height"),
		&MicroUI::mu_layout_row
	);

	ClassDB::bind_method(
		D_METHOD("mu_layout_width", "width"),
		&MicroUI::mu_layout_width
	);

	ClassDB::bind_method(
		D_METHOD("mu_layout_height", "height"),
		&MicroUI::mu_layout_height
	);

	ClassDB::bind_method(
		D_METHOD("mu_layout_begin_column"),
		&MicroUI::mu_layout_begin_column
	);

	ClassDB::bind_method(
		D_METHOD("mu_layout_end_column"),
		&MicroUI::mu_layout_end_column
	);

	ClassDB::bind_method(
		D_METHOD("mu_layout_set_next", "rect", "relative"),
		&MicroUI::mu_layout_set_next
	);

	ClassDB::bind_method(
		D_METHOD("mu_layout_next"),
		&MicroUI::mu_layout_next
	);

	ClassDB::bind_method(
		D_METHOD("mu_get_current_container"),
		&MicroUI::mu_get_current_container
	);

	ClassDB::bind_method(
		D_METHOD("mu_set_container", "params"),
		&MicroUI::mu_set_container
	);
	
	ClassDB::bind_method(
		D_METHOD("mu_get_context"),
		&MicroUI::mu_get_context
	);

	ClassDB::bind_method(
		D_METHOD("mu_set_context", "params"),
		&MicroUI::mu_set_context
	);

	ClassDB::bind_method(
		D_METHOD("mu_set_focus", "id: int"),
		&MicroUI::mu_set_focus
	);

	ClassDB::bind_method(
		D_METHOD("mu_text", "text: String"),
		&MicroUI::mu_text
	);

	ClassDB::bind_method(
		D_METHOD("mu_label", "text: String"),
		&MicroUI::mu_label
	);
	
	ClassDB::bind_method(
		D_METHOD("mu_button", "label", "id", "icon", "opt"),
		&MicroUI::mu_button,
		DEFVAL(""),
		DEFVAL(0),
		DEFVAL(MU_OPT_ALIGNCENTER)
	);

	ClassDB::bind_method(
		D_METHOD("mu_checkbox", "label", "id", "state: bool"),
		&MicroUI::mu_checkbox
	);

	ClassDB::bind_method(
		D_METHOD("mu_textbox_raw", "s", "id", "r", "opt"),
		&MicroUI::mu_textbox_raw
	);

	ClassDB::bind_method(
		D_METHOD("mu_textbox", "id", "s: String", "opt"),
		&MicroUI::mu_textbox,
		DEFVAL(0)
	);

	ClassDB::bind_method(
		D_METHOD("mu_number", "id", "value: float", "step", "fmt", "opt"),
		&MicroUI::mu_number,
		DEFVAL(MU_SLIDER_FMT),
		DEFVAL(MU_OPT_ALIGNCENTER)
	);

	ClassDB::bind_method(
		D_METHOD("mu_slider", "id", "value: float", "low", "high", "step", "fmt", "opt"),
		&MicroUI::mu_slider,
		DEFVAL(0.0f),
		DEFVAL(MU_SLIDER_FMT),
		DEFVAL(MU_OPT_ALIGNCENTER)
	);

	ClassDB::bind_method(
		D_METHOD("mu_slider_int", "id", "value: int", "low", "high", "opt"),
		&MicroUI::mu_slider_int,
		DEFVAL(MU_OPT_ALIGNCENTER)
	);

	ClassDB::bind_method(
		D_METHOD("mu_header", "label", "id", "opt"),
		&MicroUI::mu_header,
		DEFVAL(""),
		DEFVAL(0)
	);

	ClassDB::bind_method(
		D_METHOD("mu_begin_treenode", "label", "id", "opt"),
		&MicroUI::mu_begin_treenode,
		DEFVAL(""),
		DEFVAL(0)
	);

	ClassDB::bind_method(
		D_METHOD("mu_end_treenode"),
		&MicroUI::mu_end_treenode
	);

	ClassDB::bind_method(
		D_METHOD("mu_begin_window", "title", "rect", "center", "id", "opt"),
		&MicroUI::mu_begin_window,
		DEFVAL(""),
		DEFVAL(0)
	);

	ClassDB::bind_method(
		D_METHOD("mu_end_window"),
		&MicroUI::mu_end_window
	);

	ClassDB::bind_method(
		D_METHOD("mu_open_popup", "name"),
		&MicroUI::mu_open_popup
	);

	ClassDB::bind_method(
		D_METHOD("mu_begin_popup", "name"),
		&MicroUI::mu_begin_popup
	);

	ClassDB::bind_method(
		D_METHOD("mu_end_popup"),
		&MicroUI::mu_end_popup
	);

	ClassDB::bind_method(
		D_METHOD("mu_begin_panel", "name", "opt"),
		&MicroUI::mu_begin_panel,
		DEFVAL(0)
	);

	ClassDB::bind_method(
		D_METHOD("mu_end_panel"),
		&MicroUI::mu_end_panel
	);

}

MicroUI::MicroUI(){
	this->microui = memnew(MicroUI_internal);
	this->add_child(this->microui);
}

MicroUI::~MicroUI(){}

void MicroUI::_enter_tree(){}

void MicroUI::_get_property_list(List<PropertyInfo> *r_props) const {
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_TEXT"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_BORDER"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_WINDOWBG"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_TITLEBG"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_TITLETEXT"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_PANELBG"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_BUTTON"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_BUTTONHOVER"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_BUTTONFOCUS"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_BASE"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_BASEHOVER"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_BASEFOCUS"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_SCROLLBASE"));
	r_props->push_back(PropertyInfo(Variant::COLOR, "MU_COLOR_SCROLLTHUMB"));
}

#define MU_COLOR_GETTER(prop_name, color_index) \
    if (p_property == StringName(#prop_name)) { \
        r_value = MuColor2Color(this->microui->ctx.style->colors[color_index]); \
        return true; \
    }

#define MU_COLOR_SETTER(prop_name, color_index) \
    if (p_property == StringName(#prop_name)) { \
        this->microui->ctx.style->colors[color_index] = Color2MuColor((Color)p_value); \
        return true; \
    }

bool MicroUI::_get(const StringName &p_property, Variant &r_value) const {
	MU_COLOR_GETTER(MU_COLOR_TEXT,        MU_COLOR_TEXT)
	MU_COLOR_GETTER(MU_COLOR_BORDER,      MU_COLOR_BORDER)
	MU_COLOR_GETTER(MU_COLOR_WINDOWBG,    MU_COLOR_WINDOWBG)
	MU_COLOR_GETTER(MU_COLOR_TITLEBG,     MU_COLOR_TITLEBG)
	MU_COLOR_GETTER(MU_COLOR_TITLETEXT,   MU_COLOR_TITLETEXT)
	MU_COLOR_GETTER(MU_COLOR_PANELBG,     MU_COLOR_PANELBG)
	MU_COLOR_GETTER(MU_COLOR_BUTTON,      MU_COLOR_BUTTON)
	MU_COLOR_GETTER(MU_COLOR_BUTTONHOVER, MU_COLOR_BUTTONHOVER)
	MU_COLOR_GETTER(MU_COLOR_BUTTONFOCUS, MU_COLOR_BUTTONFOCUS)
	MU_COLOR_GETTER(MU_COLOR_BASE,        MU_COLOR_BASE)
	MU_COLOR_GETTER(MU_COLOR_BASEHOVER,   MU_COLOR_BASEHOVER)
	MU_COLOR_GETTER(MU_COLOR_BASEFOCUS,   MU_COLOR_BASEFOCUS)
	MU_COLOR_GETTER(MU_COLOR_SCROLLBASE,  MU_COLOR_SCROLLBASE)
	MU_COLOR_GETTER(MU_COLOR_SCROLLTHUMB, MU_COLOR_SCROLLTHUMB)

	return false;
}

bool MicroUI::_set(const StringName &p_property, const Variant &p_value){
	MU_COLOR_SETTER(MU_COLOR_TEXT,        MU_COLOR_TEXT)
	MU_COLOR_SETTER(MU_COLOR_BORDER,      MU_COLOR_BORDER)
	MU_COLOR_SETTER(MU_COLOR_WINDOWBG,    MU_COLOR_WINDOWBG)
	MU_COLOR_SETTER(MU_COLOR_TITLEBG,     MU_COLOR_TITLEBG)
	MU_COLOR_SETTER(MU_COLOR_TITLETEXT,   MU_COLOR_TITLETEXT)
	MU_COLOR_SETTER(MU_COLOR_PANELBG,     MU_COLOR_PANELBG)
	MU_COLOR_SETTER(MU_COLOR_BUTTON,      MU_COLOR_BUTTON)
	MU_COLOR_SETTER(MU_COLOR_BUTTONHOVER, MU_COLOR_BUTTONHOVER)
	MU_COLOR_SETTER(MU_COLOR_BUTTONFOCUS, MU_COLOR_BUTTONFOCUS)
	MU_COLOR_SETTER(MU_COLOR_BASE,        MU_COLOR_BASE)
	MU_COLOR_SETTER(MU_COLOR_BASEHOVER,   MU_COLOR_BASEHOVER)
	MU_COLOR_SETTER(MU_COLOR_BASEFOCUS,   MU_COLOR_BASEFOCUS)
	MU_COLOR_SETTER(MU_COLOR_SCROLLBASE,  MU_COLOR_SCROLLBASE)
	MU_COLOR_SETTER(MU_COLOR_SCROLLTHUMB, MU_COLOR_SCROLLTHUMB)

	return false;
}

void MicroUI::set_font(const Ref<Font> &p_font){
	this->microui->font = p_font;
}

Ref<Font> MicroUI::get_font(){
	return this->microui->font;
}

void MicroUI::set_text_size(const int size){
	this->microui->textSize = size;
}

int MicroUI::get_text_size(){
	return this->microui->textSize;
}

void MicroUI::set_icons_tex(const Ref<Texture2D> &p_icons){
	this->microui->iconsTex = p_icons;
}

Ref<Texture2D> MicroUI::get_icons_tex(){
	return this->microui->iconsTex;
}

void MicroUI::set_iconsQ(int p_value){
    this->microui->iconsQ = p_value;
}

int MicroUI::get_iconsQ(){
    return this->microui->iconsQ;
}

void MicroUI::set_pixel_size(float p_value){
	this->microui->pixelSize_ = p_value;
}

float MicroUI::get_pixel_size(){
	return this->microui->pixelSize_;
}

/* <== Public API ==============================================> */
void MicroUI::mu_begin(){
	::mu_begin(&(this->microui->ctx));
}

void MicroUI::mu_end(){
	::mu_end(&(this->microui->ctx));
}

void MicroUI::mu_draw_rect(Rect2i rect, Color color){
	::mu_draw_rect(
		&(this->microui->ctx), 
		Rect2i2MuRect(rect), 
		Color2MuColor(color)
	);
}

void MicroUI::mu_draw_control_text(String s, Rect2i rect, int colorId, int opt){
	::mu_draw_control_text(
		&(this->microui->ctx),
		s.utf8().get_data(),
		Rect2i2MuRect(rect),
		colorId,
		opt
	);
}

void MicroUI::mu_layout_row(PackedInt32Array widths, int height){
	::mu_layout_row(
		&(this->microui->ctx), 
		widths.size(), 
		(int*)widths.ptr(), 
		height
	);
}

void MicroUI::mu_layout_width(int width){
	::mu_layout_width(
		&(this->microui->ctx), 
		width
	);
}

void MicroUI::mu_layout_height(int height){
	::mu_layout_height(
		&(this->microui->ctx), 
		height
	);
}

void MicroUI::mu_layout_begin_column(){
	::mu_layout_begin_column(&(this->microui->ctx));
}

void MicroUI::mu_layout_end_column(){
	::mu_layout_end_column(&(this->microui->ctx));
}

void MicroUI::mu_layout_set_next(Rect2i rect, bool relative){
	::mu_layout_set_next(
		&(this->microui->ctx), 
		Rect2i2MuRect(rect), 
		relative
	);
}

Rect2i MicroUI::mu_layout_next(){
	return MuRect2Rect2i(::mu_layout_next(&(this->microui->ctx)));
}

Dictionary MicroUI::mu_get_current_container(){
	mu_Container *rs = ::mu_get_current_container(&(this->microui->ctx));
	Dictionary out;
	out["rect"]         = MuRect2Rect2i(rs->rect);
	out["body"]         = MuRect2Rect2i(rs->body);
	out["content_size"] = MuVector2Vector2i(rs->content_size);
	out["scroll"]       = MuVector2Vector2i(rs->scroll);
	out["zindex"]       = rs->zindex;
	out["open"]         = (bool) rs->open;
	return out;
}

void MicroUI::mu_set_container(Dictionary params){
	mu_Container *container = ::mu_get_current_container(&(this->microui->ctx));
	
	if (params.has("rect") && params["rect"].get_type() == Variant::RECT2I)
		container->rect = Rect2i2MuRect((Rect2i) params["rect"]);

	if (params.has("body") && params["body"].get_type() == Variant::RECT2I)
		container->body = Rect2i2MuRect((Rect2i) params["body"]);

	if (params.has("content_size") && params["content_size"].get_type() == Variant::VECTOR2I)
		container->content_size = Vec2i2MuVec((Vector2i) params["content_size"]);

	if (params.has("scroll") && params["scroll"].get_type() == Variant::VECTOR2I)
		container->scroll = Vec2i2MuVec((Vector2i) params["scroll"]);

	if (params.has("zindex") && params["zindex"].get_type() == Variant::INT)
		container->zindex = (int) params["zindex"];

	if (params.has("open") && params["open"].get_type() == Variant::BOOL)
		container->open = (int) params["open"];
}

Dictionary MicroUI::mu_get_context(){
	Dictionary out;
	out["hover"]          = this->microui->ctx.hover;
	out["focus"]          = this->microui->ctx.focus;
	out["last_id"]        = this->microui->ctx.last_id;
	out["last_rect"]      = MuRect2Rect2i(this->microui->ctx.last_rect);
	out["last_zindex"]    = this->microui->ctx.last_zindex;
	out["updated_focus"]  = this->microui->ctx.updated_focus;
	out["frame"]          = this->microui->ctx.frame;
	out["mouse_pos"]      = MuVector2Vector2i(this->microui->ctx.mouse_pos);
	out["last_mouse_pos"] = MuVector2Vector2i(this->microui->ctx.last_mouse_pos);
	out["mouse_delta"]    = MuVector2Vector2i(this->microui->ctx.mouse_delta);
	out["scroll_delta"]   = MuVector2Vector2i(this->microui->ctx.scroll_delta);
	out["mouse_down"]     = (bool)this->microui->ctx.mouse_down;
	out["mouse_pressed"]  = (bool)this->microui->ctx.mouse_pressed;
	out["key_down"]       = this->microui->ctx.key_down;
	out["key_pressed"]    = this->microui->ctx.key_pressed;
	return out;
}

void MicroUI::mu_set_context(Dictionary params){
	if (params.has("hover") && params["hover"].get_type() == Variant::INT)
		this->microui->ctx.hover = (mu_Id) params["hover"];

	if (params.has("focus") && params["focus"].get_type() == Variant::INT)
		this->microui->ctx.focus = (mu_Id) params["focus"];

	if (params.has("last_id") && params["last_id"].get_type() == Variant::INT)
		this->microui->ctx.last_id = (mu_Id) params["last_id"];

	if (params.has("last_rect") && params["last_rect"].get_type() == Variant::RECT2I)
		this->microui->ctx.last_rect = Rect2i2MuRect((Rect2i)params["last_rect"]);
	
	if (params.has("last_zindex") && params["last_zindex"].get_type() == Variant::INT)
		this->microui->ctx.last_zindex = (int) params["last_zindex"];

	if (params.has("updated_focus") && params["updated_focus"].get_type() == Variant::INT)
		this->microui->ctx.updated_focus = (int) params["updated_focus"];

	if (params.has("frame") && params["frame"].get_type() == Variant::INT)
		this->microui->ctx.frame = (int) params["frame"];

	if (params.has("mouse_pos") && params["mouse_pos"].get_type() == Variant::VECTOR2I)
		this->microui->ctx.mouse_pos = Vec2i2MuVec((Vector2i)params["mouse_pos"]);

	if (params.has("last_mouse_pos") && params["last_mouse_pos"].get_type() == Variant::VECTOR2I)
		this->microui->ctx.last_mouse_pos = Vec2i2MuVec((Vector2i)params["last_mouse_pos"]);

	if (params.has("mouse_delta") && params["mouse_delta"].get_type() == Variant::VECTOR2I)
		this->microui->ctx.mouse_delta = Vec2i2MuVec((Vector2i)params["mouse_delta"]);

	if (params.has("scroll_delta") && params["scroll_delta"].get_type() == Variant::VECTOR2I)
		this->microui->ctx.scroll_delta = Vec2i2MuVec((Vector2i)params["scroll_delta"]);

	if (params.has("mouse_down") && params["mouse_down"].get_type() == Variant::BOOL)
		this->microui->ctx.mouse_down = (bool) params["mouse_down"];

	if (params.has("mouse_pressed") && params["mouse_pressed"].get_type() == Variant::BOOL)
		this->microui->ctx.mouse_pressed = (bool) params["mouse_pressed"];
	
	if (params.has("key_down") && params["key_down"].get_type() == Variant::INT)
		this->microui->ctx.key_down = (int) params["key_down"];

	if (params.has("key_pressed") && params["key_pressed"].get_type() == Variant::INT)
		this->microui->ctx.key_pressed = (int) params["key_pressed"];

}

void MicroUI::mu_set_focus(Variant id){
	if (id.get_type() != Variant::INT) return;
	::mu_set_focus(&(this->microui->ctx), (mu_Id)id);
}

void MicroUI::mu_text(Variant text){
	String s = "";
	if (text.get_type() == Variant::STRING){
		s = (String)text;
	}
	
	::mu_text(
		&(this->microui->ctx),
		s.utf8().get_data()
	);
}

void MicroUI::mu_label(Variant text){
	String s = "";
	if (text.get_type() == Variant::STRING){
		s = (String)text;
	}
	
	::mu_label(
		&(this->microui->ctx),
		s.utf8().get_data()
	);
}

bool MicroUI::mu_button(String label, String id, int icon, int opt){
	if (!id.is_empty()){
		CharString cs = id.utf8();
		::mu_push_id(&(this->microui->ctx), cs.get_data(), cs.length());
	}

	int rs = ::mu_button_ex(
		&(this->microui->ctx), 
		label.utf8().get_data(), 
		icon, 
		opt
	);

	if (!id.is_empty())
		::mu_pop_id(&(this->microui->ctx));
	
	return rs;
}

bool MicroUI::mu_checkbox(String label, String id, Variant state){
	if (state.get_type() != Variant::BOOL)
		state = false;
	
	static int tmp;
	tmp = (bool)state;

	CharString cs = id.utf8();
	::mu_push_id(&(this->microui->ctx), cs.get_data(), cs.length());
	
	int rs = ::mu_checkbox(
		&(this->microui->ctx), 
		label.utf8().get_data(), 
		&tmp
	);

	::mu_pop_id(&(this->microui->ctx));
	return tmp;
}

Dictionary MicroUI::mu_textbox_raw(String s, uint32_t id, Rect2i r, int opt){
	CharString cs = s.utf8();
	size_t bufsz = cs.size()+2;
	char *buf = (char*) calloc(bufsz, sizeof(char));
	strcpy(buf, cs.get_data());

	int rs = ::mu_textbox_raw(
		&(this->microui->ctx), 
		buf, bufsz, id, 
		Rect2i2MuRect(r), 
		opt
	);

	String value(buf);
	::free(buf);
	
	Dictionary out;
	out["value"] = value;
	out["changed"] = rs & MU_RES_CHANGE ? true:false;
	out["submitted"] = rs & MU_RES_SUBMIT ? true:false;
	out["active"] = rs & MU_RES_ACTIVE ? true:false;
	
	return out;
}

Dictionary MicroUI::mu_textbox(String id, Variant s, int opt){
	if (s.get_type() != Variant::STRING){
		Dictionary empty_;
		empty_["value"] = "";
		empty_["changed"] = false;
		empty_["submitted"] = false;
		empty_["active"] = false;
		return empty_;
	}
    	
	CharString cs;

	cs = ((String)s).utf8();
	size_t bufsz = cs.size()+2;
	char *buf = (char*) calloc(bufsz, sizeof(char));
	strcpy(buf, cs.get_data());

	// Reimplementation of mu_textbox_ex but using a String as id
	// instead of the buffer, since here the buffer size changes

	cs = id.utf8();
	mu_Id id_ = ::mu_get_id(
		&(this->microui->ctx), 
		cs.get_data(), 
		cs.length()
	);

	mu_Rect r = ::mu_layout_next(&(this->microui->ctx));

	int rs = ::mu_textbox_raw(
		&(this->microui->ctx), 
		buf, bufsz, id_, r, opt
	);

	String value(buf);
	::free(buf);
	
	Dictionary out;
	out["value"] = value;
	out["changed"] = rs & MU_RES_CHANGE ? true:false;
	out["submitted"] = rs & MU_RES_SUBMIT ? true:false;
	out["active"] = rs & MU_RES_ACTIVE ? true:false;
	
	return out;
}

float MicroUI::mu_number(String id, Variant value, float step, String fmt, int opt){
	if (value.get_type() != Variant::FLOAT && value.get_type() != Variant::INT)
    	return 0.0f;
	
	static float out = 0.0;
	out = (float)value;

	CharString utf8 = id.utf8();
	::mu_push_id(&(this->microui->ctx), utf8.get_data(), utf8.length());

	int rs = ::mu_number_ex(
		&(this->microui->ctx), 
		&out, step, 
		fmt.utf8().get_data(), 
		opt
	);

	::mu_pop_id(&(this->microui->ctx));
	return out;
}

float MicroUI::mu_slider(String id, Variant value, float low, float high, float step, String fmt, int opt){
	if (value.get_type() != Variant::FLOAT && value.get_type() != Variant::INT)
    	return 0.0f;
	
	static float out = 0.0;
	out = (float)value;
	
	CharString utf8 = id.utf8();
	::mu_push_id(&(this->microui->ctx), utf8.get_data(), utf8.length());
	
	int rs = ::mu_slider_ex(
		&(this->microui->ctx), 
		&out, low, high, step, 
		fmt.utf8().get_data(), 
		opt
	);
	
	::mu_pop_id(&(this->microui->ctx));
	return out;
}

int MicroUI::mu_slider_int(String id, Variant value, int low, int high, int opt){
	if (value.get_type() != Variant::INT)
    	return 0;

	static float out = 0;
	out = (float)value;
	
	CharString utf8 = id.utf8();
	::mu_push_id(&(this->microui->ctx), utf8.get_data(), utf8.length());

	int rs = ::mu_slider_ex(
		&(this->microui->ctx),
		&out, low, high, 0, "%.0f", opt
	);

	::mu_pop_id(&(this->microui->ctx));
	return (int) out;
}

bool MicroUI::mu_header(String label, String id, int opt){
	if (!id.is_empty()){
		CharString cs = id.utf8();
		mu_push_id(&(this->microui->ctx), cs.get_data(), cs.length());
	}

	int rs = ::mu_header_ex(
		&(this->microui->ctx), 
		label.utf8().get_data(), 
		opt
	);

	if (!id.is_empty())
		::mu_pop_id(&(this->microui->ctx));
	return rs;
}

bool MicroUI::mu_begin_treenode(String label, String id, int opt){
	if (!id.is_empty()){
		CharString cs = id.utf8();
		mu_push_id(&(this->microui->ctx), cs.get_data(), cs.length());
	}
	
	int rs = ::mu_begin_treenode_ex(
		&(this->microui->ctx), 
		label.utf8().get_data(), 
		opt
	);

	if (!id.is_empty())
		::mu_pop_id(&(this->microui->ctx));
	return rs;
}

void MicroUI::mu_end_treenode(){
	::mu_end_treenode(&(this->microui->ctx));
}

bool MicroUI::mu_begin_window(String title, Rect2i rect, bool center, String id, int opt){
	if (center)
		rect.position += this->microui->subviewportSize/2;
	
	if (!id.is_empty()){
		CharString cs = id.utf8();
		mu_push_id(&(this->microui->ctx), cs.get_data(), cs.length());
	}
	
	int rs = ::mu_begin_window_ex(
		&(this->microui->ctx), 
		title.utf8().get_data(), 
		Rect2i2MuRect(rect), 
		opt
	);

	if (!id.is_empty())
		::mu_pop_id(&(this->microui->ctx));
	return rs;
}

void MicroUI::mu_end_window(){
	::mu_end_window(&(this->microui->ctx));
}

void MicroUI::mu_open_popup(String name){
	::mu_open_popup(
		&(this->microui->ctx), 
		name.utf8().get_data()
	);
}

bool MicroUI::mu_begin_popup(String name){
	return ::mu_begin_popup(
		&(this->microui->ctx), 
		name.utf8().get_data()
	);
}

void MicroUI::mu_end_popup(){
	::mu_end_popup(&(this->microui->ctx));
}

void MicroUI::mu_begin_panel(String name, int opt){
	::mu_begin_panel_ex(
		&(this->microui->ctx), 
		name.utf8().get_data(), 
		opt
	);
}

void MicroUI::mu_end_panel(){
	::mu_end_panel(&(this->microui->ctx));
}