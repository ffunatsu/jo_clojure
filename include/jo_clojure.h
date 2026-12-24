#pragma once

#include <functional>
#include <atomic>
#include <cstdio>

#ifdef DEBUG
template<typename...A>
void debugf(A...args){
	printf(args...);
}
#else
template<typename...A>
void debugf(A...args){
	// do nothing
}
#endif // DEBUG

template<typename...A>
void warnf(A...args){
	printf(args...);
}

enum {

	// hard coded nodes
	TX_R_LOCK = -3,
	TX_HOLD_NODE = -2, // Set to this value if in the middle of a transaction commit. Don't touch while in this state!
	INV_NODE = -1,
	NIL_NODE = 0,
	ZERO_NODE,
	ONE_NODE,
	INT_0_NODE = ZERO_NODE,
	INT_256_NODE = INT_0_NODE + 256,
	FALSE_NODE,
	TRUE_NODE,
	QUOTE_NODE,
	UNQUOTE_NODE,
	UNQUOTE_SPLICE_NODE,
	QUASIQUOTE_NODE,
	DEREF_NODE,
	FN_NODE,
	EMPTY_LIST_NODE,
	EMPTY_VECTOR_NODE,
	EMPTY_MAP_NODE,
	EMPTY_SET_NODE,
	EMPTY_QUEUE_NODE,
	TAP_LIST_NODE,
	STAR_1_NODE,
	STAR_2_NODE,
	STAR_3_NODE,
	PCT_NODE,
	PCT1_NODE,
	PCT2_NODE,
	PCT3_NODE,
	PCT4_NODE,
	PCT5_NODE,
	PCT6_NODE,
	PCT7_NODE,
	PCT8_NODE,
	K_ELSE_NODE,
	K_WHEN_NODE,
	K_WHILE_NODE,
	K_LET_NODE,
	K_META_NODE,
	K_VALIDATOR_NODE,
	K_ERROR_HANDLER_NODE,
	K_ERROR_MODE_NODE,
	K_CONTINUE_NODE,
	K_FAIL_NODE,
	K_DEFAULT_NODE,
	K_PC_NODE,
	K_ALL_NODE,
	K_BY_NODE,
	K_AUTO_DEREF_NODE,
	AMP_NODE,  // & symbol for varargs
	START_USER_NODES,

	// node types
	NODE_NIL = 0,
	NODE_EXCEPTION,
	NODE_BOOL,
	NODE_INT,
	NODE_FLOAT,
	NODE_STRING,
	NODE_SYMBOL,
	NODE_KEYWORD,
	//NODE_REGEX,
	NODE_LIST,
	NODE_LAZY_LIST,
	NODE_VECTOR,
	NODE_MATRIX,
	NODE_HASH_SET,
	NODE_HASH_MAP,
	NODE_QUEUE,
	NODE_NATIVE_FUNC,
	NODE_FUNC,
	NODE_VAR,
	NODE_DELAY,
	NODE_FILE,
	NODE_DIR,
	NODE_ATOM,
	NODE_AGENT,
	NODE_FUTURE,
	NODE_PROMISE,
	NODE_RECUR,
	NODE_REDUCED,
	NODE_GIF, // jo_gif library
	NODE_CANVAS,
	NODE_ARRAY,
	NODE_POINTER,
	NODE_OBJECT,
#ifndef NO_DYLIB
	NODE_DYLIB,
	NODE_DYLIB_FUNC,
#endif
#ifndef NO_MYSQL
	NODE_MYSQL,
#endif
	NODE_RECORD,

	// node flags
	NODE_FLAG_MACRO        = 1<<0,
	NODE_FLAG_STRING       = 1<<1, // string or symbol or keyword
	NODE_FLAG_LAZY         = 1<<2, // unused
	NODE_FLAG_LITERAL      = 1<<3,
	NODE_FLAG_LITERAL_ARGS = 1<<4,
	NODE_FLAG_PRERESOLVE   = 1<<5,
	NODE_FLAG_AUTO_DEREF   = 1<<6,
	NODE_FLAG_FOREVER	   = 1<<7, // never release this node
	NODE_FLAG_GARBAGE	   = 1<<8, // this node is garbage
	NODE_FLAG_CHAR		   = 1<<9, // char
	NODE_FLAG_VARARGS      = 1<<10, // function has varargs
};

// Begin Variables ==============

extern const unsigned int processor_count;
extern std::atomic<size_t> atom_retries;
extern std::atomic<size_t> stm_retries;

// get current thread id
extern std::atomic<size_t> thread_uid;
extern thread_local size_t thread_id;

// End Variables ================

#include "jo_clojure_persistent.h"

struct node_t;
struct lazy_list_iterator_t;

typedef jo_shared_ptr_t<jo_object> object_ptr_t;

struct transaction_t;
typedef jo_alloc_t<transaction_t> transaction_alloc_t;
transaction_alloc_t transaction_alloc;
typedef jo_shared_ptr_t<transaction_t> transaction_ptr_t;
transaction_ptr_t new_transaction();

struct env_t;
typedef jo_alloc_t<env_t> env_alloc_t;
env_alloc_t env_alloc;
typedef jo_shared_ptr_t<env_t> env_ptr_t;
env_ptr_t new_env(env_ptr_t parent);

typedef std::function<node_idx_t(env_ptr_t, list_ptr_t)> native_func_t;
typedef jo_shared_ptr<native_func_t> native_func_ptr_t;
typedef node_idx_t (*native_function_t)(env_ptr_t env, list_ptr_t args);

node_t *get_node(node_idx_unsafe_t idx);
int get_node_type(node_idx_t idx);
int get_node_type(const node_t *n);
int get_node_flags(node_idx_t idx);
jo_string get_node_string(node_idx_t idx);
node_idx_t get_node_var(node_idx_t idx);
bool get_node_bool(node_idx_t idx);
list_ptr_t get_node_list(node_idx_t idx);
vector_ptr_t get_node_vector(node_idx_t idx);
hash_map_ptr_t get_node_map(node_idx_t idx);
hash_set_ptr_t get_node_set(node_idx_t idx);
long long get_node_int(node_idx_t idx);
double get_node_float(node_idx_t idx);
const char *get_node_type_string(node_idx_t idx);
vector_ptr_t get_node_func_args(node_idx_t idx);
list_ptr_t get_node_func_body(node_idx_t idx);
node_idx_t get_node_lazy_fn(node_idx_t idx);
node_idx_t get_node_lazy_fn(const node_t *n);
FILE *get_node_file(node_idx_t idx);
void *get_node_dir(node_idx_t idx);
void *get_node_pointer(node_idx_t idx);
atomic_node_idx_t &get_node_atom(node_idx_t idx);
env_ptr_t get_node_env(node_idx_t idx);
env_ptr_t get_node_env(const node_t *n);

node_idx_t new_node(int type, int flags=0);
node_idx_t new_node(node_t &&n);
node_idx_t new_node_list(list_ptr_t nodes, int flags=0);
node_idx_t new_node_object(int type, object_ptr_t object, int flags=0);
node_idx_t new_node_hash_map(hash_map_ptr_t nodes, int flags=0);
node_idx_t new_node_hash_set(hash_set_ptr_t nodes, int flags=0);
node_idx_t new_node_vector(vector_ptr_t nodes, int flags=0);
node_idx_t new_node_matrix(matrix_ptr_t nodes, int flags=0);
node_idx_t new_node_queue(queue_ptr_t nodes, int flags=0);
node_idx_t new_node_lazy_list(env_ptr_t env, node_idx_t lazy_fn, int flags=0);
node_idx_t new_node_native_function(native_function_t f, bool is_macro, int flags=0);
node_idx_t new_node_native_function(std::function<node_idx_t(env_ptr_t,list_ptr_t)> f, bool is_macro, int flags=0);
node_idx_t new_node_native_function(const char *name, native_function_t f, bool is_macro, int flags=0);
node_idx_t new_node_native_function(const char *name, std::function<node_idx_t(env_ptr_t,list_ptr_t)> f, bool is_macro, int flags=0);
node_idx_t new_node_bool(bool b);
node_idx_t new_node_int(long long i, int flags);
node_idx_t new_node_float(double f, int flags = 0);
node_idx_t new_node_string(const jo_string &s, int flags=0);
node_idx_t new_node_symbol(const jo_string &s, int flags=0);
node_idx_t new_node_exception(const jo_string &s, int flags=0);
node_idx_t new_node_keyword(const jo_string &s, int flags=0);
node_idx_t new_node_var(const jo_string &name, node_idx_t value, int flags=0);
node_idx_t new_node_file(FILE *fp, int flags = 0);
node_idx_t new_node_dir(void *dp, int flags = 0);
node_idx_t new_node_pointer(void *p, int flags = 0);
node_idx_t new_node_atom(node_idx_t atom, int flags = 0);

node_idx_t node_add(node_idx_t n1i, node_idx_t n2i);
node_idx_t node_mul(node_idx_t n1i, node_idx_t n2i);
void node_let(env_ptr_t env, node_idx_t n1i, node_idx_t n2i);

node_idx_t eval_node(env_ptr_t env, node_idx_t root);
node_idx_t eval_node_list(env_ptr_t env, list_ptr_t list);
node_idx_t eval_list(env_ptr_t env, list_ptr_t list, int list_flags=0);
#define list_va(...) new_list()->push_front_inplace(__VA_ARGS__)
#define eval_va(env, ...) eval_list(env, list_va(__VA_ARGS__))

vector_ptr_t vector_va(node_idx_t a);
vector_ptr_t vector_va(node_idx_t a, node_idx_t b);
vector_ptr_t vector_va(node_idx_t a, node_idx_t b, node_idx_t c);
vector_ptr_t vector_va(node_idx_t a, node_idx_t b, node_idx_t c, node_idx_t d);
vector_ptr_t vector_va(node_idx_t a, node_idx_t b, node_idx_t c, node_idx_t d, node_idx_t e);
vector_ptr_t vector_va(node_idx_t a, node_idx_t b, node_idx_t c, node_idx_t d, node_idx_t e, node_idx_t f);

void print_node(node_idx_t node, int depth = 0, bool same_line=false);
void print_node_type(node_idx_t node);
void print_node_list(list_ptr_t nodes, int depth = 0);
void print_node_vector(vector_ptr_t nodes, int depth = 0);
void print_node_map(hash_map_ptr_t nodes, int depth = 0);
void print_node_set(hash_map_ptr_t nodes, int depth = 0);

int is_whitespace(int c);
int is_num(int c);
int is_alnum(int c);
int is_separator(int c);

struct transaction_t {
	struct tx_t {
		node_idx_t old_val;
		node_idx_t new_val;
		tx_t();
		tx_t(node_idx_t o, node_idx_t n);
	};
	//typedef node_idx_t atom_idx_t;
	typedef node_idx_unsafe_t atom_idx_t;
	typedef jo_hash_map<atom_idx_t, tx_t> tx_map_t;
	tx_map_t tx_map;
	double start_time;
	int num_retries;

	transaction_t();

	node_idx_t read(atom_idx_t atom_idx);
	void write(atom_idx_t atom_idx, node_idx_t new_val);

	// return false if failed and tx must be retried
	bool commit();
};


struct env_t {
	// for iterating them all, otherwise unused.
	list_ptr_t vars;
	//hash_map_ptr_t fast_map;
	jo_hash_map<node_idx_t, node_idx_t> fast_map;
	env_ptr_t parent;

	transaction_ptr_t tx;

	env_t();
	env_t(env_ptr_t p);

	void begin_transaction();
	bool end_transaction();

	node_idx_t get(node_idx_t name) const;
	node_idx_t get(const char * name) const;

	void remove(node_idx_t name);
	void set(node_idx_t name, node_idx_t value);
	void set(const char *name, node_idx_t value);

	// sets the map only, but cannot iterate it. for dotimes and stuffs.
	void set_temp(node_idx_t name, node_idx_t value);
	void print_map(int depth = 0);
};

struct lazy_list_iterator_t {
	env_ptr_t env;
	node_idx_t cur;
	node_idx_t val;
	jo_vector<node_idx_t> next_list;
	node_idx_unsafe_t next_idx;

	lazy_list_iterator_t(const node_t *node);
	lazy_list_iterator_t(node_idx_t node_idx);

	bool done() const;
	node_idx_t next();
	node_idx_t next_fn();
	node_idx_t next_fn(long long n);
	node_idx_t nth(long long n);
	operator bool() const;

	list_ptr_t all(long long n = INT_MAX);

	// fetch the next N values, and put them into next_list
	void prefetch(long long n);
};

struct node_t {
	std::atomic<int> ref_count;
	int type;
	int flags;
	jo_string t_string;
	list_ptr_t t_list;
	object_ptr_t t_object;
	node_idx_t t_meta;
	native_func_ptr_t t_native_function;
	atomic_node_idx_t t_atom;
	env_ptr_t t_env;
	struct {
		vector_ptr_t args;
		list_ptr_t body;
		size_t fixed_args_count; // For varargs functions, number of arguments before &
	} t_func;
	// var, delay, lazy_fn, reduced
	node_idx_t t_extra;
	union {
		bool t_bool;
		// most implementations combine these as "number", but at the moment that sounds silly
		long long t_int;
		double t_float;
		FILE *t_file;
		void *t_dir;
		void *t_pointer;
		native_function_t t_nfunc_raw;
		volatile unsigned long long t_thread_id;
	};

	list_ptr_t &as_list();
	vector_ptr_t &as_vector();
	matrix_ptr_t &as_matrix();
	hash_map_ptr_t &as_hash_map();
	hash_set_ptr_t &as_hash_set();
	queue_ptr_t &as_queue();

	const vector_ptr_t &as_vector() const;
	const matrix_ptr_t &as_matrix() const;
	const hash_map_ptr_t &as_hash_map() const;
	const hash_set_ptr_t &as_hash_set() const;
	const queue_ptr_t &as_queue() const;

	node_t();

	// copy constructor
	node_t(const node_t &other);

	// move constructor
	node_t(node_t &&other);

	// move assignment operator
	node_t &operator=(node_t &&other);

	void release();

	bool is_symbol() const;
	bool is_keyword() const;
	bool is_list() const;
	bool is_vector() const;
	bool is_matrix() const;
	bool is_hash_map() const;
	bool is_hash_set() const;
	bool is_queue() const;
	bool is_lazy_list() const;
	bool is_string() const;
	bool is_func() const;
	bool is_native_func() const;
	bool is_macro() const;
	bool is_float() const;
	bool is_bool() const;
	bool is_nil() const;
	bool is_int() const;
	bool is_file() const;
	bool is_dir() const;
	bool is_pointer() const;
	bool is_atom() const;
	bool is_future() const;
	bool is_promise() const;
	bool is_record() const;

	bool is_seq() const;
	bool can_eval() const;

	// first, more?
	typedef jo_pair<node_idx_t, bool> seq_first_t;
	seq_first_t seq_first() const;
	// second
	typedef jo_pair<node_idx_t, bool> seq_second_t;
	seq_second_t seq_second() const;
	typedef jo_pair<node_idx_t, bool> seq_rest_t;
	seq_rest_t seq_rest() const;
	// first, rest, more?
	typedef jo_tuple<node_idx_t, node_idx_t, bool> seq_first_rest_t;
	seq_first_rest_t seq_first_rest() const;
	bool seq_empty() const;
	typedef jo_pair<node_idx_t, bool> seq_take_t;
	seq_take_t seq_take(size_t n) const;
	node_idx_t seq_drop(size_t n) const;
	size_t seq_size() const;
	void seq_push_back(node_idx_t x);

	bool as_bool() const;
	long long as_int() const;
	double as_float() const;
	jo_string as_string(int pretty = 0) const;

	node_idx_t deref() const;
	const char *type_name() const;
	void print() const;
};

enum jo_token_type_t {
	TOK_EOF=0,
	TOK_STRING,
	TOK_SYMBOL,
	TOK_KEYWORD,
	TOK_SEPARATOR,
};

struct jo_token_t {
	jo_token_type_t type;
	jo_string str;
	int line;
};

struct parse_state_t {
	FILE *fp = 0;
	const char *buf = 0;
	const char *buf_end = 0;
	char unget_buf[32];
	int unget_cnt = 0;
	int line_num = 1;
	int getc();
	void ungetc(int c);
};

// Generic iterator...
struct seq_iterator_t {
	int type;
	node_idx_t val;
	bool is_done;
	list_t::iterator it;
	vector_t::iterator vit;
	hash_map_t::iterator mit;
	hash_set_t::iterator hsit;
	lazy_list_iterator_t lit;

	seq_iterator_t(node_idx_t node_idx);
	// copy
	seq_iterator_t(const seq_iterator_t &other);

	bool done() const;
	node_idx_t next();
	node_idx_t nth(long long n);
	operator bool() const;
	list_ptr_t all();
	void prefetch(long long n);
};

template<typename F>
static inline bool seq_iterate(node_idx_t seq, F f){
	node_t *n = get_node(seq);
	if(n->type == NODE_LIST) {
		for(list_t::iterator i(n->t_list); i; i++) {
			if(!f(*i)) break;
		}
		return true;
	} else if(n->type == NODE_VECTOR) {
		for(vector_t::iterator i = n->as_vector()->begin(); i; i++) {
			if(!f(*i)) break;
		}
		return true;
	} else if(n->type == NODE_HASH_MAP || n->type == NODE_RECORD) {
		for(hash_map_t::iterator i = n->as_hash_map()->begin(); i; i++) {
			if(!f(new_node_vector(vector_va(i->first, i->second)))) break;
		}
		return true;
	} else if(n->type == NODE_HASH_SET) {
		for(hash_set_t::iterator i = n->as_hash_set()->begin(); i; i++) {
			if(!f(i->first)) break;
		}
		return true;
	} else if(n->type == NODE_LAZY_LIST) {
		lazy_list_iterator_t lit(seq);
		for(;!lit.done();lit.next()) {
			if(!f(lit.val)) break;
		}
		return true;
	} else if(n->type == NODE_STRING) {
		auto it = n->t_string.c_str();
		for(;*it;it++) {
			if(!f(new_node_int(*it, NODE_FLAG_CHAR))) break;
		}
		return true;
	}
	return false;
}

bool node_sym_eq(node_idx_unsafe_t n1i, node_idx_unsafe_t n2i);
bool node_eq(node_idx_t n1i, node_idx_t n2i);
bool node_neq(node_idx_t n1i, node_idx_t n2i);

node_idx_t native_do(env_ptr_t env, list_ptr_t args);

// (doall coll)
// (doall n coll)
// When lazy sequences are produced via functions that have side
// effects, any effects other than those needed to produce the first
// element in the seq do not occur until the seq is consumed. doall can
// be used to force any effects. Walks through the successive nexts of
// the seq, retains the head and returns it, thus causing the entire
// seq to reside in memory at one time.
node_idx_t native_doall(env_ptr_t env, list_ptr_t args);
// (doall-vec coll)
// (doall-vec n coll)
// When lazy sequences are produced via functions that have side
// effects, any effects other than those needed to produce the first
// element in the seq do not occur until the seq is consumed. doall can
// be used to force any effects. Walks through the successive nexts of
// the seq, retains the head and returns it, thus causing the entire
// seq to reside in memory at one time.
node_idx_t native_doall_vec(env_ptr_t env, list_ptr_t args);

node_idx_t native_fn(env_ptr_t env, list_ptr_t args);
