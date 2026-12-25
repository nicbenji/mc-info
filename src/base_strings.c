internal Str8View str8v_zero(void)
{
    Str8View result = {0};
    return result;
}

internal Str8View str8v_from_cstr(const char *cstr)
{
    Str8View result = { (U8 *)cstr, cstr8_len((U8 *)cstr) };
    return result;
}

internal Str8View str8v_copy(Arena *arena, Str8View str)
{
    Str8View result = str8v_zero();

    result.len = str.len;
    result.begin = arena_push_no_zero(arena, U8, str.len + 1);
    MemCopy(result.begin, str.begin, str.len);
    result.begin[str.len] = '\0';
    return result;
}

internal B32 str8v_equals(Str8View a, Str8View b)
{
    if (a.len != b.len) return false;
    if (a.len == 0) return true;

    B32 result = MemEquals(a.begin, b.begin, a.len);
    return result;
}

internal U64 cstr8_len(U8 *cstr)
{
    U64 len = 0;
    U8 *ptr = cstr;
    for (; *ptr != '\0'; ++ptr) {
        ++len;
    }
    return len;
}

