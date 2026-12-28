// SPDX-License-Identifier: MIT
#ifndef FREESTANDING_WINDOWS_H
#define FREESTANDING_WINDOWS_H

#include <stdarg.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

static inline int _vscprintf(const char *format, va_list pargs) {
    va_list argcopy;
    va_copy(argcopy, pargs);
    int retval = vsnprintf(NULL, 0, format, argcopy);
    va_end(argcopy);
    return retval;
}

static inline void OutputDebugStringA(const char *lpOutputString) {
    if (lpOutputString) {
        fputs(lpOutputString, stderr);
    }
}

#ifdef __cplusplus
}
#endif

#endif
