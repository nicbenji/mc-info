#ifndef BASE_H_
#define BASE_H_

#include <stdint.h>

#include <assert.h>
#define AssertAlways(x) assert(x)
#if BUILD_DEBUG
#   define Assert(x) assert(x)
#else
#   define Assert(x) (void)(x)
#endif

#define internal static
#define local_persist static
#define global static

#define thread_local __thread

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

#define Max(x, y) (x > y ? x : y)
#define Min(x, y) (x > y ? y : x)
#define ClampTop(x, y) Min(x, y)
#define ClampBot(x, y) Max(x, y)

#define ArrayCount(arr) (sizeof(arr) / sizeof(*(arr)))

#if defined(__cplusplus)
# define C_LINKAGE_BEGIN extern "C" {
# define C_LINKAGE_END }
# define C_LINKAGE extern "C"
#else
# define C_LINKAGE_BEGIN
# define C_LINKAGE_END
# define C_LINKAGE
#endif

#endif // BASE_H_

