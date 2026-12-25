#ifndef BASE_THREAD_CONTEXT_
#define BASE_THREAD_CONTEXT_

typedef struct ThreadContext ThreadContext;
struct ThreadContext {
    Arena scratch_arenas[2];
};

internal ThreadContext *thread_ctx_alloc(void);
internal void thread_ctx_free(ThreadContext *thread_ctx);

// NOTE:(nb) for better readability
internal ThreadContext *thread_ctx_get(void);
internal void thread_ctx_set(ThreadContext *thread_ctx);

// NOTE:(nb) 2 scratch arenas are enough because with the way TempArena works you can use them in a LIFO way
// you just alternate between the 2 scratch arenas
internal Arena *thread_ctx_get_scratch(Arena **conflicts, U64 conflict_count);
#define thread_ctx_scratch_begin(conflicts, count) \
    arena_temp_begin(thread_ctx_get_scratch(conflicts, count))
#define thread_ctx_scratch_end(scratch_arena) \
    arena_temp_end(scratch_arena)


#endif // BASE_THREAD_CONTEXT_
