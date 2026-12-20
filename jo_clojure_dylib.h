#pragma once

#include <memory>

#include "dylib.hpp"

struct jo_clojure_dylib_library_t;
typedef jo_alloc_t<jo_clojure_dylib_library_t> jo_clojure_dylib_library_alloc_t;
typedef jo_shared_ptr_t<jo_clojure_dylib_library_t> jo_clojure_dylib_library_ptr_t;

jo_clojure_dylib_library_alloc_t jo_clojure_dylib_library_alloc;

// simple wrapper so we can blop it into the t_object generic container
struct jo_clojure_dylib_library_t : jo_object {
private:
    dylib::library lib;

public:
    jo_clojure_dylib_library_t(const std::string& dylib_path) : lib(dylib_path) {}
};

template<typename...A>
jo_clojure_dylib_library_ptr_t new_dylib(A...args) { return jo_clojure_dylib_library_ptr_t(jo_clojure_dylib_library_alloc.emplace(args...)); }

static node_idx_t new_node_dylib(jo_clojure_dylib_library_ptr_t nodes, int flags=0) {
    return new_node_object(NODE_DYLIB, nodes.cast<jo_object>(), flags);
}

static node_idx_t native_dylib(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_string dylib_path = get_node_string(*it++);
    // debugf("dylib_path = %s\n", dylib_path.c_str());

    try {
        jo_clojure_dylib_library_ptr_t dylib = new_dylib(std::string(dylib_path.c_str()));
        return new_node_dylib(dylib);
    }catch(const std::exception& e){
        warnf("(dylib) Failed to load library: %s\n", dylib_path.c_str());
        return NIL_NODE;
    }
}


void jo_clojure_dylib_init(env_ptr_t env) {
	env->set("dylib/load-file", new_node_native_function("dylib/load-file", &native_dylib, false, NODE_FLAG_PRERESOLVE));
}