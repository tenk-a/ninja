#ifndef NINJA_WATCOM_COMPAT_H_
#define NINJA_WATCOM_COMPAT_H_

#include <ccwrap_header.h>

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif
#ifndef WINVER
#define WINVER 0x0601
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#ifdef __cplusplus
// Keep the Open Watcom Windows headers from redeclaring the C character
// functions after <cctype>.  Ninja does not use timespec_get; the declaration
// lets <ctime> re-export it without ccwrap declaring a conflicting Win32 API.
struct timespec;
extern "C" int timespec_get(struct timespec*, int);
#define _CCW_TIMESPEC_GET_DEFINED
#include <cctype>
#ifndef _CTYPE_H_INCLUDED
#define _CTYPE_H_INCLUDED
#endif
#endif

#endif  // NINJA_WATCOM_COMPAT_H_
