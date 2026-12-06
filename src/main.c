#include "base_inc.h"
#include "base_inc.c"

typedef struct Str8View Str8View;
struct Str8View {
    U8 *begin;
    U64 len;
};

typedef struct CmdLine CmdLine;
struct CmdLine {
    Str8View *first;
    U64 count;
    U64 capacity;
};

// TODO: da_init ?? mem alloc + custom capacity
// TODO: finish da_append
// NOTE:(nb) explicit parameter names
#define da_append_ex(arena, da, first, count, capacity) \
do { \
    if ((da)->count == (da)->capacity) { \
        (da)->capacity *= 2; \
    } \
} while (0)

#define da_append(arena, da) da_append_ex(arena, da, first, count, capacity)

internal U64 cstr8_len(U8 *cstr)
{
    U64 len = 0;
    U8 *ptr = cstr;
    for (; *ptr != '\0'; ++ptr) {
        ++len;
    }
    return len;
}

internal Str8View str8v_from_cstr(const char *cstr)
{
    Str8View result = { (U8 *)cstr, cstr8_len((U8 *)cstr) };
    return result;
}

int main(int argc, char **argv)
{
    page_size = sys_get_page_size();
    CmdLine cmd_line = {0};
    Arena cmd_arena = {0};
    B32 success = arena_init(&cmd_arena, KiB(64), MiB(64));
    Assert(success);

    if (argc > 1) {
        for (int i = 1; i < argc; ++i) {
            Str8View str8 = str8v_from_cstr(argv[i]);
            da_append(&cmd_arena, &cmd_line);
        }
    }

    arena_free(&cmd_arena);
}
