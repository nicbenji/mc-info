#ifndef BASE_MEMORY_H_
#define BASE_MEMORY_H_

global U64 page_size;

// -nb: OS-specific impl

/**
* The passed adresses need to be aligned to page boundaries.
*/

#define KiB(amt) ((amt) * 1024)
#define MiB(amt) (KiB(amt) * 1024)

internal void sys_set_page_size(void);

internal void *mem_reserve(U64 size);
internal B32 mem_commit(void *ptr, U64 size);
internal void mem_decommit(void *ptr, U64 size);
internal void mem_free(void *ptr, U64 size);

#include <string.h>
#define MemCopy(dst, src, size) memmove(dst, src, size)

#define MemSet(ptr, byte, size) memset(ptr, byte, size)
#define MemZero(ptr, size) memset(ptr, 0, size)

#define MemCompare(a, b, size) memcmp(a, b, size)
#define MemEquals(a, b, size) (MemCompare(a, b, size) == 0)
#define MemEqualsStruct(a, b, size) (MemCompare(a, b, sizeof(*(a))) == 0)

#if BUILD_DEBUG && defined(__has_feature)
#   if __has_feature(address_sanitizer) || defined(__SANITIZE_ADDRESS__)
        C_LINKAGE void __asan_poison_memory_region(void const volatile *addr, size_t size);
        C_LINKAGE void __asan_unpoison_memory_region(void const volatile *addr, size_t size);
#       define AsanPoisonMemoryRegion(addr, size)   __asan_poison_memory_region((addr), (size))
#       define AsanUnpoisonMemoryRegion(addr, size) __asan_unpoison_memory_region((addr), (size))
#   else
#       define AsanPoisonMemoryRegion(addr, size)   ((void)(addr), (void)(size))
#       define AsanUnpoisonMemoryRegion(addr, size) ((void)(addr), (void)(size))
#   endif
#endif

#endif // BASE_MEMORY_H_
