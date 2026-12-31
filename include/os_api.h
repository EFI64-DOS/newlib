// SPDX-License-Identifier: MIT
#ifndef OS_API_H
#define OS_API_H

#include <stdint.h>
#include <stddef.h>

#include <sys/types.h>
#include "efi64dos.h"

// Version 4 adds keyboard events. Reject mismatched runtimes before
// dereferencing fields beyond the end of an older loader's table.
#define OS_API_MAGIC 0x4546493634415034ULL // "EFI64AP4"
#include "edos_syscall.h"

// WT_DRAIN delivers bytes for a userland terminal. WT_READ retains snapshot support.
#define WT_CHUNK 4096
// The desktop can only access terminal leaders it directly spawned.
enum { WT_ATTACH, WT_READ, WT_INPUT, WT_CLOSE, WT_PUBLISH, WT_FRAME, WT_SEND, WT_POLL, WT_DIMENSIONS, WT_LAUNCH, WT_RECEIVE, WT_SURFACE, WT_REGION, WT_DRAIN, WT_COLS=80, WT_ROWS=25 };
typedef struct { uint32_t fg,bg,ch; } OsCell;
typedef struct {
    uint32_t sequence,x,y,cursor;
    OsCell cells[WT_ROWS*WT_COLS];
} OsTextScreen;

// One display list per window terminal. Each command contains an opcode,
// RGB color, x, y, width, height and (for text) width ASCII codepoints.
enum { OS_FILL=1, OS_TEXT, OS_LINE, OS_PIXELS, OS_WORDS=4096 };
enum { OS_CLICK=1, OS_KEY, OS_RESIZE, OS_WINDOW_CLOSE, OS_POINTER };
typedef struct {
    uint32_t version,owner,width,height,count;
    char title[40];
    int32_t words[OS_WORDS];
} OsWindowFrame;
typedef struct { int32_t type,a,b; } OsWindowEvent;
// OS_POINTER packs client X,Y in a (low and high 16 bits), buttons in b.
// A published XRGB8888 surface stays readable until replaced or withdrawn.
typedef struct {
    uint64_t pixels;
    uint32_t width,height,pitch;
    char title[40];
} OsPixelSurface;
typedef struct {
    uint64_t dest;
    uint32_t version,x,y,width,height;
} OsPixelRegion;
// A terminal can ask its own desktop to open a packaged client.
typedef struct { char program[32],path[256]; } OsWindowLaunch;

// One consistent sample for Task Manager. CPU times are in PIT ticks.
enum { OS_TASK_LIMIT=64, OS_ADAPTER_LIMIT=8 };
typedef struct {
    int pid,parent,tty,group,session,uid,priority,leader,handles;
    uint64_t ticks,start,bytes;
    char state,name[64],owner[32];
} OsTask;
typedef struct {
    char name[48];
    uint32_t link,rx,tx,errors,address;
    uint64_t received,sent;
} OsAdapter;
typedef struct {
    unsigned count,adapters,tty,threads,hz,uptimeMs;
    int inputWorker,ioWorker,network;
    uint64_t user,system,idle,polls,total,available,hits,misses;
    OsAdapter net[OS_ADAPTER_LIMIT];
    OsTask tasks[OS_TASK_LIMIT];
} OsTaskSample;
enum { SERVICE_FLUSH=1, SERVICE_DHCP, SERVICE_OFFLINE };
enum { TASK_STOP=1, TASK_RESUME, TASK_END, TASK_KILL_TREE, TASK_LOW, TASK_NORMAL, TASK_HIGH };



typedef struct {
    int32_t dx, dy;
    uint32_t buttons;
} OsMouse;

typedef struct {
    uint32_t x, y, width, height;
} OsDamage;

// Device ID for stat and SYS_VOLUME, outside the DOS drive range.
#define OS_TMPFS_DEV 64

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
