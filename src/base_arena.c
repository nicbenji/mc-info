internal B32 arena_init(Arena *arena, U64 reserve_size, U64 commit_size)
{
    U64 aligned_reserve_size = align_up_pow2(reserve_size, page_size);
    U64 aligned_commit_size = align_up_pow2(commit_size, page_size);
    Assert(aligned_commit_size <= aligned_reserve_size);

    arena->base = mem_reserve(aligned_reserve_size);
    mem_commit(arena->base, aligned_commit_size);

    if (arena->base == 0) {
        return false;
    }

    arena->reserve_size = aligned_reserve_size;
    arena->commit_size = aligned_commit_size;
    AsanPoisonMemoryRegion(arena->base, arena->commit_size);
    return true;
}

internal void arena_free(Arena *arena)
{
    AsanUnpoisonMemoryRegion(arena->base, arena->commit_size);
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
        U64 aligned_commit_size = align_up_pow2(new_pos, page_size);
        U64 new_commit_size = ClampTop(aligned_commit_size, arena->reserve_size);
        U64 prev_commit_size = arena->commit_size;

        U64 committed_region_size = new_commit_size - prev_commit_size;
        void *next_page_start = arena->base + prev_commit_size;
        if (!mem_commit(next_page_start, committed_region_size)) {
            return 0;
        }

        arena->commit_size = new_commit_size;
        AsanPoisonMemoryRegion(next_page_start, committed_region_size);
    }

    // TODO: could actually be the case cause of clamping -> maybe return NULL instead?
    Assert(new_pos <= arena->commit_size);

    void *result = arena->base + prev_pos_aligned;
    arena->pos = new_pos;
    AsanUnpoisonMemoryRegion(result, size);
    if (zero) {
        mem_zero(result, size);
    }
    return result;
}

internal void arena_clear(Arena *arena)
{
    AsanPoisonMemoryRegion(arena->base, arena->commit_size);
    arena->pos = 0;
}

