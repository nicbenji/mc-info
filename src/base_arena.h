typedef struct Arena Arena;
struct Arena {
    U8 *base;
    U64 pos;
    U64 commit_size;
    U64 reserve_size;
};

internal inline B32 is_pow_of_2(U64 x) {
    B32 result = (x & (x-1)) == 0;
    return result;
}

internal inline U64 align_up_pow2(U64 x, U64 align)
{
    assert(is_pow_of_2(align));
    U64 result = (x + (align - 1)) & ~(align - 1);
    return result;
}

// NOTE: should be a factor of 8 if using ASan
#define ARENA_DEFAULT_ALIGN 8

internal B32 arena_init(Arena *arena, U64 reserve_size, U64 commit_size);
internal void arena_free(Arena *arena);

internal void *arena_push(Arena *arena, U64 size, U64 align, B32 zero);
#define arena_push_arr(arena, T, count) arena_push(arena, sizeof(T) * (count), ARENA_DEFAULT_ALIGN, false);
#define arena_push_arr_zero(arena, T, count) arena_push(arena, sizeof(T) * (count), ARENA_DEFAULT_ALIGN, true);

internal void arena_clear(Arena *arena);
