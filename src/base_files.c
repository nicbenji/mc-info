internal File file_zero(void)
{
    File result = {0};
    return result;
}

internal B32 file_equals(File a, File b)
{
    B32 result = MemEqualsStruct(&a, &b, sizeof(a));
    return result;
}

internal Str8View file_read_all(Arena *arena, Str8View file_path)
{
    Str8View result = str8v_zero();
    File f = file_open(file_path, FileFlag_Read);
    if (file_equals(f, file_zero())) {
        return result;
    }

    U64 file_size = file_get_size(f);
    result.len = file_size;
    result.begin = arena_push_no_zero(arena, U8, file_size);
    U64 read_result = file_read(f, 0, file_size, result.begin);
    if (read_result < file_size) {
        arena_pop(arena, file_size - read_result);
        result.len = read_result;
    }

    file_close(f);
    return result;
}
