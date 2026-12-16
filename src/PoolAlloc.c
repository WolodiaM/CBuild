//! License: `GPL-3.0-or-later`.
#include "PoolAlloc.h"
#include "LL.h"
#include "Log.h"
#ifdef CBUILD_TRACE_PA
	#define pool_alloc_trace(...) cbuild_log_trace(__VA_ARGS__)
#else
	#define pool_alloc_trace(...)
#endif // TRACE_PA
void cbuild_pool_alloc_add_chunk(cbuild_pool_alloc_t* a) {
	size_t chunk_in_bytes = a->object_size * a->num_objects_per_chunk;
	// If 'a->base == NULL' new linked list would be allocated
	// If 'a->base == <ptr>' then new element would be appended after tail.
	struct cbuild_pool_alloc_block_t* ab = cbuild_ll_new_sized(&a->blocks,
		a->blocks.tail, chunk_in_bytes + 2*sizeof(void*));
	a->blocks.tail = ab;
	if (a->blocks.head == NULL) a->blocks.head = ab;
	for (size_t i = 0; i < a->num_objects_per_chunk; i++) {
		a->object_init(ab + i * a->object_size);
	}
	size_t prev_meta_in_bytes = ((a->num_objects_per_chunk * a->num_chunks) + 7) / 8;
	size_t meta_in_bytes = ((a->num_objects_per_chunk * (a->num_chunks + 1)) + 7) / 8;
	uint8_t* meta = __CBUILD_MALLOC(meta_in_bytes);
	memset(meta, 0, meta_in_bytes);
	memcpy(meta, a->allocated, prev_meta_in_bytes);
	free(a->allocated);
	a->allocated = meta;
	pool_alloc_trace(
		"PA[%p]: allocating new chunk at alloc_base=%p, meta_size=%zu with index %zu.",
		a, ab, meta_in_bytes, a->num_chunks);
	a->num_chunks++;
}
cbuild_pool_alloc_t cbuild_pool_alloc_new(size_t object_size, size_t num_objects_per_chunk,
	cbuild_pool_alloc_object_init_t object_init, cbuild_pool_alloc_object_reset_t object_reset) {
	cbuild_pool_alloc_t ret = {0};
	ret.object_size = object_size;
	ret.num_objects_per_chunk = num_objects_per_chunk;
	ret.object_init = object_init;
	ret.object_reset = object_reset;
	cbuild_pool_alloc_add_chunk(&ret);
	ret.ptr = ret.num_objects_per_chunk;
	pool_alloc_trace(
		"PA: creating new allocator with object_size=%zu, num_objects_per_chunk=%zu",
		ret.object_size, ret.num_objects_per_chunk);
	return ret;
}
bool cbuild_pool_alloc_is_free(cbuild_pool_alloc_t* a, size_t idx) {
	size_t meta_byte = idx >> 3; // 2**3 == 8
	size_t meta_bit = idx & 0x7; // 0b111 == 0x7
	pool_alloc_trace(
		"PA[%p]: reading meta for object %zu in byte %zu in bit %zu",
		a, idx, meta_byte, meta_bit);
	return (a->allocated[meta_byte] & (1 << meta_bit)) == 0;
}
void cbuild_pool_alloc_set_meta(cbuild_pool_alloc_t* a, size_t idx, bool val) {
	size_t meta_byte = idx >> 3; // 2**3 == 8
	size_t meta_bit = idx & 0x7; // 0b111 == 0x7
	uint8_t mask = (uint8_t)(1 << meta_bit);
	if (val) {
		a->allocated[meta_byte] |= mask;
	} else {
		a->allocated[meta_byte] &= ~mask;
	}
	pool_alloc_trace(
		"PA[%p]: setting meta for object %zu in byte %zu in bit %zu to value %s.",
		a, idx, meta_byte, meta_bit, val ? "true" : "false");
}
void* cbuild_pool_alloc_malloc(cbuild_pool_alloc_t* a) {
	pool_alloc_trace("PA[%p]: requesting new object.", a);
	size_t old_ptr = a->ptr;
	do {
		a->ptr++;
		if (a->ptr >= a->num_chunks * a->num_objects_per_chunk) a->ptr = 0;
		if (old_ptr == a->ptr) {
			cbuild_pool_alloc_add_chunk(a);
			// And now it loops until it finds new chunk and finally can allocate.
		}
	} while (!cbuild_pool_alloc_is_free(a, a->ptr));
	cbuild_pool_alloc_set_meta(a, a->ptr, true);
	size_t chunk = a->ptr / a->num_objects_per_chunk;
	size_t block = a->ptr % a->num_objects_per_chunk;
	pool_alloc_trace("PA[%p]: allocating new object at index %zu.", a, a->ptr);
	return cbuild_ll_get(&a->blocks, chunk)->value + block * a->object_size;
}
size_t cbuild_pool_alloc_ptr_to_idx(cbuild_pool_alloc_t* a, void* ptr) {
	struct cbuild_pool_alloc_block_t* rb = a->blocks.head;
	size_t idx_prefix = 0;
	while (rb != NULL) {
		size_t idx = (size_t)((uint8_t*)ptr - rb->value) / a->object_size;
		if (idx < a->num_objects_per_chunk) return idx_prefix + idx;
		rb = rb->next;
		idx_prefix += a->num_objects_per_chunk;
	}
	return a->num_chunks * a->num_objects_per_chunk;
}
void cbuild_pool_alloc_free(cbuild_pool_alloc_t* a, void* ptr) {
	pool_alloc_trace("PA[%p]: freeing object %p.", a, ptr);
	a->object_reset(ptr);
	size_t idx = cbuild_pool_alloc_ptr_to_idx(a, ptr);
	pool_alloc_trace("PA[%p]: freeing object at index %zu.", a, idx);
	cbuild_pool_alloc_set_meta(a, idx, false);
}
void cbuild_pool_alloc_nop(void* obj) {
	CBUILD_UNUSED(obj);
}
void cbuild_pool_alloc_reset(cbuild_pool_alloc_t* a) {
	free(a->allocated);
	cbuild_ll_clean(&a->blocks);
	a->ptr = 0;
	a->num_chunks = 0;
}
