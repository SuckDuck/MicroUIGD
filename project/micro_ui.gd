@tool
extends MicroUI

var slider:float = 0.0
var checks = [false, false, false]
var bg_color:Array[float] = [ 90.0, 95.0, 100.0 ]
var logbuf:String = ""
var logbuf_updated:bool = false
var input_buf = ""

func write_log(text:String):
	if logbuf != "":
		logbuf += "\n"
	logbuf += text
	logbuf_updated = true

func style_window():
	var _colors = [
		["text:",        "MU_COLOR_TEXT"],
		["border:",      "MU_COLOR_BORDER"],
		["windowbg:",    "MU_COLOR_WINDOWBG"],
		["titlebg:",     "MU_COLOR_TITLEBG"],
		["titletext:",   "MU_COLOR_TITLETEXT"],
		["panelbg:",     "MU_COLOR_PANELBG"],
		["button:",      "MU_COLOR_BUTTON"],
		["buttonhover:", "MU_COLOR_BUTTONHOVER"],
		["buttonfocus:", "MU_COLOR_BUTTONFOCUS"],
		["base:",        "MU_COLOR_BASE"],
		["basehover:",   "MU_COLOR_BASEHOVER"],
		["basefocus:",   "MU_COLOR_BASEFOCUS"],
		["scrollbase:",  "MU_COLOR_SCROLLBASE"],
		["scrollthumb:", "MU_COLOR_SCROLLTHUMB"]
	]

	if mu_begin_window("Style Editor", Rect2i(350, 250, 300, 240), true):
		var sw:int = (mu_get_current_container()["body"] as Rect2i).size.x * 0.14
		mu_layout_row([80, sw, sw, sw, sw, -1], 0)
		for c in _colors:
			mu_label(c[0])	
			
			var color:Color = get(c[1])
			var color_r = int(color.r * 255)
			var color_g = int(color.g * 255)
			var color_b = int(color.b * 255)
			var color_a = int(color.a * 255)

			color_r = mu_slider_int("style_win"+c[0]+"r", color_r, 0, 255 )
			color_g = mu_slider_int("style_win"+c[0]+"g", color_g, 0, 255 )
			color_b = mu_slider_int("style_win"+c[0]+"b", color_b, 0, 255 )
			color_a = mu_slider_int("style_win"+c[0]+"a", color_a, 0, 255 )
			color.r = float(color_r) / 255
			color.g = float(color_g) / 255
			color.b = float(color_b) / 255
			color.a = float(color_a) / 255
			set(c[1], color)
			
			mu_draw_rect(mu_layout_next(), color)

		mu_end_window()

func demo_window():
	if mu_begin_window("Demo Window", Rect2i(40, 40, 300, 450), true):
		
		# Set minimal window size
		var container = mu_get_current_container()
		var rect:Rect2i = container["rect"]
		rect.size.x = max(rect.size.x, 240)
		rect.size.y = max(rect.size.y, 300)
		container["rect"] = rect
		mu_set_container(container)

		# Window information
		if mu_header("Window Info"):
			mu_layout_row([54, -1], 0)
			mu_label("Position:")
			mu_label("%d, %d" % [rect.position.x, rect.position.y])
			mu_label("Size:")
			mu_label("%d, %d" % [rect.size.x, rect.size.y])

		# Labels + buttons
		if mu_header("Test Buttons", "", MU_OPT_EXPANDED):
			mu_layout_row([86, -110, -1], 0)
			mu_label("Test buttons 1:")
			if mu_button("Button 1", "TestButtons"): write_log("Pressed TestButtons Btn1")
			if mu_button("Button 2", "TestButtons"): write_log("Pressed TestButtons Btn2")

			mu_label("Test buttons 2:")
			if mu_button("Button 3", "TestButtons"): write_log("Pressed TestButtons Btn3")
			if mu_button("Popup"): mu_open_popup("Test Popup")
			if mu_begin_popup("Test Popup"):
				if mu_button("Hello"): write_log("Hello")
				if mu_button("World"): write_log("World")
				mu_end_popup()

		# tree
		if mu_header("Tree and Text", "", MU_OPT_EXPANDED):
			mu_layout_row([140, -1], 0)
			mu_layout_begin_column()
			if mu_begin_treenode("Test 1"):
				if mu_begin_treenode("Test 1a"):
					mu_label("Hello")
					mu_label("World")
					mu_end_treenode()
				
				if mu_begin_treenode("Test 1b"):
					if mu_button("Button 1", "TreeAndText"): write_log("Pressed TreeAndTest Btn1")
					if mu_button("Button 2", "TreeAndText"): write_log("Pressed TreeAndTest Btn2")
					mu_end_treenode()
				
				mu_end_treenode()

			if mu_begin_treenode("Test 2"):
				mu_layout_row([54, 54], 0)
				if mu_button("Button 3", "Test2"): write_log("Pressed Test2 Btn3")
				if mu_button("Button 4", "Test2"): write_log("Pressed Test2 Btn4")
				if mu_button("Button 5", "Test2"): write_log("Pressed Test2 Btn5")
				if mu_button("Button 6", "Test2"): write_log("Pressed Test2 Btn6")
				
				mu_end_treenode()

			if (mu_begin_treenode("Test 3")):
				checks[0] = mu_checkbox("Checkbox 1", "Checkbox1", checks[0])
				checks[1] = mu_checkbox("Checkbox 2", "Checkbox2", checks[1])
				checks[2] = mu_checkbox("Checkbox 3", "Checkbox3", checks[2])

				mu_end_treenode()
			mu_layout_end_column()

			mu_layout_begin_column()
			mu_layout_row([-1], 0)
			mu_text("Lorem ipsum dolor sit amet, consectetur adipiscing elit. Maecenas lacinia, sem eu lacinia molestie, mi risus faucibus ipsum, eu varius magna felis a nulla.")
			mu_layout_end_column()

		# background color sliders
		if mu_header("Background Color", "", MU_OPT_EXPANDED):
			mu_layout_row([-78, -1], 74)
			
			# sliders
			mu_layout_begin_column()
			mu_layout_row([46,-1], 0)
			mu_label("Red:");   bg_color[0] = mu_slider("bg_red", bg_color[0], 0, 255)
			mu_label("Green:"); bg_color[1] = mu_slider("bg_green", bg_color[1], 0, 255)
			mu_label("Blue:");  bg_color[2] = mu_slider("bg_blue", bg_color[2], 0, 255)
			mu_layout_end_column()

			# color preview
			var r:Rect2i = mu_layout_next()
			mu_draw_rect(r, Color(bg_color[0]/255, bg_color[1]/255, bg_color[2]/255))
			var hex = "#%02X%02X%02X" % [int(bg_color[0]), int(bg_color[1]), int(bg_color[2])]
			mu_draw_control_text(hex, r, MU_COLOR_TEXT)

		mu_end_window()

func log_window():
	if mu_begin_window("Log Window", Rect2i(350, 40, 300, 200), true):
		
		# output text panel
		mu_layout_row([-1], -25)
		
		mu_begin_panel("Log Output")
		var panel = mu_get_current_container()
		mu_layout_row([-1], -1)
		mu_text(logbuf)
		
		if logbuf_updated:
			var scroll:Vector2i = panel["scroll"]
			var content_size:Vector2i = panel["content_size"]
			scroll.y = content_size.y
			panel["scroll"] = scroll
			#panel["content_size"] = content_size
			mu_set_container(panel)
			logbuf_updated = false

		mu_end_panel()

		#input text + submit button
		var submitted = false
		mu_layout_row([-70, -1], 0)
		var rs = mu_textbox("input_textbox", input_buf)
		input_buf = rs["value"]
		if rs["submitted"]:
			var ctx = mu_get_context()
			var last_id:int = ctx["last_id"]
			mu_set_focus(last_id)
			submitted = true

		if mu_button("Submit"):
			submitted = true

		if submitted:
			write_log(input_buf)
			input_buf = ""
		
		mu_end_window()

func _process(_delta:float):
	mu_begin()
	
	style_window()
	demo_window()
	log_window()

	mu_end()