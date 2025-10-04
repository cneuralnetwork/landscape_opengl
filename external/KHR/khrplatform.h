#ifndef KHR_KHRPLATFORM_H_
#define KHR_KHRPLATFORM_H_

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) && !defined(APIENTRY) && !defined(__CYGWIN__) && !defined(__SCITECH_SNAP__)
#define WIN32_LEAN_AND_MEAN 1
#include <windows.h>
#endif

#ifndef APIENTRY
#define APIENTRY
#endif
#ifndef APIENTRYP
#define APIENTRYP APIENTRY *
#endif
#ifndef GLAPI
#define GLAPI extern
#endif

typedef void             khronos_void_t;
typedef char             khronos_char_t;
typedef signed   char    khronos_int8_t;
typedef unsigned char    khronos_uint8_t;
typedef signed   short   khronos_int16_t;
typedef unsigned short   khronos_uint16_t;
typedef signed   long    khronos_intptr_t;
typedef unsigned long    khronos_uintptr_t;
typedef signed   long    khronos_ssize_t;
typedef unsigned long    khronos_usize_t;

#if defined(_WIN64) || defined(__LP64__)
typedef signed   long long khronos_int64_t;
typedef unsigned long long khronos_uint64_t;
#else
typedef signed   long      khronos_int64_t;
typedef unsigned long      khronos_uint64_t;
#endif

typedef float            khronos_float_t;

#ifdef __cplusplus
}
#endif

#endif
