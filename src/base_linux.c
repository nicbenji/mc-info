#include "base_files.h"

#include <sys/mman.h>
#include <sys/stat.h>

#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

internal void sys_set_page_size(void)
{
    page_size = (U64)sysconf(_SC_PAGESIZE);
}

internal void *mem_reserve(U64 size)
{
    void *result = mmap(0, size, PROT_NONE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
    if (result == MAP_FAILED) {
        result = 0;
    }
    return result;
}

internal B32 mem_commit(void *ptr, U64 size)
{
    mprotect(ptr, size, PROT_READ|PROT_WRITE);
    return 1;
}

internal void mem_decommit(void *ptr, U64 size)
{
    madvise(ptr, size, MADV_DONTNEED);
    mprotect(ptr, size, PROT_NONE);
}

internal void mem_free(void *ptr, U64 size)
{
    munmap(ptr, size);
}

internal File file_open(Str8View file_path, FileFlag flags)
{
    // TODO: file append
    int open_flags = O_CLOEXEC;
    if ((flags & FileFlag_Read) && (flags & FileFlag_Write)) {
        open_flags |= (O_RDWR | O_CREAT);
    } else if (flags & FileFlag_Read) {
        open_flags |= O_RDONLY;
    } else if (flags & FileFlag_Write) {
        open_flags |= (O_WRONLY | O_CREAT);
    }
    int created_file_permissions = S_IRUSR|S_IWUSR|S_IRGRP|S_IROTH;

    TempArena scratch = thread_ctx_scratch_begin(0, 0);
    Str8View path_copy = str8v_copy(scratch.arena, file_path);
    int fd = open((char *)path_copy.begin, open_flags, created_file_permissions);

    File result = file_zero();
    if (fd != -1) {
        result.handle = (U64)fd;
    }
    thread_ctx_scratch_end(scratch);
    return result;
}

internal void file_close(File f)
{
    int fd = f.handle;
    close(fd);
}

internal U64 file_get_size(File f)
{
    struct stat file_stats;
    int fd = f.handle;
    fstat(fd, &file_stats);
    U64 result = (U64)file_stats.st_size;
    return result;
}

internal U64 file_read(File f, U64 start, U64 end, void *buf)
{
    Assert(end >= start);
    if (file_equals(f, file_zero())) return 0;
    int fd = f.handle;

    U64 bytes_read = 0;
    U64 left_to_read = end - start;
    for (; left_to_read > 0;) {
        I64 read_result = pread(fd, (U8 *)buf + bytes_read, left_to_read, (off_t)(start + bytes_read));
        if (read_result > 0) {
            left_to_read -= bytes_read;
            bytes_read += (U64)read_result;
        } else if (read_result == 0 || errno != EINTR) {
            break;
        }
    }
    return bytes_read;
}

