#pragma once

#include <godot_cpp/classes/font.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include "microui_internal.h"
#include "microui_core.h"

namespace godot {

    class MicroUI : public Node3D {
        GDCLASS(MicroUI, Node3D)

        private:
        protected:
            static void _bind_methods();
            void _get_property_list(List<PropertyInfo> *r_props) const;
            bool _get(const StringName &p_property, Variant &r_value) const;
            bool _set(const StringName &p_property, const Variant &p_value);
            
        public:
            MicroUI_internal *microui;
            enum constants {
                // OPTIONS
                MU_OPT_ALIGNCENTER = ::MU_OPT_ALIGNCENTER,
                MU_OPT_ALIGNRIGHT  = ::MU_OPT_ALIGNRIGHT,
                MU_OPT_NOINTERACT  = ::MU_OPT_NOINTERACT,
                MU_OPT_NOFRAME     = ::MU_OPT_NOFRAME,
                MU_OPT_NORESIZE    = ::MU_OPT_NORESIZE,
                MU_OPT_NOSCROLL    = ::MU_OPT_NOSCROLL,
                MU_OPT_NOCLOSE     = ::MU_OPT_NOCLOSE,
                MU_OPT_NOTITLE     = ::MU_OPT_NOTITLE,
                MU_OPT_HOLDFOCUS   = ::MU_OPT_HOLDFOCUS,
                MU_OPT_AUTOSIZE    = ::MU_OPT_AUTOSIZE,
                MU_OPT_POPUP       = ::MU_OPT_POPUP,
                MU_OPT_CLOSED      = ::MU_OPT_CLOSED,
                MU_OPT_EXPANDED    = ::MU_OPT_EXPANDED,
            
                // COLORS
                MU_COLOR_TEXT        = ::MU_COLOR_TEXT,
                MU_COLOR_BORDER      = ::MU_COLOR_BORDER,
                MU_COLOR_WINDOWBG    = ::MU_COLOR_WINDOWBG,
                MU_COLOR_TITLEBG     = ::MU_COLOR_TITLEBG,
                MU_COLOR_TITLETEXT   = ::MU_COLOR_TITLETEXT,
                MU_COLOR_PANELBG     = ::MU_COLOR_PANELBG,
                MU_COLOR_BUTTON      = ::MU_COLOR_BUTTON,
                MU_COLOR_BUTTONHOVER = ::MU_COLOR_BUTTONHOVER,
                MU_COLOR_BUTTONFOCUS = ::MU_COLOR_BUTTONFOCUS,
                MU_COLOR_BASE        = ::MU_COLOR_BASE,
                MU_COLOR_BASEHOVER   = ::MU_COLOR_BASEHOVER,
                MU_COLOR_BASEFOCUS   = ::MU_COLOR_BASEFOCUS,
                MU_COLOR_SCROLLBASE  = ::MU_COLOR_SCROLLBASE,
                MU_COLOR_SCROLLTHUMB = ::MU_COLOR_SCROLLTHUMB,
                MU_COLOR_MAX         = ::MU_COLOR_MAX
            };

            MicroUI();
            ~MicroUI();

            void _enter_tree() override;
            void set_font(const Ref<Font> &p_font);
            Ref<Font> get_font();
            void set_text_size(const int size);
            int get_text_size();
            void set_icons_tex(const Ref<Texture2D> &p_icons);
            Ref<Texture2D> get_icons_tex();
            void set_iconsQ(int p_value);
            int get_iconsQ();
            void set_pixel_size(float p_value);
            float get_pixel_size();


            /* <== Public API ==============================================> */
            void mu_begin();
            void mu_end();
            void mu_draw_rect(Rect2i rect, Color color);
            void mu_draw_control_text(String s, Rect2i rect, int colorId, int opt=MU_OPT_ALIGNCENTER);
            void mu_layout_row(PackedInt32Array widths, int height);
            void mu_layout_width(int widht);
            void mu_layout_height(int height);
            void mu_layout_begin_column();
            void mu_layout_end_column();
            void mu_layout_set_next(Rect2i rect, bool relative);
            Rect2i mu_layout_next();
            Dictionary mu_get_current_container();
            void mu_set_container(Dictionary params);
            Dictionary mu_get_context();
            void mu_set_context(Dictionary params);
            void mu_set_focus(Variant id);
            void mu_text(Variant text);
            void mu_label(Variant text);
            bool mu_button(String label, String id="", int icon=0, int opt=MU_OPT_ALIGNCENTER);
            bool mu_checkbox(String label, String id, Variant state);
            Dictionary mu_textbox_raw(String s, uint32_t id, Rect2i r, int opt);
            Dictionary mu_textbox(String id, Variant s, int opt=0);
            float mu_number(String id, Variant value, float step, String fmt=MU_SLIDER_FMT, int opt=MU_OPT_ALIGNCENTER);
            float mu_slider(String id, Variant value, float low, float high, float step=0, String fmt=MU_SLIDER_FMT, int opt=MU_OPT_ALIGNCENTER);
            int mu_slider_int(String id, Variant value, int low, int high, int opt=MU_OPT_ALIGNCENTER);
            bool mu_header(String label, String id="", int opt=0);
            bool mu_begin_treenode(String label, String id="", int opt=0);
            void mu_end_treenode();
            bool mu_begin_window(String title, Rect2i rect, bool center = false, String id="", int opt=0);
            void mu_end_window();
            void mu_open_popup(String name);
            bool mu_begin_popup(String name);
            void mu_end_popup();
            void mu_begin_panel(String name, int opt=0);
            void mu_end_panel();
    };

}

VARIANT_ENUM_CAST(MicroUI::constants);