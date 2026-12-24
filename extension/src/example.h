#pragma once
// A node written in C++ that GDScript can extend, as project/main.gd does. Add your own classes beside it
#include <godot_cpp/classes/node.hpp>

class Example : public godot::Node {
	GDCLASS(Example, godot::Node)

protected:
	static void _bind_methods();

public:
	godot::String hello(const godot::String &name) const;
	int64_t sum_of_squares(int64_t count) const;
};
