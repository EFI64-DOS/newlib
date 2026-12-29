// SPDX-License-Identifier: MIT
#pragma once
#include <stdint.h>

// Independent of libc structures. Keep operation numbers append-only.
#define OS_FD_LIMIT 32

// x86-64 SYSCALL. RAX is the operation and result, R10/RDX/R8 the arguments.
enum OsSyscall {
    SYS_EXIT, SYS_PRINT, SYS_CHAR, SYS_ALLOC, SYS_FREE, SYS_SPAWN,
    SYS_ERROR, SYS_KEY, SYS_OPEN, SYS_READ, SYS_WRITE, SYS_SEEK,
    SYS_CLOSE, SYS_FSTAT, SYS_STAT, SYS_SYNC, SYS_MKDIR,
    SYS_TIME, SYS_RES, SYS_SLEEP,
    SYS_PIPE, SYS_DUP, SYS_DUP2, SYS_FCNTL, SYS_FORK, SYS_EXECVE,
    SYS_WAITPID, SYS_GETPID, SYS_GETPPID, SYS_ENVIRON,
    SYS_GETCWD, SYS_CHDIR, SYS_LIST_NAMES, SYS_SHELL_COMMAND, SYS_READLINE,
    SYS_ADD_FEATURES, SYS_UNLINK, SYS_RMDIR, SYS_RENAME, SYS_TOUCH, SYS_RESOLVE,
    SYS_SIGNAL_ENTRY, SYS_SIGNAL_TAKE, SYS_SIGNAL_EXIT, SYS_TTY_RAW,
    SYS_GETPGID, SYS_SETPGID, SYS_TCGETPGRP, SYS_TCSETPGRP, SYS_KILL, SYS_KILL_NAMED, SYS_VOLUME,
    SYS_KLOG_CLEAR, SYS_GETUID, SYS_GETEUID, SYS_GETGID, SYS_GETEGID,
    SYS_SETUID, SYS_SETGID, SYS_CHMOD, SYS_CHOWN, SYS_ACCOUNT, SYS_CLOCK_SET, SYS_REBOOT, SYS_TTY_SECRET,
    SYS_MOUSE, SYS_FB_DAMAGE, SYS_TASK_SAMPLE, SYS_TASK_CONTROL, SYS_SWITCH_TTY, SYS_TASK_SERVICE,
    SYS_WINDOW_TTY,
    SYS_MMAP, SYS_MUNMAP, SYS_MPROTECT, SYS_MSYNC, SYS_POLL, SYS_SELECT,
    SYS_SIGRETURN, SYS_CLONE, SYS_FUTEX, SYS_ARCH_PRCTL, SYS_GETTID,
    SYS_SET_TID_ADDRESS, SYS_EXIT_GROUP, SYS_SIGMASK, SYS_INIT, SYS_TLS_EXCHANGE, SYS_READLINK,
    SYS_DLOPEN, SYS_DLSYM, SYS_DLCLOSE, SYS_TLS_SOCKETPAIR
};

// Fixed width request records for calls with more than three arguments.
typedef struct { uint64_t addr,length; int32_t prot,flags,fd,pad; int64_t offset; } OsMap;
typedef struct { uint64_t stack,ptid,tls,ctid; uint32_t flags,pad; } OsClone;
typedef struct { uint64_t addr,timeout,addr2; int32_t op,val,val3,pad; } OsFutex;
typedef struct { uint64_t read,write,except,timeout; } OsSelect;

typedef struct { int32_t fd; int16_t events,revents; } OsPollFd;
typedef struct { int64_t seconds; int32_t fraction,pad; } OsTimeout;
typedef struct { uint32_t bits[2]; } OsFdSet;

typedef struct {
    char host[254];
    uint16_t port;
    uint64_t request, length, response, capacity;
} OsTlsRequest;
// Private helper call. The connected peer is handed to the kernel caller.
#define OS_AF_UNIX 1
#define OS_SOCK_STREAM 1
#define OS_TLS_MAX_REQUEST 2047u
#define OS_TLS_MAX_RESPONSE (8u << 20)
