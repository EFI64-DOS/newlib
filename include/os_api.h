#ifndef OS_API_H
#define OS_API_H

#include <stdint.h>
#include <stddef.h>

#include <sys/types.h>
#include "efi64dos.h"

// Version 4 adds keyboard events. Reject mismatched runtimes before
// dereferencing fields beyond the end of an older loader's table.
#define OS_API_MAGIC 0x4546493634415034ULL // "EFI64AP4"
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
    SYS_SETUID, SYS_SETGID, SYS_CHMOD, SYS_CHOWN, SYS_ACCOUNT, SYS_CLOCK_SET, SYS_REBOOT, SYS_TTY_SECRET
};

typedef struct {
    uint64_t total_bytes, free_bytes;
} OsVolumeSpace;

intptr_t efi64dos_syscall(uintptr_t op, uintptr_t a, uintptr_t b, uintptr_t c);

struct stat;
typedef struct {
    int (*Open)(const char *, int, ...);
    _READ_WRITE_RETURN_TYPE (*Read)(int, void *, size_t);
    _READ_WRITE_RETURN_TYPE (*Write)(int, const void *, size_t);
    off_t (*Seek)(int, off_t, int);
    int (*Close)(int);
    int (*Fstat)(int, struct stat *);
    int (*Stat)(const char *, struct stat *);
    int (*Sync)(int);
    int (*Mkdir)(const char *, mode_t);
} OsFileApi;

struct timespec;
typedef struct {
    int (*GetTime)(clockid_t, struct timespec *);
    int (*GetRes)(clockid_t, struct timespec *);
    int (*Sleep)(const struct timespec *, struct timespec *);
} OsClockApi;

typedef struct {
    volatile uint32_t *pixels;
    uint32_t width, height, stride; // stride in pixels
    uint32_t redFirst;             // lowest-addressed byte is red
} OsFramebuffer;

typedef struct _OsApi {
    uint64_t Magic;
    void   (*Print)(const char *str);
    char   (*GetChar)(void);
    void  *(*Malloc)(size_t size);
    void   (*Free)(void *ptr);
    int    (*Spawn)(const char *path, char *const argv[]);
    const OsFileApi *Files;
    OsFramebuffer Screen;
    const OsClockApi *Clock;
    int (*LastError)(void);
    int (*PollKey)(KbdEvent *);
} OsApi;

typedef int (*AppEntryFn)(int argc, char *const *argv, OsApi *api);

// Kernel PE32+ program loader entry point
int ExecPeProgram(const char *path, char *const argv[]);

#endif // OS_API_H
