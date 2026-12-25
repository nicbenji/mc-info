#include "base_inc.h"
#include "base_inc.c"
#include <stdio.h>

#define da_init(arena, da, T, initial_capacity) do { \
    Assert(initial_capacity > 0); \
    (da)->count = 0; \
    (da)->capacity = (initial_capacity); \
    (da)->data = arena_push_zero(arena, T, (da)->capacity); \
} while (0)

#define da_append(arena, da, T, item) do { \
    Assert((da)->capacity > 0); \
    if ((da)->count >= (da)->capacity) { \
        (da)->capacity *= 2; \
        (da)->data = arena_push_zero(arena, T, (da)->capacity); \
    } \
    (da)->data[(da)->count++] = (item); \
} while (0)

int main(int argc, char **argv)
{
    sys_set_page_size();
    ThreadContext *main_thread_ctx = thread_ctx_alloc();
    thread_ctx_set(main_thread_ctx);

    Arena cli_arena = arena_init(MiB(64), KiB(64));

    Str8View *cli_args = arena_push_no_zero(&cli_arena, Str8View, (U64)(argc - 1));

    if (argc > 1) {
        for (int i = 1; i < argc; ++i) {
            Str8View arg = str8v_from_cstr(argv[i]);
            cli_args[i - 1] = arg;
            printf("%.*s\n", Str8vVargs(cli_args[i - 1]));
        }
    }

    // TODO: validate amount of args/full-fledged cmd line parser?
    Str8View source_code = file_read_all(&cli_arena, cli_args[0]);
    if (str8v_equals(source_code, str8v_zero())) {
        printf("Could not read file or file is empty.\n");
    }
    printf("%.*s\n", Str8vVargs(source_code));
    // MC_Program program = mc_parse(source_code);

    arena_free(&cli_arena);
}
