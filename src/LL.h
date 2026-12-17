#pragma once // For LSP 
//! Linked list.
//!
//! License: `GPL-3.0-or-later`.
//!
//! Linked list consists of a two structures:
//! 1. Node:
//! ```c
//! struct ll_node_t {
//!     int value;
//!     void* next;
//!     void* prev;
//! }
//! ```
//!
//! 2. List itself:
//! ```c
//! struct LL {
//!     ll_node_t* head;
//!     ll_node_t* tail;
//!     cbuild_malloc_fn_t malloc; // Can be NULL
//!     cbuild_free_fn_t free;     // Can be NULL
//!     void* alloc_ctx;           // Can be NULL
//! }
//! ```

#include "Common.h"
#include "Allocator.h"

/// Few fields which are related to allocator and are required in linked list.
#define cbuild_ll_define_alloc() \
	cbuild_malloc_fn_t malloc;     \
	cbuild_free_fn_t free;         \
	void* alloc_ctx

/// Allocate new node in linked list. Size is user-controlled.
/// Node would be put after [p:elem:typeof(ll->head)] and linked with it.
///
/// * [pl:ll:cbuild_ll_t*] Linked list object.
/// * [pl:elem:typeof(ll->head)] Element after which new node should be inserted.
/// * [pl:size:size_t] Size of an element
///
/// [r:typeof(ll->head)] New node.
#define cbuild_ll_new_sized(ll, elem, size)                                 \
	({                                                                        \
		typeof((ll)->head) __cbuild_ll_new_node = NULL;                         \
		if ((ll)->malloc == NULL) __cbuild_ll_new_node = __CBUILD_MALLOC(size); \
		else __cbuild_ll_new_node = (ll)->malloc((ll)->alloc_ctx, size);        \
		if ((elem) != NULL) (elem)->next = __cbuild_ll_new_node;                \
		__cbuild_ll_new_node->prev = (elem);                                    \
		__cbuild_ll_new_node->next = NULL;                                      \
		__cbuild_ll_new_node;                                                   \
	})
/// Allocate new node in linked list
/// Node would be put after [p:elem:typeof(ll->head)] and linked with it.
///
/// * [pl:ll:cbuild_ll_t*] Linked list object.
/// * [pl:elem:typeof(ll->head)] Element after which new node should be inserted.
///
/// [r:typeof(ll->head)] New node.
#define cbuild_ll_new(ll, elem)                                                  \
	({                                                                             \
		typeof((ll)->head) __cbuild_ll_new_node = NULL;                              \
		if ((ll)->malloc == NULL) {                                                  \
			__cbuild_ll_new_node = __CBUILD_MALLOC(sizeof(*(ll)->head));               \
		} else {                                                                     \
			__cbuild_ll_new_node = (ll)->malloc((ll)->alloc_ctx, sizeof(*(ll)->head)); \
		}                                                                            \
		if ((elem) != NULL) (elem)->next = __cbuild_ll_new_node;                     \
		__cbuild_ll_new_node->prev = (elem);                                         \
		__cbuild_ll_new_node->next = NULL;                                           \
		__cbuild_ll_new_node;                                                        \
	})
#define cbuild_ll_append(ll, val)                                          \
	do {                                                                     \
		typeof((ll)->head) __cbuild_ll_node = cbuild_ll_new((ll), (ll)->tail); \
		(ll)->tail = __cbuild_ll_node;                                         \
		if ((ll)->head == NULL) (ll)->head = __cbuild_ll_node;                 \
		__cbuild_ll_node->value = (val);                                       \
	} while (0)
/// Remove element from linked list.
///
/// * [pl:ll:cbuild_ll_t*] Linked list object.
/// * [pl:elem:typeof(ll->head)] Element after which new node should be inserted.
#define cbuild_ll_remove(ll, elem)                       \
	do {                                                   \
		typeof((ll)->head) __cbuild_ll_prev = (elem)->prev;  \
		typeof((ll)->head) __cbuild_ll_next = (elem)->next;  \
		if ((elem) == (ll)->head) (ll)->head = (elem)->next; \
		if ((elem) == (ll)->tail) (ll)->tail = (elem)->prev; \
		if (__cbuild_ll_next != NULL) {                      \
			__cbuild_ll_next->prev = __cbuild_ll_prev;         \
		}                                                    \
		if (__cbuild_ll_prev != NULL) {                      \
			__cbuild_ll_prev->next = __cbuild_ll_next;         \
		}                                                    \
		if ((ll)->free == NULL) free(elem);                  \
		else (ll)->free((ll)->alloc_ctx, (elem));            \
	} while (0)
/// Free linked list
///
/// * [pl:ll:cbuild_ll_t*] Linked list object.
#define cbuild_ll_clean(ll)                           \
	do {                                                \
		if ((ll)->head == NULL) break;                    \
		typeof((ll)->head) __cbuild_ll_node;              \
		while ((ll)->head->next != NULL) {                \
			__cbuild_ll_node = (ll)->head->next;            \
			if ((ll)->free == NULL) free((ll)->head);       \
			else (ll)->free((ll)->alloc_ctx, (ll)->head);   \
			(ll)->head = __cbuild_ll_node;                  \
		}                                                 \
		if ((ll)->free == NULL) free((ll)->head);         \
		else (ll)->free((ll)->alloc_ctx, (ll)->head);     \
		(ll)->head = NULL;                                \
		(ll)->tail = NULL;                                \
	} while (0)
/// Get element from linked list using an index.
///
/// * [pl:ll:cbuild_ll_t*] Linked list object.
/// * [pl:idx:size_t] Element index.
///
/// [r:typeof(ll->head)] Node.
#define cbuild_ll_get(ll, idx)                                    \
	({                                                              \
		typeof((ll)->head) __cbuild_ll_ret = (ll)->head;              \
		for (size_t __cbuild_ll_i = 0; __cbuild_ll_i < (size_t)(idx); \
			__cbuild_ll_i++) {                                          \
			__cbuild_ll_ret = __cbuild_ll_ret->next;                    \
			if (__cbuild_ll_ret == NULL) break;                         \
		}                                                             \
		__cbuild_ll_ret;                                              \
	})
/// Iterate over a linked list
///
/// * [pl:ll:cbuild_ll_t*] Linked list object.
/// * [pl:node:name] Name of variable that will be used as iterator. Will have type `typeof(ll->head)`{.c}.
#define cbuild_ll_foreach(ll, node) \
	for (typeof((ll)->head) node = (ll)->head; node != NULL; node = node->next)
