#ifndef HEXPLORE_TYPES_H
#define HEXPLORE_TYPES_H

/*
 * Core C89/C++98-compatible fixed-width scalar types, minimal Win32 fallback
 * typedefs, and compile-time static assertion helper for hexplore-decomp.
 *
 * Compatible with MSVC 5.0 - 9.0, Watcom, GCC, and Clang.
 */

#ifdef __cplusplus
extern "C" {
#endif

/* Fixed-width integer and floating-point typedefs */
typedef signed char        s8;
typedef unsigned char      u8;
typedef signed short       s16;
typedef unsigned short     u16;
typedef signed int         s32;
typedef unsigned int       u32;
typedef float              f32;
typedef double             f64;

#if defined(_MSC_VER)
typedef __int64            s64;
typedef unsigned __int64   u64;
#elif defined(__GNUC__) && !defined(__cplusplus) && \
      (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L)
__extension__ typedef long long          s64;
__extension__ typedef unsigned long long u64;
#else
typedef long long          s64;
typedef unsigned long long u64;
#endif

/*
 * Minimal Win32 scalar and handle typedefs for syntax checking on hosts
 * without <windows.h>. When <windows.h> or <windef.h> is included first,
 * the native definitions are preserved.
 */
#if !defined(_WINDOWS_) && !defined(_WINDEF_)
typedef s32         BOOL;
typedef u8          BYTE;
typedef u16         WORD;
typedef u32         DWORD;
typedef void*       HANDLE;
typedef void*       HWND;
typedef void*       HINSTANCE;
typedef const char* LPCSTR;
typedef char*       LPSTR;
#endif

/*
 * Compile-time static assertion safe across C89, C99, C++98, and MSVC 5-9.
 * Pass a unique, identifier-safe token for `msg` (for example: s32_is_4_bytes).
 */
#ifndef HEXPLORE_STATIC_ASSERT
#define HEXPLORE_STATIC_ASSERT(cond, msg) \
    typedef char hexplore_static_assert_##msg[(cond) ? 1 : -1]
#endif

HEXPLORE_STATIC_ASSERT(sizeof(s8) == 1, s8_is_1_byte);
HEXPLORE_STATIC_ASSERT(sizeof(u8) == 1, u8_is_1_byte);
HEXPLORE_STATIC_ASSERT(sizeof(s16) == 2, s16_is_2_bytes);
HEXPLORE_STATIC_ASSERT(sizeof(u16) == 2, u16_is_2_bytes);
HEXPLORE_STATIC_ASSERT(sizeof(s32) == 4, s32_is_4_bytes);
HEXPLORE_STATIC_ASSERT(sizeof(u32) == 4, u32_is_4_bytes);
HEXPLORE_STATIC_ASSERT(sizeof(s64) == 8, s64_is_8_bytes);
HEXPLORE_STATIC_ASSERT(sizeof(u64) == 8, u64_is_8_bytes);
HEXPLORE_STATIC_ASSERT(sizeof(f32) == 4, f32_is_4_bytes);
HEXPLORE_STATIC_ASSERT(sizeof(f64) == 8, f64_is_8_bytes);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* HEXPLORE_TYPES_H */
