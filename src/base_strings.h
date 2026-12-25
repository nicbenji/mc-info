#ifndef BASE_STRINGS_H_
#define BASE_STRINGS_H_

typedef struct Str8View Str8View;
struct Str8View {
    U8 *begin;
    U64 len;
};

// NOTE:(nb) print with "%.*s"
#define Str8vVargs(str8) (int)((str8).len), (str8).begin

internal Str8View str8v_zero(void);
internal Str8View str8v_from_cstr(const char *cstr);

// NOTE:(nb) returns a '\0'-terminated string view into the copy
internal Str8View str8v_copy(Arena *arena, Str8View str);
internal B32 str8v_equals(Str8View a, Str8View b);

internal U64 cstr8_len(U8 *cstr);

#endif // BASE_STRINGS_H_
