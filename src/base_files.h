#ifndef BASE_FILES_H_
#define BASE_FILES_H_

typedef struct File File;
struct File {
    U64 handle; // NOTE: (nb) cast to platform specific type
};

internal File file_zero(void);
internal B32 file_equals(File a, File b);

enum FileFlag {
    FileFlag_Read = (1<<0),
    FileFlag_Write = (1<<1),
    FileFlag_Append = (1<<2),
};
typedef enum FileFlag FileFlag;

internal Str8View file_read_all(Arena *arena, Str8View file_path);

// per OS impl:

internal File file_open(Str8View file_path, FileFlag flags);
internal void file_close(File f);

// NOTE:(nb) file size in bytes
internal U64 file_get_size(File f);

internal U64 file_read(File f, U64 start, U64 end, void *buf);

#endif // BASE_FILES_H_
