@tool
extends MicroUIPointer

@export var click:bool = false

func _process(delta: float) -> void:
	set_click_state(click)
