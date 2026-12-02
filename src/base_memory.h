#ifndef BASE_MEMORY_H_
#define BASE_MEMORY_H_

// -nb: OS-specific impl

/**
* The passed adresses need to be aligned to page boundaries.
*/

#define KiB(amt) ((amt) * 1024)
#define MiB(amt) (KiB(amt) * 1024)

internal U64 sys_get_page_size(void);

internal void *mem_reserve(U64 size);
internal B32 mem_commit(void *ptr, U64 size);
internal void mem_decommit(void *ptr, U64 size);
internal void mem_free(void *ptr, U64 size);

#include <string.h>
internal inline void mem_zero(void *ptr, U64 size)
{
    memset(ptr, 0, size);
}

#endif  // BASE_MEMORY_H_
