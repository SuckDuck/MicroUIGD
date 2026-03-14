# MicroUIGD

[Microui](https://github.com/rxi/microui) port/bindings for Godot 4.4.1, 
meant to be used with OpenXR for XR tooling or in-game debug UI.

![demo](./media/demo.gif)

## Nodes Overview

This port provides **three base nodes** for building XR UIs:

### 1. MicroUI
The node where interfaces are built.  
You need to set a **Font**, a **Text Size**, and a **Texture** for icons.  
Attach a script to define your UI logic using the `mu_` functions.  
UI default colors can be modified from the editor or via code.

### 2. MicroUIPointer
Functions as a virtual mouse pointer.  
It should be a child of the controller node.  
Attach a script and use `set_click_state(click)` with the button you want for clicks.  
Use `get_is_on_menu()` to check if the pointer is over a UI element.

### 3. MicroUIKeyboard
A virtual keyboard for sending text input to UIs.  
You should set a **Font** and **Text Size**


## Usage
![usage_demo](./media/usage.png)
```gdscript
if mu_begin_window("My Window", Rect2i(10,10,140,86), true):
    mu_layout_row([60, -1], 0)
    
    mu_label("First:")
    if mu_button("Button1"): 
        print("Button1 pressed")

    mu_label("Second:")
    if mu_button("Button2"): 
        mu_open_popup("My Popup")

    if mu_begin_popup("My Popup"):
        mu_label("Hello World!")
        mu_end_popup()
    
    mu_end_window()
```

The API is identical to the original microui, so it’s recommended to check the [**usage**](https://github.com/rxi/microui/blob/master/doc/usage.md) section of the original repo, as well as its [**example**](https://github.com/rxi/microui/tree/master/demo) code.  
See the [**demo project**](./project/micro_ui.gd) in this repository to get up to speed with the changes.

## Build

Check the [Godot GDExtension C++ example](https://docs.godotengine.org/en/stable/tutorials/scripting/cpp/gdextension_cpp_example.html) guide for reference.

```bash
git submodule update --init --recursive # Initialize submodules
make linux                              # Build for Linux
make linux_debug                        # Build for Linux Debug
make android                            # Build for Android
make android_debug                      # Build for Android Debug
make clean                              # Clean build files
```