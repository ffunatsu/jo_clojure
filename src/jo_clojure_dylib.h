#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <string_view>
#include <string>
#include <expected>
#include <filesystem>
#include <cstdint>

#include "infix/infix.h"

struct jo_clojure_dylib_library_t;
typedef jo_alloc_t<jo_clojure_dylib_library_t> jo_clojure_dylib_library_alloc_t;
typedef jo_shared_ptr_t<jo_clojure_dylib_library_t> jo_clojure_dylib_library_ptr_t;
jo_clojure_dylib_library_alloc_t jo_clojure_dylib_library_alloc;

struct jo_clojure_dylib_function_t;
typedef jo_alloc_t<jo_clojure_dylib_function_t> jo_clojure_dylib_function_alloc_t;
typedef jo_shared_ptr_t<jo_clojure_dylib_function_t> jo_clojure_dylib_function_ptr_t;
jo_clojure_dylib_function_alloc_t jo_clojure_dylib_function_alloc;

struct jo_clojure_dylib_function_t : jo_object {
public:
    infix_forward_t* trampoline;
    jo_clojure_dylib_function_t(infix_forward_t* t) : trampoline(t) {}

    void destroy(){
        if(trampoline){
            infix_forward_destroy(trampoline);
        }
    }

    ~jo_clojure_dylib_function_t(){
        destroy();
    }
};

struct jo_clojure_dylib_library_t : jo_object {
private:
    infix_library_t* lib = nullptr;

public:
    jo_clojure_dylib_library_t() {}

    bool load_file(const std::string& dylib_path){
        if(lib != nullptr){
            close();
        }
        lib = infix_library_open(dylib_path.c_str());

        if(lib != nullptr){
            return true;
        }else{
            return false;
        }
    }

    bool load(const std::string& _dylib_path){
        if(lib != nullptr){
            close();
        }

#if _WIN32
        bool is_windows = true;
        bool is_mac = false;
#elif _WIN64
        bool is_windows = true;
        bool is_mac = false;
#elif __APPLE__ || __MACH__
        bool is_windows = false;
        bool is_mac = true;
#else
        bool is_windows = false;
        bool is_mac = false;
#endif

        std::string dylib_path;

        if(is_windows){
            dylib_path = _dylib_path + ".dll";
        }else{
            namespace fs = std::filesystem;
            fs::path p(_dylib_path);
            std::string filename = p.filename().string();
            fs::path dir = p.parent_path();

            fs::path new_path( dir / ("lib" + filename) );
            if(is_mac){
                dylib_path = new_path.string() + ".dylib";
            }else{
                dylib_path = new_path.string() + ".so";
            }
        }
        // warnf("dylib_path: %s\n", dylib_path.c_str());
        
        lib = infix_library_open(dylib_path.c_str());

        if(lib != nullptr){
            return true;
        }else{
            return false;
        }
    }

    void close(){
        if(lib != nullptr){
            infix_library_close(lib);
            lib = nullptr;
        }
    }

    ~jo_clojure_dylib_library_t() {
        close();
    }

    template<class T>
    std::expected<T, infix_status> get_variable(const std::string& symbol_name, const std::string& type_name){
        T v;
        infix_status res = infix_read_global(lib, symbol_name.c_str(), type_name.c_str(), &v, NULL);
        if(res == INFIX_SUCCESS){
            return v;
        }else{
            return std::unexpected(res);
        }
    }

    std::expected<bool, infix_status> get_variable_to_ptr(const std::string& symbol_name, const std::string& type_name, void* ptr){
        infix_status res = infix_read_global(lib, symbol_name.c_str(), type_name.c_str(), &ptr, NULL);
        if(res == INFIX_SUCCESS){
            return true;
        }else{
            return std::unexpected(res);
        }
    }

    template<class T>
    std::expected<bool, infix_status> set_variable(const std::string& symbol_name, const std::string& type_name, T v){
        infix_status res = infix_write_global(lib, symbol_name.c_str(), type_name.c_str(), &v, NULL);
        if(res == INFIX_SUCCESS){
            return true;
        }else{
            return std::unexpected(res);
        }
    }

    std::expected<bool, infix_status> set_variable_with_ptr(const std::string& symbol_name, const std::string& type_name, void* ptr){
        infix_status res = infix_write_global(lib, symbol_name.c_str(), type_name.c_str(), &ptr, NULL);
        if(res == INFIX_SUCCESS){
            return true;
        }else{
            return std::unexpected(res);
        }
    }

    void* get_symbol(const std::string& symbol_name){
        return infix_library_get_symbol(lib, symbol_name.c_str());
    }

    // const std::vector<dylib::symbol_info>& get_symbols(){
    //     return lib->symbols();
    // }

    // const std::vector<std::string>& get_sections(){
    //     return lib->sections();
    // }
};

template<typename...A> jo_clojure_dylib_library_ptr_t new_dylib_library(A...args) { return jo_clojure_dylib_library_ptr_t(jo_clojure_dylib_library_alloc.emplace(args...)); }
template<typename...A> jo_clojure_dylib_function_ptr_t new_dylib_function(A...args) { return jo_clojure_dylib_function_ptr_t(jo_clojure_dylib_function_alloc.emplace(args...)); }

static node_idx_t new_node_dylib_library(jo_clojure_dylib_library_ptr_t nodes, int flags=0) {
    return new_node_object(NODE_DYLIB, nodes.cast<jo_object>(), flags);
}

static node_idx_t new_node_dylib_function(jo_clojure_dylib_function_ptr_t nodes, int flags=0) {
    return new_node_object(NODE_DYLIB_FUNC, nodes.cast<jo_object>(), flags);
}

static node_idx_t native_dylib_file(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_string dylib_path = get_node_string(*it++);

    jo_clojure_dylib_library_ptr_t dylib = new_dylib_library();
    bool flag = dylib->load_file(std::string(dylib_path.c_str()));
    if(flag){
        return new_node_dylib_library(dylib);
    }else{
        warnf("(dylib) Failed to load library: %s\n", dylib_path.c_str());
        return NIL_NODE;
    }
}

static node_idx_t native_dylib_default(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_string dylib_path = get_node_string(*it++);

    jo_clojure_dylib_library_ptr_t dylib = new_dylib_library();
    bool flag = dylib->load(std::string(dylib_path.c_str()));
    if(flag){
        return new_node_dylib_library(dylib);
    }else{
        warnf("(dylib) Failed to load library: %s\n", dylib_path.c_str());
        return NIL_NODE;
    }
}

struct dylib_void_t {};

template<typename T>
static node_idx_t new_node_dynamic(T v);
template<>
static node_idx_t new_node_dynamic(int v){
    return new_node_int(v);
}
template<>
static node_idx_t new_node_dynamic(unsigned int v){
    return new_node_int(v);
}
template<>
static node_idx_t new_node_dynamic(size_t v){
    return new_node_int(v);
}
template<>
static node_idx_t new_node_dynamic(long v){
    return new_node_int(v);
}
template<>
static node_idx_t new_node_dynamic(long long v){
    return new_node_int(v);
}
template<>
static node_idx_t new_node_dynamic(uint16_t v){
    return new_node_int(v);
}
template<>
static node_idx_t new_node_dynamic(int16_t v){
    return new_node_int(v);
}
template<>
static node_idx_t new_node_dynamic(int8_t v){
    return new_node_int(v);
}
template<>
static node_idx_t new_node_dynamic(uint8_t v){
    return new_node_int(v);
}
template<>
static node_idx_t new_node_dynamic(char v){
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
template<>
static node_idx_t new_node_dynamic(dylib_void_t v){ // WORKAROUND
    return NIL_NODE;
}

template<typename T>
static std::string_view type_name_of();

template<>
static std::string_view type_name_of<int>(){
    return "int";
}
template<>
static std::string_view type_name_of<size_t>(){
    return "size_t";
}
template<>
static std::string_view type_name_of<long>(){
    return "long";
}
template<>
static std::string_view type_name_of<long long>(){
    return "longlong";
}
template<>
static std::string_view type_name_of<double>(){
    return "double";
}
template<>
static std::string_view type_name_of<float>(){
    return "float";
}
template<>
static std::string_view type_name_of<bool>(){
    return "bool";
}
template<>
static std::string_view type_name_of<const char*>(){
    return "*char";
}
template<>
static std::string_view type_name_of<void*>(){
    return "*void";
}
template<>
static std::string_view type_name_of<FILE*>(){
    return "*FILE";
}


template<typename T>
static bool is_void(){
    return false;
}

template<>
static bool is_void<void>(){
    return true;
}

template<>
static bool is_void<dylib_void_t>(){ // WORKAROUND
    return true;
}

template<typename T>
static node_idx_t native_dylib_get_variable(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_clojure_dylib_library_ptr_t lib = get_node(*it++)->t_object.cast<jo_clojure_dylib_library_t>();
    jo_string symbol_name = get_node_string(*it++);

    std::string_view sv = type_name_of<T>();
    auto&& var = lib->get_variable<T>(std::string(symbol_name.c_str()), std::string(sv));

    if(var){
        return new_node_dynamic(*var);
    }else{
        warnf("(dylib) Failed to get variable: %s\n", symbol_name.c_str());
        return NIL_NODE;
    }
}

static node_idx_t native_dylib_get_function(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_clojure_dylib_library_ptr_t lib = get_node(*it++)->t_object.cast<jo_clojure_dylib_library_t>();
    jo_string symbol_name = get_node_string(*it++);
    jo_string signature = get_node_string(*it++);

    void* fn = lib->get_symbol(std::string(symbol_name.c_str()));
    if(fn){
        infix_forward_t* t = nullptr;
        infix_status st = infix_forward_create(&t, signature.c_str(), fn, nullptr);
        if(st == INFIX_SUCCESS){
            jo_clojure_dylib_function_ptr_t dfn = new_dylib_function(t);
            return new_node_dylib_function(dfn);
        }else{
            warnf("(dylib) Failed to get function from symbol: %s\n", symbol_name.c_str());
            return NIL_NODE;
        }
    }else{
        warnf("(dylib) Failed to get symbol: %s\n", symbol_name.c_str());
        return NIL_NODE;
    }
}

template<typename T>
static node_idx_t native_dylib_call_function(env_ptr_t env, list_ptr_t args) {
    list_t::iterator it(args);
    jo_clojure_dylib_function_ptr_t fn = get_node(*it++)->t_object.cast<jo_clojure_dylib_function_t>();

    std::vector<void*> pass_args;

    for(auto& i = it; bool(it); ++it){
        if(it){
            node_t* a = get_node(*i);
            
            // FIXME: more types support
            if(a->is_float()){
                pass_args.push_back(&a->t_float);
                // warnf("float\n");
            }else if(a->is_int()){
                pass_args.push_back(&a->t_int);
                // warnf("int\n");
            }else if(a->is_bool()){
                pass_args.push_back(&a->t_bool);
                // warnf("bool\n");
            }else if(a->is_string()){
                pass_args.push_back(&a->t_string.str);
                // warnf("string\n");
            }else if(a->is_nil()){
                pass_args.push_back(nullptr);
                // warnf("nil\n");
            }else if(a->is_pointer()){
                pass_args.push_back(&a->t_pointer);
                // warnf("pointer\n");
            }else if(a->is_file()){
                pass_args.push_back(&a->t_file);
                // warnf("file\n");
            }else if(a->is_dir()){
                pass_args.push_back(&a->t_dir);
                // warnf("dir\n");
            }else{
                warnf("(dylib) arg (%s) is not supported for calling function now, skipping\n", a->type_name());
            }
        }
    }

    // warnf("call...\n");

    if(fn && fn->trampoline){
        infix_cif_func res_fn = infix_forward_get_code(fn->trampoline);

        if(res_fn != nullptr){
            void** args_ptr = pass_args.data();

            if(is_void<T>()){
                res_fn(nullptr, args_ptr);
                return NIL_NODE;
            }else{
                T result;
                res_fn(&result, args_ptr);
                return new_node_dynamic(result);
            }
        }else{
            warnf("(dylib) Failed to call function\n");
            return NIL_NODE;
        }
    }else{
        warnf("(dylib) Function undefined\n");
        return NIL_NODE;
    }
}

// static node_idx_t native_dylib_get_symbols(env_ptr_t env, list_ptr_t args) {
//     list_t::iterator it(args);
//     jo_clojure_dylib_library_ptr_t lib = get_node(*it++)->t_object.cast<jo_clojure_dylib_library_t>();

//     try {
//         auto&& symbols = lib->get_symbols();

//         vector_ptr_t vec = new_vector();
//         for(auto&& info: symbols){
//             if(info.loadable){
//                 vec->push_back_inplace(new_node_string(jo_string(info.demangled_name.c_str())));
//             }
//         }
//         return new_node_vector(vec);
//     }catch(const dylib::symbol_collection_error &){
//         warnf("(dylib) Failed to get symbols\n");
//         return NIL_NODE;
//     }
// }

// static node_idx_t native_dylib_get_sections(env_ptr_t env, list_ptr_t args) {
//     list_t::iterator it(args);
//     jo_clojure_dylib_library_ptr_t lib = get_node(*it++)->t_object.cast<jo_clojure_dylib_library_t>();

//     try {
//         auto&& sections = lib->get_sections();

//         vector_ptr_t vec = new_vector();
//         for(auto&& section: sections){
//             vec->push_back_inplace(new_node_string(jo_string(section.c_str())));
//         }
//         return new_node_vector(vec);
//     }catch(const dylib::symbol_collection_error &){
//         warnf("(dylib) Failed to get sections\n");
//         return NIL_NODE;
//     }
// }

void jo_clojure_dylib_init(env_ptr_t env) {
	env->set("dylib/load", new_node_native_function("dylib/load", &native_dylib_default, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/load-file", new_node_native_function("dylib/load-file", &native_dylib_file, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/func", new_node_native_function("dylib/func", &native_dylib_get_function, false, NODE_FLAG_PRERESOLVE));

	// env->set("dylib/symbols", new_node_native_function("dylib/symbols", &native_dylib_get_symbols, false, NODE_FLAG_PRERESOLVE));
	// env->set("dylib/sections", new_node_native_function("dylib/sections", &native_dylib_get_sections, false, NODE_FLAG_PRERESOLVE));

	env->set("dylib/var-float", new_node_native_function("dylib/var-float", &native_dylib_get_variable<double>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-int", new_node_native_function("dylib/var-int", &native_dylib_get_variable<int>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-bool", new_node_native_function("dylib/var-bool", &native_dylib_get_variable<bool>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-string", new_node_native_function("dylib/var-string", &native_dylib_get_variable<const char*>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-file", new_node_native_function("dylib/var-file", &native_dylib_get_variable<FILE*>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/var-pointer", new_node_native_function("dylib/var-pointer", &native_dylib_get_variable<void*>, false, NODE_FLAG_PRERESOLVE));

	env->set("dylib/call", new_node_native_function("dylib/call", &native_dylib_call_function<dylib_void_t>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/call-float", new_node_native_function("dylib/call-float", &native_dylib_call_function<double>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/call-int", new_node_native_function("dylib/call-int", &native_dylib_call_function<int>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/call-bool", new_node_native_function("dylib/call-bool", &native_dylib_call_function<bool>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/call-string", new_node_native_function("dylib/call-string", &native_dylib_call_function<const char*>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/call-file", new_node_native_function("dylib/call-file", &native_dylib_call_function<FILE*>, false, NODE_FLAG_PRERESOLVE));
	env->set("dylib/call-pointer", new_node_native_function("dylib/call-pointer", &native_dylib_call_function<void*>, false, NODE_FLAG_PRERESOLVE));
}