#pragma once

#include <memory>
#include <vector>
#include <functional>

#include "dylib.hpp"

struct jo_clojure_dylib_library_t;
typedef jo_alloc_t<jo_clojure_dylib_library_t> jo_clojure_dylib_library_alloc_t;
typedef jo_shared_ptr_t<jo_clojure_dylib_library_t> jo_clojure_dylib_library_ptr_t;

jo_clojure_dylib_library_alloc_t jo_clojure_dylib_library_alloc;

// simple wrapper so we can blop it into the t_object generic container
struct jo_clojure_dylib_library_t : jo_object {
private:
    std::shared_ptr<dylib::library> lib;

public:
    jo_clojure_dylib_library_t() {}

    void load_file(const std::string& dylib_path){
        lib = std::make_shared<dylib::library>(dylib_path);
    }

    void load(const std::string& dylib_path){
        lib = std::make_shared<dylib::library>(dylib_path, dylib::decorations::os_default());
    }

    template<class T>
    T get_variable(const std::string& symbol_name){
        return lib->get_variable<T>(symbol_name);
    }

    dylib::native_symbol_type get_symbol(const std::string& symbol_name){
        return lib->get_symbol(symbol_name);
    }

    const std::vector<dylib::symbol_info>& get_symbols(){
        return lib->symbols();
    }

    const std::vector<std::string>& get_sections(){
        return lib->sections();
    }
};

template<typename...A> jo_clojure_dylib_library_ptr_t new_dylib(A...args) { return jo_clojure_dylib_library_ptr_t(jo_clojure_dylib_library_alloc.emplace(args...)); }

static node_idx_t new_node_dylib(jo_clojure_dylib_library_ptr_t nodes, int flags=0) {
    return new_node_object(NODE_DYLIB, nodes.cast<jo_object>(), flags);
}

static node_idx_t native_dylib_file(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_string dylib_path = get_node_string(*it++);

    try {
        jo_clojure_dylib_library_ptr_t dylib = new_dylib();
        dylib->load_file(std::string(dylib_path.c_str()));
        return new_node_dylib(dylib);
    }catch(const dylib::load_error &){
        warnf("(dylib) Failed to load library: %s\n", dylib_path.c_str());
        return NIL_NODE;
    }
}

static node_idx_t native_dylib_default(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_string dylib_path = get_node_string(*it++);

    try {
        jo_clojure_dylib_library_ptr_t dylib = new_dylib();
        dylib->load(std::string(dylib_path.c_str()));
        return new_node_dylib(dylib);
    }catch(const dylib::load_error &){
        warnf("(dylib) Failed to load library: %s\n", dylib_path.c_str());
        return NIL_NODE;
    }
}

template<typename T>
static node_idx_t new_node_dynamic(T v);

template<>
static node_idx_t new_node_dynamic(int v){
    return new_node_int(v);
}

template<>
static node_idx_t new_node_dynamic(double v){
    return new_node_float(v);
}

template<>
static node_idx_t new_node_dynamic(bool v){
    return new_node_bool(v);
}

template<>
static node_idx_t new_node_dynamic(FILE* v){
    return new_node_file(v);
}

template<>
static node_idx_t new_node_dynamic(const std::string& v){
    return new_node_string(jo_string(v.c_str()));
}

template<>
static node_idx_t new_node_dynamic(std::string v){
    return new_node_string(jo_string(v.c_str()));
}

template<>
static node_idx_t new_node_dynamic(const char* v){
    return new_node_string(jo_string(v));
}

template<>
static node_idx_t new_node_dynamic(void* v){
    return new_node_pointer(v);
}

template<typename T>
static node_idx_t native_dylib_get_variable(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_clojure_dylib_library_ptr_t lib = get_node(*it++)->t_object.cast<jo_clojure_dylib_library_t>();
    jo_string symbol_name = get_node_string(*it++);

    try {
        T var = lib->get_variable<T>(std::string(symbol_name.c_str()));
        return new_node_dynamic(var);
    }catch(const dylib::symbol_error &){
        warnf("(dylib) Failed to get variable: %s\n", symbol_name.c_str());
        return NIL_NODE;
    }
}

static node_idx_t native_dylib_get_function(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_clojure_dylib_library_ptr_t lib = get_node(*it++)->t_object.cast<jo_clojure_dylib_library_t>();
    jo_string symbol_name = get_node_string(*it++);
    jo_string signature = get_node_string(*it++);

    try {
        dylib::native_symbol_type var = lib->get_symbol(std::string(symbol_name.c_str()));
        // return new_node_dynamic(var);
        warnf("(dylib) Not implemented now\n");
        return NIL_NODE;
    }catch(const dylib::symbol_error &){
        warnf("(dylib) Failed to get variable: %s\n", symbol_name.c_str());
        return NIL_NODE;
    }
}

static node_idx_t native_dylib_get_symbols(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_clojure_dylib_library_ptr_t lib = get_node(*it++)->t_object.cast<jo_clojure_dylib_library_t>();

    try {
        auto&& symbols = lib->get_symbols();

        vector_ptr_t vec = new_vector();
        for(auto&& info: symbols){
            if(info.loadable){
                vec->push_back_inplace(new_node_string(jo_string(info.demangled_name.c_str())));
            }
        }
        return new_node_vector(vec);
    }catch(const dylib::symbol_collection_error &){
        warnf("(dylib) Failed to get symbols\n");
        return NIL_NODE;
    }
}

static node_idx_t native_dylib_get_sections(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_clojure_dylib_library_ptr_t lib = get_node(*it++)->t_object.cast<jo_clojure_dylib_library_t>();

    try {
        auto&& sections = lib->get_sections();

        vector_ptr_t vec = new_vector();
        for(auto&& section: sections){
            vec->push_back_inplace(new_node_string(jo_string(section.c_str())));
        }
        return new_node_vector(vec);
    }catch(const dylib::symbol_collection_error &){
        warnf("(dylib) Failed to get sections\n");
        return NIL_NODE;
    }
}

void jo_clojure_dylib_init(env_ptr_t env) {
	env->set("dylib/load", new_node_native_function("dylib/load", &native_dylib_default, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/load-file", new_node_native_function("dylib/load-file", &native_dylib_file, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/func", new_node_native_function("dylib/func", &native_dylib_get_function, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/symbols", new_node_native_function("dylib/symbols", &native_dylib_get_symbols, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/sections", new_node_native_function("dylib/sections", &native_dylib_get_sections, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-float", new_node_native_function("dylib/var-float", &native_dylib_get_variable<double>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-int", new_node_native_function("dylib/var-int", &native_dylib_get_variable<int>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-bool", new_node_native_function("dylib/var-bool", &native_dylib_get_variable<bool>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-string", new_node_native_function("dylib/var-string", &native_dylib_get_variable<const char*>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-std-string", new_node_native_function("dylib/var-std-string", &native_dylib_get_variable<std::string>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-file", new_node_native_function("dylib/var-file", &native_dylib_get_variable<FILE*>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-pointer", new_node_native_function("dylib/var-pointer", &native_dylib_get_variable<void*>, false, NODE_FLAG_PRERESOLVE));
}