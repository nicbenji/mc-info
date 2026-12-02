internal B32 arena_init(Arena *arena, U64 reserve_size, U64 commit_size)
{
    U64 aligned_reserve_size = align_up_pow2(reserve_size, page_size);
    U64 aligned_commit_size = align_up_pow2(commit_size, page_size);
    assert(aligned_commit_size <= aligned_reserve_size);

    // TODO: how to handle allocation failure?
    arena->base = mem_reserve(aligned_reserve_size);
    mem_commit(arena->base, aligned_commit_size);

    if (arena->base == 0) {
        return false;
    }

    arena->reserve_size = aligned_reserve_size;
    arena->commit_size = aligned_commit_size;
    return true;
}

internal void arena_free(Arena *arena)
{
    mem_free(arena->base, arena->reserve_size);
}

internal void *arena_push(Arena *arena, U64 size, U64 align, B32 zero)
{
    U64 prev_pos_aligned = align_up_pow2(arena->pos, align);
    U64 new_pos = prev_pos_aligned + size;

    if (new_pos > arena->reserve_size) {
        return 0;
    }
    if (new_pos > arena->commit_size) {
        U64 new_commit_size = align_up_pow2(new_pos, page_size);
        U64 prev_commit_size = arena->commit_size;

        void *next_page_start = arena->base + prev_commit_size;
        if (!mem_commit(next_page_start, new_commit_size - prev_commit_size)) {
            return 0;
        }

        arena->commit_size = new_commit_size;
    }

    void *result = arena->base + prev_pos_aligned;
    if (zero) {
        mem_zero(result, size);
    }
    arena->pos = new_pos;
    return result;
}

internal void arena_clear(Arena *arena)
{
    arena->pos = 0;
}

