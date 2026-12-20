#pragma once

#include "jo_clojure_persistent.h"

#ifdef DEBUG
#define debugf printf
#endif

#ifndef debugf
#define debugf sizeof
#endif

#define warnf printf
#ifndef warnf
#define warnf sizeof
#endif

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


struct node_t;
struct lazy_list_iterator_t;

typedef jo_shared_ptr_t<jo_object> object_ptr_t;

struct transaction_t;
typedef jo_alloc_t<transaction_t> transaction_alloc_t;
transaction_alloc_t transaction_alloc;
typedef jo_shared_ptr_t<transaction_t> transaction_ptr_t;
static transaction_ptr_t new_transaction();

struct env_t;
typedef jo_alloc_t<env_t> env_alloc_t;
env_alloc_t env_alloc;
typedef jo_shared_ptr_t<env_t> env_ptr_t;
static env_ptr_t new_env(env_ptr_t parent);