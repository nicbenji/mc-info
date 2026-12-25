internal Arena arena_init(U64 reserve_size, U64 commit_size)
{
    Arena result = {0};
    U64 aligned_reserve_size = align_up_pow2(reserve_size, page_size);
    U64 aligned_commit_size = align_up_pow2(commit_size, page_size);
    Assert(aligned_commit_size <= aligned_reserve_size);

    result.base = mem_reserve(aligned_reserve_size);
    mem_commit(result.base, aligned_commit_size);

    Assert(result.base != 0);

    result.reserve_size = aligned_reserve_size;
    result.commit_size = aligned_commit_size;
    AsanPoisonMemoryRegion(result.base, result.commit_size);
    return result;
}

internal void arena_free(Arena *arena)
{
    AsanUnpoisonMemoryRegion(arena->base, arena->commit_size);
    mem_free(arena->base, arena->reserve_size);
}

internal void *arena_push(Arena *arena, U64 size, U64 align, B32 zero)
{
    U64 prev_pos_aligned = align_up_pow2(arena->pos, align);
    AssertAlways(size <= UINT64_MAX - prev_pos_aligned);

    U64 new_pos = prev_pos_aligned + size;
    Assert(new_pos <= arena->reserve_size);

    if (new_pos > arena->commit_size) {
        U64 aligned_commit_size = align_up_pow2(new_pos, page_size);
        U64 new_commit_size = ClampTop(aligned_commit_size, arena->reserve_size);
        U64 prev_commit_size = arena->commit_size;

        U64 committed_region_size = new_commit_size - prev_commit_size;
        void *next_page_start = arena->base + prev_commit_size;
        mem_commit(next_page_start, committed_region_size);

        arena->commit_size = new_commit_size;
        AsanPoisonMemoryRegion(next_page_start, committed_region_size);
    }

    Assert(new_pos <= arena->commit_size);

    void *result = arena->base + prev_pos_aligned;
    arena->pos = new_pos;
    AsanUnpoisonMemoryRegion(result, size);
    if (zero) {
        MemZero(result, size);
    }
    return result;
}

internal void arena_pop_to(Arena *arena, U64 pos)
{
    U64 clamped_pos = ClampTop(pos, arena->pos);
    AsanPoisonMemoryRegion(arena->base + clamped_pos, arena->pos - clamped_pos);
    arena->pos = clamped_pos;
}

internal void arena_pop(Arena *arena, U64 amount)
{
    U64 new_pos = arena->pos;
    if (new_pos >= amount) {
        new_pos -= amount;
    }
    arena_pop_to(arena, new_pos);
}

internal void arena_clear(Arena *arena)
{
    arena_pop_to(arena, 0);
}

internal TempArena arena_temp_begin(Arena *arena)
{
    TempArena result = {0};
    result.arena = arena;
    result.prev_pos = arena->pos;
    return result;
}

internal void arena_temp_end(TempArena temp)
{
    arena_pop_to(temp.arena, temp.prev_pos);
}

