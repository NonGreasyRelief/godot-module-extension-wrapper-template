#include "example.h"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void Example::_bind_methods() {
	ClassDB::bind_method(D_METHOD("hello", "name"), &Example::hello);
	ClassDB::bind_method(D_METHOD("sum_of_squares", "count"), &Example::sum_of_squares);
}

String Example::hello(const String &name) const {
	return "Hello " + name + ", from C++ compiled into the engine";
}

// A loop GDScript would take far longer over
int64_t Example::sum_of_squares(int64_t count) const {
	int64_t sum = 0;
	for (int64_t number = 1; number <= count; number++) {
		sum += number * number;
	}
	return sum;
}
