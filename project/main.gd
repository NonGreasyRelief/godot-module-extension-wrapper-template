extends Example
# Example is C++ (extension/src/example.h), compiled into the engine: no .gdextension file, no library to load

func _ready() -> void:
	print(hello("GDScript"))
	print("1² + 2² + … + 1,000,000² = ", sum_of_squares(1000000))
