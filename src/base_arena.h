typedef struct Arena Arena;
struct Arena {
    U8 *base;
    U64 pos;
    U64 commit_size;
    U64 reserve_size;
};

internal inline U64 align_up_pow2(U64 x, U64 align)
{
    U64 result = (x + (align - 1)) & ~(align - 1);
    return result;
}

internal B32 arena_init(Arena *arena, U64 reserve_size, U64 commit_size);
internal void arena_free(Arena *arena);

internal void *arena_push(Arena *arena, U64 size, U64 align, B32 zero);
#define arena_push_arr(arena, T, count) arena_push(arena, sizeof(T) * (count), 8, false);
#define arena_push_arr_zero(arena, T, count) arena_push(arena, sizeof(T) * (count), 8, true);

internal void arena_clear(Arena *arena);
