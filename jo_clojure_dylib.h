#pragma once

#include "dylib.hpp"

typedef dylib::library jo_clojure_dylib_library_t;
typedef jo_shared_ptr_t<jo_clojure_dylib_library_t> jo_clojure_dylib_library_ptr_t;

void jo_clojure_dylib_init(env_ptr_t env) {
	// env->set("boolean-array", new_node_native_function("boolean-array", &native_boolean_array, false, NODE_FLAG_PRERESOLVE));
}