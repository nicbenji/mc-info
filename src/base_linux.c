#include <sys/mman.h>
#include <unistd.h>

internal U64 sys_get_page_size(void)
{
    U64 result = (U64)sysconf(_SC_PAGESIZE);
    return result;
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

