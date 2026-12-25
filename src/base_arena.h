#ifndef BASE_ARENA_H_
#define BASE_ARENA_H_

typedef struct Arena Arena;
struct Arena {
    U8 *base;
    U64 pos;
    U64 commit_size;
    U64 reserve_size;
};

typedef struct TempArena TempArena;
struct TempArena {
    Arena *arena;
    U64 prev_pos;
};

internal inline B32 is_pow_of_2(U64 x) {
    B32 result = (x & (x-1)) == 0;
    return result;
}

internal inline U64 align_up_pow2(U64 x, U64 align)
{
    Assert(is_pow_of_2(align));
    Assert(x <= UINT64_MAX - (align - 1));
    U64 result = (x + (align - 1)) & ~(align - 1);
    return result;
}

// NOTE:(nb) should be a factor of 8 if using ASan
#define ARENA_DEFAULT_ALIGN 8

internal Arena arena_init(U64 reserve_size, U64 commit_size);
internal void arena_free(Arena *arena);

internal void *arena_push(Arena *arena, U64 size, U64 align, B32 zero);
#define arena_push_no_zero(arena, T, count) (T *)arena_push(arena, sizeof(T) * (count), ARENA_DEFAULT_ALIGN, false);
#define arena_push_zero(arena, T, count) (T *)arena_push(arena, sizeof(T) * (count), ARENA_DEFAULT_ALIGN, true);

internal void arena_pop_to(Arena *arena, U64 pos);
internal void arena_pop(Arena *arena, U64 amount);
internal void arena_clear(Arena *arena);

internal TempArena arena_temp_begin(Arena *arena);
internal void arena_temp_end(TempArena temp);

#endif // BASE_ARENA_H
