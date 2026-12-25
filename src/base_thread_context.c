thread_local ThreadContext *thread_ctx_thread_local;

internal ThreadContext *thread_ctx_alloc(void)
{
    Arena scratch0 = arena_init(MiB(64), KiB(64));
    Arena scratch1 = arena_init(MiB(64), KiB(64));

    ThreadContext *thread_ctx = arena_push_no_zero(&scratch0, ThreadContext, 1);
    thread_ctx->scratch_arenas[0] = scratch0;
    thread_ctx->scratch_arenas[1] = scratch1;

    return thread_ctx;
}

internal void thread_ctx_free(ThreadContext *thread_ctx)
{
    // NOTE:(nb) free scratch1 first because thread_ctx is allocated on scratch0
    arena_free(&thread_ctx->scratch_arenas[1]);
    arena_free(&thread_ctx->scratch_arenas[0]);
}

internal ThreadContext *thread_ctx_get(void)
{
    return thread_ctx_thread_local;
}

internal void thread_ctx_set(ThreadContext *thread_ctx)
{
    thread_ctx_thread_local = thread_ctx;
}

internal Arena *thread_ctx_get_scratch(Arena **conflicts, U64 conflict_count)
{
    Arena *result = 0;
    ThreadContext *thread_ctx = thread_ctx_get();

    for (U64 i = 0; i < ArrayCount(thread_ctx->scratch_arenas); ++i) {
        Arena *scratch = &thread_ctx->scratch_arenas[i];
        B32 has_conflict = false;
        for (U64 j = 0; j < conflict_count; ++j) {
            if (scratch == conflicts[j]) {
                has_conflict = true;
                break;
            }
        }

        if (!has_conflict) {
            result = scratch;
            break;
        }
    }
    return result;
}
