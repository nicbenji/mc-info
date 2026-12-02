#include <stdint.h>
#include <assert.h>

#define internal static
#define local_persist static
#define global static

typedef void VoidProc(void);

typedef uint8_t U8;
typedef uint16_t U16;
typedef uint32_t U32;
typedef uint64_t U64;
typedef int8_t I8;
typedef int16_t I16;
typedef int32_t I32;
typedef int64_t I64;

typedef I8 B8;
typedef I16 B16;
typedef I32 B32;
typedef I64 B64;

typedef float F32;
typedef double F64;

#define true 1
#define false 0

global U64 page_size;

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
    assert(success);

    if (argc > 1) {
        for (int i = 1; i < argc; ++i) {
            Str8View str8 = str8v_from_cstr(argv[i]);
            da_append(&cmd_arena, &cmd_line);
        }
    }

    arena_free(&cmd_arena);
}
